//
// Created by Sherejit Murthy on 28/11/2026
// 

#include "app/input.hh"

void poll_keyboard(const sapp_event* e, keyboard_callback cb) {
    if (e->type == SAPP_EVENTTYPE_KEY_DOWN) cb(e->key_code);
}
