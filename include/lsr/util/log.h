#pragma once

#include <string>
#include <sstream>
#include <iostream>

#include <lsr/core/macro.h>

NAMESPACE_BEGIN

/**
 * \brief An ostream warpper that logs messages 
 * of specific level in format.
 * 
 * Current format is:
 * [LEVEL] message \n
 */
class Log {
protected:
  const std::string m_level;
  std::ostream& m_stream;

public:

  /**
   * \brief A proxy ostream warpper utilizing destructor to 
   * perform additional task (e.g. adding line break)
   * after each chained stream output.
   */
  class Proxy {
  protected:
    const std::string m_level;
    std::ostream& m_stream;
  
  public:
  
    Proxy(const std::string &level, std::ostream &stream)
      : m_level(level), m_stream(stream) {}
  
    ~Proxy() {
      m_stream << std::endl;
      // For simplicity, error handling is performed within the logger.
      // Though it is recommended to call external error handler.
      if (m_level == "ERROR")
        exit(EXIT_FAILURE);
    }
  
    template <typename T>
    Proxy& operator<<(T&& val) {
      m_stream << std::forward<T>(val);
      return *this;
    }
  };

  Log(const std::string &level, std::ostream &stream)
    : m_level(level), m_stream(stream) {}

  template <typename T>
  Proxy operator<<(T&& val) {
    // TODO Add timestamp
    m_stream << "[" << m_level << "] " << val;
    return Proxy(m_level, m_stream);
  }
};

NAMESPACE_END