#include "TestFramework.h"
#include "logger/Logger.h"
#include <fstream>
#include <sstream>
#include <cstdio>

// всякие тесты

std::string readFile(const std::string& path) {
    std::ifstream in(path);
    std::stringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

TEST(logger_opens_file_successfully) {
    const std::string testFile = "test_output_1.log";
    std::remove(testFile.c_str());

    Logger logger(testFile, LogLvl::Low);
    CHECK(logger.isOpen());

    std::remove(testFile.c_str());
}

TEST(logger_writes_message_with_priority_above_threshold) {
    const std::string testFile = "test_output_2.log";
    std::remove(testFile.c_str());

    {
        Logger logger(testFile, LogLvl::Medium);
        CHECK(logger.log("important error", LogLvl::High));
    }

    std::string content = readFile(testFile);
    CHECK(content.find("important error") != std::string::npos);

    std::remove(testFile.c_str());
}

TEST(logger_does_not_write_message_below_threshold) {
    const std::string testFile = "test_output_3.log";
    std::remove(testFile.c_str());

    {
        Logger logger(testFile, LogLvl::High);
        CHECK(!logger.log("minor detail", LogLvl::Low));
    }

    std::string content = readFile(testFile);
    CHECK(content.find("minor detail") == std::string::npos);

    std::remove(testFile.c_str());
}

TEST(logger_change_default_level_affects_future_logs) {
    const std::string testFile = "test_output_4.log";
    std::remove(testFile.c_str());

    {
        Logger logger(testFile, LogLvl::High);
        CHECK(!logger.log("should be filtered", LogLvl::Low));

        logger.setDefaultLevel(LogLvl::Low);
        CHECK(logger.log("should pass now", LogLvl::Low));
    }

    std::string content = readFile(testFile);
    CHECK(content.find("should be filtered") == std::string::npos);
    CHECK(content.find("should pass now") != std::string::npos);

    std::remove(testFile.c_str());
}

int main() {
    return runAllTests();
}