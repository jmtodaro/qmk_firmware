#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// miami_sunset
static bool miami_sunset(effect_params_t* params) {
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
            case 14: // Home
                r = 119; g = 0;   b = 255;
                break;
            case 38: // Q
            case 39: // W
            case 40: // E
            case 41: // R
            case 15: // End
                r = 200; g = 0;   b = 88;
                break;
            case 56: // A
            case 57: // S
            case 58: // D
            case 59: // F
            case 83: // Up
            case 95: // Left
            case 97: // Right
            case 16: // PgUp
                r = 255; g = 88;   b = 0;
                break;
            case 72: // Z
            case 73: // X
            case 74: // C
            case 75: // V
            case 96: // Down
            case 17: // PgDn
                r = 255; g = 234;   b = 0;
                break;
            case 13: // Del
            case 37: // Tab
            case 32: // Backspace
            case 87: // NumPad Enter
                r = 200; g = 0;   b = 88;
                break;
            case 67: // Enter
            case 91: // Space
                r = 0; g = 136;   b = 255;
                break;
            case 0: // Esc
                r = 0; g = 88;   b = 255;
                break;
            case 18: // Mode
                r = 136; g = 0;   b = 255;
                break;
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
            .v = (i * 8) - time2 // Brightness
            // .v = time2 + (i * 16)       // Brightness
        };
        RGB rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, RGB_SCALE(rgb.r, val), RGB_SCALE(rgb.g, val), RGB_SCALE(rgb.b, val));
    }

    // Mode Button
    uint16_t time3 = scale16by8(g_rgb_timer, rgb_matrix_config.speed / 3);
    for (uint8_t i = 18; i < 19; i++) {
        HSV hsv = {
            .h = 239,      // Hue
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