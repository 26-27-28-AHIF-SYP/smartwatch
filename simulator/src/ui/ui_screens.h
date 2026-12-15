#ifndef SMARTWATCH_UI_SCREENS_H
#define SMARTWATCH_UI_SCREENS_H

// One screen per file. Each screen exports only its definition.
#include "ui_nav.h"

extern const UiScreenDef ui_def_watchface;   // screen_watchface.cpp  (digital and analog)
extern const UiScreenDef ui_def_menu;        // screen_menu.cpp
extern const UiScreenDef ui_def_timer;       // screen_timer.cpp
extern const UiScreenDef ui_def_messages;    // screen_messages.cpp
extern const UiScreenDef ui_def_settings;    // screen_settings.cpp

#endif
