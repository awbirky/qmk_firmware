#include QMK_KEYBOARD_H
#include "reactive.h"

/* The list of timers keeping track of pressed keys. */
static uint8_t intensity[RGB_MATRIX_LED_COUNT] = {0};

void reactive_key_pressed(uint8_t row, uint8_t col) {
    // Find the key and verify it is within the bounds
    if (row >= MATRIX_ROWS || col >= MATRIX_COLS) return;
    uint8_t led = g_led_config.matrix_co[row][col];
    if (led == NO_LED || led >= RGB_MATRIX_LED_COUNT) return;

    // Update it to white
    intensity[led] = 255;
}

uint8_t reactive_get_white(uint8_t led) {
    // Verify the key is within bounds and needs to be updated
    if (led >= RGB_MATRIX_LED_COUNT || intensity[led] == 0) return 0;

    // Keep track of the value, then decrease it after it is accessed
    uint8_t curr = intensity[led];
    intensity[led] = (intensity[led] * 15) / 16;
    return curr;
}