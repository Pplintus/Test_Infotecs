#include "logger/Logger.h"

#include <iomanip>   
#include <ctime>
#include <sstream>
#include <ctime>

Logger::Logger(const std::string& file_name, LogLvl base_level)
    : base_level_(base_level)
    , file_name_(file_name)
    , file_(file_name, std::ios::app)
{
}

Logger::Logger(LogLvl base_level)
    : base_level_(base_level)
{
}

Logger::~Logger() {
    if (file_.is_open()) {
        file_.close();
    }
}

bool Logger::log(const std::string& message, LogLvl level) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (level < base_level_) {
        return false;
    }

    std::time_t seconds = time(NULL);
    tm* timeinfo = localtime(&seconds);

    std::ostringstream oss;
    oss << message << '\t' 
        << enumToString(level) << '\t'
        << asctime(timeinfo) << std::endl;

    return writeFormatted(oss.str());
}

void Logger::setDefaultLevel(LogLvl level) {
    std::lock_guard<std::mutex> lock(mutex_);
    base_level_ = level;
}

bool Logger::isOpen() const {
    return file_.is_open();
}

bool Logger::writeFormatted(const std::string& formatted_line) {
    if (!file_.is_open()) {
        return false;
    }
    file_ << formatted_line << '\n';
    file_.flush();
    return true;
}

std::string Logger::enumToString(LogLvl level) {
    switch (level) {
        case LogLvl::Low: return "Low";
        case LogLvl::Medium: return "Medium";
        case LogLvl::High: return "High";
    }
}