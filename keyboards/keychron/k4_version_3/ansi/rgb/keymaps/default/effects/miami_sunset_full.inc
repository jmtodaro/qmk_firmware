#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// miami_sunset_full
static bool miami_sunset_full(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t val = rgb_matrix_get_val();

    for (uint8_t i = led_min; i < led_max; i++) {
        uint8_t r, g, b;

        switch (i) {
            case 20: // 1
            case 21: // 2
            case 22: // 3
            case 23: // 4
            case 24: // 5
            case 25: // 6
            case 26: // 7
            case 27: // 8
            case 28: // 9
            case 29: // 0
            case 30: // -
            case 31: // =
            case 51: // num 7
            case 52: // num 8
            case 53: // num 9
            case 14: // Home
                r = 119; g = 0;   b = 255; // Purple
                break;
            case 38: // Q
            case 39: // W
            case 40: // E
            case 41: // R
            case 42: // T
            case 43: // Y
            case 44: // U
            case 45: // I
            case 46: // O
            case 47: // P
            case 48: // [
            case 49: // ]
            case 54: // num +
            case 68: // num 4
            case 69: // num 5
            case 70: // num 6
            case 15: // End
                r = 200; g = 0;   b = 88; // Pink
                break;
            case 56: // A
            case 57: // S
            case 58: // D
            case 59: // F
            case 60: // G
            case 61: // H
            case 62: // J
            case 63: // K
            case 64: // L
            case 65: // ;
            case 66: // '
            case 84: // num 1
            case 85: // num 2
            case 86: // num 3
            case 87: // num enter
            case 16: // PgUp
                r = 255; g = 88;   b = 0; // Orange
                break;
            case 72: // Z
            case 73: // X
            case 74: // C
            case 75: // V
            case 76: // B
            case 77: // N
            case 78: // M
            case 79: // ,
            case 80: // .
            case 81: // /
            case 98: // num 0
            case 99: // num .
            case 17: // PgDn
                r = 255; g = 234;   b = 0; // Yellow
                break;
            case 13: // Del
            case 37: // Tab
            case 32: // Backspace
                r = 200; g = 0;   b = 88;
                break;
            case 67: // Enter
                r = 255; g = 255;   b = 0;
                break;
            case 0: // Esc
                r = 0; g = 88;   b = 255;
                break;
            case 18: // Mode
                r = 136; g = 0;   b = 255;
                break;
            case 83: // Up
            case 96: // Down
            case 95: // Left
            case 97: // Right
                r = 234; g = 0;   b = 88;
                break;
            case 82: // R Shift
            case 71: // L Shift
            case 91: // Space
            case 93: // Fn
            case 89: // Win
            case 92: // R Alt
            case 90: // L Alt
            case 94: // R Ctrl
            case 88: // L Ctrl
            default:
                r = 0; g = 88; b = 200;
                break;
        }

        // Scale RGB values by current brightness (val/255)
        rgb_matrix_set_color(i, RGB_SCALE(r, val), RGB_SCALE(g, val), RGB_SCALE(b, val));
    }

    // Gradient Function Keys
    uint16_t time2 = scale16by8(g_rgb_timer, rgb_matrix_config.speed / 4);
    for (uint8_t i = 1; i < 14; i++) {
        HSV hsv = {
            // .h = (i * 16) - time2,      // Hue
            .h = 149,      // Hue
            .s = 255,    // Saturation
            .v = (i * 4) - time2 // Brightness
            // .v = time2 + (i * 16)       // Brightness
        };
        RGB rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, RGB_SCALE(rgb.r, val), RGB_SCALE(rgb.g, val), RGB_SCALE(rgb.b, val));
    }

    // Mode Button
    uint16_t time3 = scale16by8(g_rgb_timer, rgb_matrix_config.speed / 3);
    for (uint8_t i = 18; i < 19; i++) {
        HSV hsv = {
            .h = 149,      // Hue
            .s = 255,    // Saturation
            .v = (i * 16) - time3 // Brightness
        };
        RGB rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, RGB_SCALE(rgb.r, val), RGB_SCALE(rgb.g, val), RGB_SCALE(rgb.b, val));
    }

    // Breathing effect on Enter (67)
    uint16_t time = scale16by8(g_rgb_timer, rgb_matrix_config.speed / 4);
    uint8_t  v    = scale8(abs8(sin8(time) - 128) * 2, 255); // Full-range breathing (0–255)

    HSV hsv = {
        .h = 239,      // Hue
        .s = 255,    // Saturation
        .v = v       // Brightness
    };

    RGB rgb = hsv_to_rgb(hsv);
    rgb_matrix_set_color(ENTER_KEY_INDEX, RGB_SCALE(rgb.r, val), RGB_SCALE(rgb.g, val), RGB_SCALE(rgb.b, val));

    return led_max < RGB_MATRIX_LED_COUNT;
}   

#endif