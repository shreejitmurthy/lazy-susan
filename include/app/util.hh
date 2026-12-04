//
// Created by Shreejit Murthy on 25/8/2025 (modified 4/12/2026)
//

#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstdarg>

#include <memory>

// i love ts function
const char* sfmt(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    va_list args_copy;
    va_copy(args_copy, args);
    int len = vsnprintf(NULL, 0, fmt, args_copy);
    va_end(args_copy);

    if (len < 0) {
        va_end(args);
        return NULL;
    }

    char* buf = static_cast<char*>(malloc(len + 1));
    if (!buf) {
        va_end(args);
        return NULL;
    }

    vsnprintf(buf, len + 1, fmt, args);
    va_end(args);

    return buf;
}
