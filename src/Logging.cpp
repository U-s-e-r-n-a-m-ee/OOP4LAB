#include "Logging.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <iostream>

std::string LogEvent::currentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

LogEvent LogEvent::create(std::string level, std::string source, std::string message) {
    return LogEvent{ currentTimestamp(), std::move(level),
                    std::move(source), std::move(message) };
}

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] [" << event.level << "] ["
        << event.source << "] " << event.message;
    return oss.str();
}

namespace {
    std::string escapeJson(const std::string& s) {
        std::string result;
        result.reserve(s.size() + 8);
        for (unsigned char c : s) {
            switch (c) {
            case '"':  result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\b': result += "\\b";  break;
            case '\f': result += "\\f";  break;
            case '\n': result += "\\n";  break;
            case '\r': result += "\\r";  break;
            case '\t': result += "\\t";  break;
            default:
                if (c < 0x20) {
                    std::ostringstream e;
                    e << "\\u" << std::hex << std::setw(4)
                        << std::setfill('0') << static_cast<int>(c);
                    result += e.str();
                }
                else {
                    result += static_cast<char>(c);
                }
            }
        }
        return result;
    }
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::string ts = event.timestamp;
    std::replace(ts.begin(), ts.end(), ' ', 'T');
    std::ostringstream oss;
    oss << "{\"timestamp\":\"" << ts
        << "\",\"level\":\"" << escapeJson(event.level)
        << "\",\"source\":\"" << escapeJson(event.source)
        << "\",\"message\":\"" << escapeJson(event.message) << "\"}";
    return oss.str();
}

namespace {
    std::string sanitizeCsv(const std::string& s) {
        std::string result;
        result.reserve(s.size());
        for (char c : s) {
            if (c == ';' or c == '\n' or c == '\r') {
                result += ' ';
            }
            else {
                result += c;
            }
        }
        return result;
    }
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << event.timestamp << ";"
        << sanitizeCsv(event.level) << ";"
        << sanitizeCsv(event.source) << ";"
        << sanitizeCsv(event.message);
    return oss.str();
}

std::unique_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_unique<TextFormatter>();
    if (type == "json") return std::make_unique<JsonFormatter>();
    if (type == "csv")  return std::make_unique<CsvFormatter>();
    throw std::invalid_argument("Unknown formatter type: " + type);
}

void NullLogger::log(const LogEvent&) {}

void NullLogger::setFormatter(std::unique_ptr<ILogFormatter>) {}

ConsoleLogger::ConsoleLogger(std::unique_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_unique<TextFormatter>()) {
}

void ConsoleLogger::log(const LogEvent& event) {
    std::cout << formatter_->format(event) << "\n";
}

void ConsoleLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (formatter) formatter_ = std::move(formatter);
}

FileLogger::FileLogger(const std::string& filename,
    std::unique_ptr<ILogFormatter> formatter)
    : filename_(filename),
    formatter_(formatter ? std::move(formatter) : std::make_unique<TextFormatter>()),
    out_(filename, std::ios::out | std::ios::app) {
    if (not out_.is_open()) {
        throw std::runtime_error("Cannot open log file: " + filename);
    }
}

FileLogger::~FileLogger() = default;

void FileLogger::log(const LogEvent& event) {
    if (not out_.is_open()) {
        std::cerr << "FileLogger: file '" << filename_ << "' is not open\n";
        return;
    }
    out_ << formatter_->format(event) << "\n";
    out_.flush();
    if (out_.fail()) {
        std::cerr << "FileLogger: write failed for '" << filename_ << "'\n";
        out_.clear();
    }
}

void FileLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (formatter) formatter_ = std::move(formatter);
}

bool FileLogger::isOpen() const {
    return out_.is_open();
}

LoggingProxy::LoggingProxy()
    : currentLogger_(std::make_unique<ConsoleLogger>(createFormatter("text"))),
    formatter_(createFormatter("text")) {
}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_) currentLogger_->log(event);
}

void LoggingProxy::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (not formatter) return;
    currentFormat_ = formatter->type();
    formatter_ = std::move(formatter);
    if (currentLogger_) currentLogger_->setFormatter(createFormatter(currentFormat_));
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (not logger) return;
    logger->setFormatter(createFormatter(currentFormat_));
    currentLogger_ = std::move(logger);
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& arg) {
    std::unique_ptr<ILogger> newLogger;
    if (type == "console") {
        newLogger = std::make_unique<ConsoleLogger>(createFormatter(currentFormat_));
    }
    else if (type == "file") {
        if (arg.empty()) throw std::invalid_argument("File logger requires a filename");
        newLogger = std::make_unique<FileLogger>(arg, createFormatter(currentFormat_));
    }
    else if (type == "null") {
        newLogger = std::make_unique<NullLogger>();
    }
    else {
        throw std::invalid_argument("Unknown logger type: " + type);
    }
    currentLogger_ = std::move(newLogger);
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    formatter_ = createFormatter(type);
    currentFormat_ = type;
    if (currentLogger_) currentLogger_->setFormatter(createFormatter(type));
}