#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// lcars_style
static bool lcars_style(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t val = rgb_matrix_get_val(); // Get current brightness

    for (uint8_t i = led_min; i < led_max; i++) {
        uint8_t r, g, b;

        switch (i) {
            case 20: // 1
            case 21: // 2
            case 22: // 3
            case 23: // 4
            case 24: // 5
            case 25: // 6
            case 38: // Q
            case 40: // E
            case 41: // R
            case 59: // F
            case 72: // Z
            case 73: // X
            case 74: // C
            case 75: // V
                r = 255; g = 136;   b = 0;
                break;
            case 0: // Esc
            case 67: // Enter
            case 83: // Up
            case 96: // Down
            case 95: // Left
            case 97: // Right
            case 39: // W
            case 56: // A
            case 57: // S
            case 58: // D
                r = 255; g = 0;   b = 0;
                break;
            case 93: // Fn
            case 89: // Win
            case 92: // R Alt
            case 90: // L Alt
            case 94: // R Ctrl
            case 88: // L Ctrl
            case 13: // Del
            case 19: // Tilde
            case 50: // Backslash
            case 55: // Caps Lock
            case 82: // R Shift
            case 71: // L Shift
                r = 255; g = 136;   b = 0;
                break;
            case 18: // Mode
                r = 0; g = 136;   b = 255;
                break;
            default:
                r = 255; g = 136; b = 0;
                break;
        }

        // Scale RGB values by current brightness (val/255)
        rgb_matrix_set_color(i, RGB_SCALE(r, val), RGB_SCALE(g, val), RGB_SCALE(b, val));
    }

    // Breathing effect on Enter (67)
    uint16_t time = scale16by8(g_rgb_timer, rgb_matrix_config.speed / 4);
    uint8_t  v    = scale8(abs8(sin8(time) - 128) * 2, 255); // Full-range breathing (0–255)

    HSV hsv = {
        .h = 0,      // Hue
        .s = 255,    // Saturation
        .v = v       // Brightness
    };

    RGB rgb = hsv_to_rgb(hsv);
    rgb_matrix_set_color(ENTER_KEY_INDEX, RGB_SCALE(rgb.r, val), RGB_SCALE(rgb.g, val), RGB_SCALE(rgb.b, val));

    return led_max < RGB_MATRIX_LED_COUNT;
}   

#endif