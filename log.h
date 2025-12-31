#ifndef __LOG_H__
#define __LOG_H__

#include <vector>
#include <string>
#include <memory>
#include <list>
#include <fstream>
#include <sstream>

namespace Logger {

// 日志级别
class LogLevel {
public:
    enum level{
        DEBUG = 0,
        INFO = 1,
        WARN = 2,
        ERROR = 3,
        FATAL = 4
    };
    
    static std::string toString(LogLevel::level level);
    static LogLevel::level fromString(const std::string& str);
};

// 日志事件
class LogEvent {
public:
    typedef std::shared_ptr<LogEvent> ptr;

// 日志格式化器
class LogFormater {
public:
    typedef std::shared_ptr<LogFormater> ptr;

    std::string format(const LogEvent::ptr event);
};

// 日志输出地
class LogAppender {
public:
    typedef std::shared_ptr<LogAppender> ptr;
    virtual ~LogAppender() {}
    
    virtual void log(LogLevel::level level, LogEvent& event) = 0;
    void setFormatter(LogFormater::ptr formatter) {m_formatter = formatter;}
protected:
    LogLevel::level m_level;
    LogFormater::ptr m_formatter;
};

// 标准输出日志输出地
class StdoutLogAppender : public LogAppender {
public:
    typedef std:shared_ptr<StdoutLogAppender> ptr;
    void log(LogLevel::level level, LogEvent& event) override;
}

// 文件日志输出地
class FileLogAppender : public LogAppender {
public:
    typedef std::shared_ptr<FileLogAppender> ptr;
    void log(LogLevel::level level, LogEvent& event) override;

    // 重新打开文件
    bool reopen();

private:
    std::string m_filename;
    std::ofstream m_filestream;
}

// 日志器
class Logger {
public:
    Logger(const std::string& name = "root") : m_name(name) {}
    void log(LogLevel::level level, LogEvent::ptr event);

    void debug(LogEvent::ptr event);
    void info(LogEvent::ptr event);
    void warn(LogEvent::ptr event);
    void error(LogEvent::ptr event);
    void fatal(LogEvent::ptr event);

    void addAppender(LogAppender::ptr appender);
    void delAppender(LogAppender::ptr appender);
    LogLevel::level getLevel() const {return m_level;}
    void setLevel(LogLevel::level level) {m_level = level;}

private:
    std::string m_name;                        // 日志名称
    LogLevel::level m_level;                   // 日志级别
    std::list<LogAppender::ptr> m_appenders;   // 日志输出地
};

} // namespace Logger

#endif // __LOG_H__ 