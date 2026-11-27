//
// Created by Shreejit Murthy on 28/11/2026
//

#pragma once

#include "sokol/sokol_app.h"

typedef void (*keyboard_callback)(int k);

void poll_keyboard(const sapp_event* e, keyboard_callback cb);
