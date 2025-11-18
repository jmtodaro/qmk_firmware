#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// plain_jane_gamer
static bool plain_jane_gamer(effect_params_t* params) {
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
            case 38: // Q
            case 40: // E
            case 41: // R
            case 59: // F
            case 72: // Z
            case 73: // X
            case 74: // C
            case 75: // V
                r = 0; g = 136;   b = 255;
                break;
            case 83: // Up
            case 39: // W
                r = 0; g = 255;   b = 0;
                break;
            case 96: // Down
            case 57: // S
                r = 0; g = 0;   b = 255;
                break;
            case 95: // Left
            case 56: // A
                r = 255; g = 0;   b = 0;
                break;
            case 97: // Right
            case 58: // D
                r = 234; g = 255;   b = 0;
                break;
            case 67: // Enter
            case 91: // Space
                r = 255; g = 255;   b = 255;
                break;
            case 0: // Esc
                r = 255; g = 0;   b = 0;
                break;
            case 18: // Mode
                r = 66; g = 0;   b = 255;
                break;
            default:
                r = 255; g = 255; b = 255;
                break;
        }

        // Scale RGB values by current brightness (val/255)
        rgb_matrix_set_color(i, RGB_SCALE(r, val), RGB_SCALE(g, val), RGB_SCALE(b, val));
    }

   // Mode Button
    uint16_t time3 = scale16by8(g_rgb_timer, rgb_matrix_config.speed / 4);
    for (uint8_t i = 18; i < 19; i++) {
        HSV hsv = {
            .h = time3 + (i * 16),      // Hue
            .s = 255,    // Saturation
            .v = 255 // Brightness
        };
        RGB rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, RGB_SCALE(rgb.r, val), RGB_SCALE(rgb.g, val), RGB_SCALE(rgb.b, val));
    }

    // Breathing effect on Enter (67)
    uint16_t time = scale16by8(g_rgb_timer, rgb_matrix_config.speed / 5);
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