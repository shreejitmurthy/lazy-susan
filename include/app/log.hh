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

void logger_new(const char* name, LoggerType type);
std::shared_ptr<spdlog::logger> fetch_logger(const char* name);

// Basically slog_func, but uses spdlog.
void lazy_logger(const char* /* tag */, uint32_t log_level, uint32_t log_item, const char* message, uint32_t line_nr, const char* filename, void* user_data);
