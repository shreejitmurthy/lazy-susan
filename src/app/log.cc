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

void lazy_logger(const char* /* tag */, uint32_t log_level, uint32_t log_item, const char* message, uint32_t line_nr, const char* filename, void* user_data) {
    spdlog::logger& logger = *static_cast<spdlog::logger*>(user_data);
    
    static constexpr spdlog::level::level_enum levels[] = {
        spdlog::level::critical,  // panic
        spdlog::level::err,       // error
        spdlog::level::warn,      // warning
        spdlog::level::info,      // info
    };

    logger.log(levels[log_level], "#{} {}:{} | {}", log_item, filename ? filename : "?", line_nr, message ? message : "(no message)");

    if (log_level == 0) {
        logger.flush();
        std::abort();
    }
}
