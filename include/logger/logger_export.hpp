#pragma once

#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef LOGGER_BUILD // определяется в src/logger.cpp
    #define LOGGER_API __declspec(dllexport)
  #else
    #define LOGGER_API __declspec(dllimport)
  #endif
#else
  #ifdef LOGGER_BUILD
    #define LOGGER_API __attribute__((visibility("default")))
  #else
    #define LOGGER_API
  #endif
#endif
