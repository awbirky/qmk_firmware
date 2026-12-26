RGB_MATRIX_EFFECT(GREEN_CYCLE)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

#include "reactive.h"

#define BASE_COLOR (87)     // Green
#define WAVE_VARIANCE (32)  // How much the color should vary (larger is less variance)

static hsv_t GREEN_CYCLE_math(hsv_t hsv, uint8_t i, uint8_t time) {
    // Wipe the color across in a slanted line
    hsv.h = BASE_COLOR -
        (((uint8_t)(time - g_led_config.point[i].x - (g_led_config.point[i].y / 4)) - 128) / WAVE_VARIANCE);

    // Turn the key white when it is pressed
    hsv.s = 255 - reactive_get_white(i);

    return hsv;
}

bool GREEN_CYCLE(effect_params_t *params) {
    return effect_runner_i(params, &GREEN_CYCLE_math);
}

#endif
