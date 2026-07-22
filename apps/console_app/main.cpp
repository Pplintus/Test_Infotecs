#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <optional>
#include <sstream>
#include "logger/Logger.h"
#include "logger/LogLvl.h"

struct LogTask {
    std::string message;
    LogLvl level;
};

// класс очереди, тк нужно многопоточное приложение
class TaskQueue {
public:
    void push(LogTask task) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(std::move(task));
        }
        cv_.notify_one();
    }

    
    std::optional<LogTask> waitAndPop() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !queue_.empty() || stop_; });

        if (queue_.empty()) {
            return std::nullopt;
        }

        LogTask task = std::move(queue_.front());
        queue_.pop();
        return task;
    }

    void stop() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }
        cv_.notify_all();
    }

private:
    std::queue<LogTask> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool stop_ = false;
};

//парсер уровня важности
std::optional<LogLvl> parseLevel(const std::string& str) {
    if (str == "High") return LogLvl::High;
    if (str == "Medium") return LogLvl::Medium;
    if (str == "Low") return LogLvl::Low;
    return std::nullopt;
}

 
int main(int argc, char* argv[]) {
    
    if (argc < 3 ) {
        std::cerr << "Usage: " << argv[0] << " <log_file> <default_level: High|Medium|Low>" << std::endl;
        return 1;
    }

    std::string file_name = argv[1];
    auto default_level = parseLevel(argv[2]);
    if (!default_level) {
        std::cerr << "Invalid default level. Use High, Medium or Low." << std::endl;
        return 1;
    }

    Logger logger(file_name, *default_level);
    if (!logger.isOpen()) {
        std::cerr << "Failed to open log file: " << file_name << std::endl;
        return 1;
    }

    TaskQueue queue;

    
    std::thread writer([&queue, &logger]() {
        while (true) {
            auto task = queue.waitAndPop();
            if (!task) {
                break; 
            }
            logger.log(task->message, task->level);
        }
        });

    std::cout << "Commands:\n"
        << "  log <message> <level>   - write message (level: High|Medium|Low)\n"
        << "  level <level>           - change default severity level\n"
        << "  exit                    - quit\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string command;
        iss >> command;

        if (command == "exit") {
            break;
        }
        else if (command == "log") {
            std::string levelStr;
            std::string message;
            std::string word;

            //последнее слово - уровень
            std::vector<std::string> words;
            while (iss >> word) {
                words.push_back(word);
            }

            if (words.empty()) {
                std::cout << "Usage: log <message> <level>\n";
                continue;
            }

            auto level = parseLevel(words.back());
            if (!level) {
                std::cout << "Last word must be a valid level: High|Medium|Low\n";
                continue;
            }

            words.pop_back();
            for (size_t i = 0; i < words.size(); ++i) {
                if (i > 0) message += " ";
                message += words[i];
            }

            if (message.empty()) {
                std::cout << "Message text is empty\n";
                continue;
            }

            queue.push(LogTask{ message, *level });
        }
        else if (command == "level") {
            std::string levelStr;
            iss >> levelStr;
            auto level = parseLevel(levelStr);
            if (!level) {
                std::cout << "Usage: level <High|Medium|Low>\n";
                continue;
            }
            logger.setDefaultLevel(*level);
            std::cout << "Default level changed to " << levelStr << "\n";
        }
        else if (!command.empty()) {
            std::cout << "Unknown command: " << command << "\n";
        }
    }

    queue.stop();
    writer.join();

    return 0;
}