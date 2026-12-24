#pragma once
#include "Arduino.h"
inline void esp_task_wdt_add(void*) { M.vuChien = M.us; }
inline void esp_task_wdt_reset() { M.vuChien = M.us; }
inline void esp_task_wdt_init(int, bool) {}
