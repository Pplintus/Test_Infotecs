#pragma once

#include <string>
#include <fstream>
#include <mutex>
#include "logger/LogLvl.h"

class Logger {
public:
    Logger(const std::string& file_name, LogLvl base_level);
    virtual ~Logger();

    virtual bool log(const std::string& message, LogLvl level);
    void setDefaultLevel(LogLvl level);
    virtual bool isOpen() const;

protected:
    // Для наследников (например, LoggerSocket), которым не нужен файл
    explicit Logger(LogLvl base_level);

    virtual bool writeFormatted(const std::string& formatted_line);

    LogLvl base_level_;
    std::mutex mutex_;

private:
    std::string file_name_;
    std::ofstream file_;
    std::string enumToString(LogLvl level);
};