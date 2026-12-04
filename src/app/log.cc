//
// Created by Shreejit Murthy on 4/12/2026
//

#include "app/log.hh"
#include "spdlog/sinks/stdout_color_sinks.h"

void new_logger(const char* name, LoggerType type) {
    std::shared_ptr<spdlog::logger> l;
    if (type == LOGTYPE_CONSOLE) l = spdlog::stdout_color_mt(name);
    else l = spdlog::stderr_color_mt(name);
}

std::shared_ptr<spdlog::logger> fetch_logger(const char* name) {
    return spdlog::get(name);
}
