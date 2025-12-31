#include "log.h"
#include <iostream>

namespace Logger {

LogFormatter::LogFormater(const LogEvent::ptr event) {

}

void StdoutLogAppender::log(LogLevel::level level, LogEvent& event) {
    if(level >= m_level) {
        std::cout <<  m_formatter->format(event);
    }
}

void FileLogAppender::log(LogLevel::level level, LogEvent& event) {
    if(level >= m_level) {
        m_filestream << m_formatter->format(event);
    }
}

bool FileLogAppender::reopen() {
    if(m_filestream.is_open()) {
        m_filestream.close();
    }
    m_filestream.open(m_filename);
    return m_filestream.is_open();
}

void Logger::log(LogLevel::level level, LogEvent::ptr event) {
    if(level >= m_level) {
        for(auto& appender : m_appenders) {
            appender->log(level, event);
        }
    }
}

void Logger::debug(LogEvent::ptr event) {
    log(LogLevel::DEBUG, event);
}

void Logger::info(LogEvent::ptr event) {
    log(LogLevel::INFO, event);
}

void Logger::warn(LogEvent::ptr event) {
    log(LogLevel::WARN, event);
}

void Logger::error(LogEvent::ptr event) {
    log(LogLevel::ERROR, event);
}

void Logger::fatal(LogEvent::ptr event) {
    log(LogLevel::FATAL, event);
}

void Logger::addAppender(LogAppender::ptr appender) {
    m_appenders.emplace_back(appender)
};

void Logger::delAppender(LogAppender::ptr appender) {
    for(auto it = m_appenders.begin(); it != m_appenders.end(); ++it) {
        if(*it == appender) {
            m_appenders.erase(it)
        };
    }
}

} // namespacce Logger
