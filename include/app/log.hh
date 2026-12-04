//
// Created by Shreejit Murthy on 4/12/2026
//

#pragma once

#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include <memory>

enum LoggerType {
    LOGTYPE_CONSOLE,
    LOGTYPE_ERROR
};

void new_logger(const char* name, LoggerType type);
std::shared_ptr<spdlog::logger> fetch_logger(const char* name);
