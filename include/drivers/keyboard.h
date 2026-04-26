// include/keyboard.h — PS/2 Keyboard-Treiber

#pragma once

#include "../lib/types.h"

void keyboard_init(void);
char keyboard_getchar(void);  // Blockiert bis Taste gedrückt
int keyboard_has_input(void); // Gibt 1 zurück wenn Zeichen wartet
