// rgb_matrix_user.inc

#define DRIVER_LED_TOTAL 100
#define RGB_SCALE(color, val) ((color * val) / 255)   
#define ENTER_KEY_INDEX 67

RGB_MATRIX_EFFECT(plain_jane)
RGB_MATRIX_EFFECT(plain_jane_gamer)
RGB_MATRIX_EFFECT(lcars_style)
RGB_MATRIX_EFFECT(leet_hax)
RGB_MATRIX_EFFECT(miami)
RGB_MATRIX_EFFECT(miami_gamer)
RGB_MATRIX_EFFECT(miami_sunset)
RGB_MATRIX_EFFECT(miami_sunset_full)
RGB_MATRIX_EFFECT(haxor)

// Include implementation files
#include "effects/plain_jane.inc"
#include "effects/plain_jane_gamer.inc"
#include "effects/lcars_style.inc"
#include "effects/leet_hax.inc"
#include "effects/miami.inc"
#include "effects/miami_gamer.inc"
#include "effects/miami_sunset.inc"
#include "effects/miami_sunset_full.inc"
#include "effects/haxor.inc"
