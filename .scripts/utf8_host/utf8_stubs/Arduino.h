#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#define PROGMEM
#define pgm_read_word(p) (*(p))
#define pgm_read_byte(p) (*(p))
inline unsigned long millis() { return 0; }

#define constrain(x, low, high) ((x) < (low) ? (low) : ((x) > (high) ? (high) : (x)))
