#pragma once
#include "Arduino.h"
inline void esp_task_wdt_add(void*) { M.vuChien = M.us; }
inline void esp_task_wdt_reset() { M.vuChien = M.us; }
inline void esp_task_wdt_init(int s, bool) { M.chien = s; }
inline void disableCore0WDT() { M.chienRepos0 = false; }   // au demarrage, le coeur Arduino surveille la tache de repos du coeur 0
