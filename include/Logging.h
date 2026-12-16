#pragma once
#include <iosfwd>
#include <fstream>
#include <memory>
#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(std::string ts, std::string lvl, std::string src, std::string msg)
        : timestamp(std::move(ts)), level(std::move(lvl)),
        source(std::move(src)), message(std::move(msg)) {
    }

    static std::string currentTimestamp();
    static LogEvent create(std::string level, std::string source, std::string message);
};

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
    virtual std::string type() const = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
    std::string type() const override { return "text"; }
};

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
    std::string type() const override { return "json"; }
};

class CsvFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
    std::string type() const override { return "csv"; }
};

std::unique_ptr<ILogFormatter> createFormatter(const std::string& type);

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(std::unique_ptr<ILogFormatter> formatter) = 0;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};

class ConsoleLogger : public ILogger {
    std::unique_ptr<ILogFormatter> formatter_;
public:
    explicit ConsoleLogger(std::unique_ptr<ILogFormatter> formatter = nullptr);
    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};

class FileLogger : public ILogger {
    std::string filename_;
    std::unique_ptr<ILogFormatter> formatter_;
    std::ofstream out_;
public:
    explicit FileLogger(const std::string& filename,
        std::unique_ptr<ILogFormatter> formatter = nullptr);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
    bool isOpen() const;
};

class LoggingProxy : public ILogger {
    std::unique_ptr<ILogger> currentLogger_;
    std::unique_ptr<ILogFormatter> formatter_;
    std::string currentFormat_ = "text";
public:
    LoggingProxy();
    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;

    void setLogger(std::unique_ptr<ILogger> logger);
    void setLoggerFromString(const std::string& type, const std::string& arg = "");
    void setFormatterFromString(const std::string& type);
    std::string getCurrentFormat() const { return currentFormat_; }
};