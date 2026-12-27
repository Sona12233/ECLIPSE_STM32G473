/*
 * buttons.c
 *
 *  Created on: Nov 30, 2026
 *      Author: sonam
 */

#include "buttons.h"
#include "main.h"
#include "hub75e.h"

#define MIN_STABLE_MS 25U

typedef struct {
    GPIO_TypeDef* port;
    uint16_t pin;
} ButtonPin;

typedef struct {
    bool candidate_pressed;
    bool stable_pressed;
    uint32_t candidate_since_ms;
} ButtonState;

/*
 * Returns true if button is held more then MIN_STABLE_MS
 */
static bool Button_Is_Pressed(ButtonState* state, ButtonPin pin,
		uint32_t now_ms) {
    const bool pressed = (HAL_GPIO_ReadPin(pin.port,
                        pin.pin) == GPIO_PIN_RESET);

    if (pressed != state->candidate_pressed) {
    	state->candidate_pressed = pressed;
    	state->candidate_since_ms = now_ms;
	}

	if (now_ms - state->candidate_since_ms < MIN_STABLE_MS ||
		state->stable_pressed == state->candidate_pressed) {
		return false;
	}

    state->stable_pressed = state->candidate_pressed;
    return state->stable_pressed;
}


// ============================= BT1 - BT12 ===============================

static const ButtonPin button_pins[] = {
    {BT1_GPIO_Port,  BT1_Pin},   {BT2_GPIO_Port,  BT2_Pin},
    {BT3_GPIO_Port,  BT3_Pin},   {BT4_GPIO_Port,  BT4_Pin},
    {BT5_GPIO_Port,  BT5_Pin},   {BT6_GPIO_Port,  BT6_Pin},
    {BT7_GPIO_Port,  BT7_Pin},   {BT8_GPIO_Port,  BT8_Pin},
    {BT9_GPIO_Port,  BT9_Pin},   {BT10_GPIO_Port, BT10_Pin},
    {BT11_GPIO_Port, BT11_Pin},  {BT12_GPIO_Port, BT12_Pin}
};

#define BUTTON_COUNT (sizeof(button_pins) / sizeof(button_pins[0])) // 12

static ButtonState buttons[BUTTON_COUNT];

uint16_t Buttons_Update(uint32_t now_ms) {
    uint16_t held = 0U;

//    ButtonState* button = NULL;
    for (unsigned i = 0; i < BUTTON_COUNT; ++i) {
    	Button_Is_Pressed(&buttons[i], button_pins[i], now_ms);

    	if (buttons[i].stable_pressed)
    		held |= (uint16_t)(1U << i);
    }

    return held;
}

// ============================== B+ OK B- ==================================

bool Buttons_is_PLUS_pressed(uint32_t now_ms)
{
    static ButtonState state;
    const ButtonPin pin = {B_PLUS_GPIO_Port, B_PLUS_Pin};
    return Button_Is_Pressed(&state, pin, now_ms);
}

bool Buttons_is_OK_pressed(uint32_t now_ms)
{
    static ButtonState state;
    const ButtonPin pin = {OK_GPIO_Port, OK_Pin};
    return Button_Is_Pressed(&state, pin, now_ms);
}

bool Buttons_is_MINUS_pressed(uint32_t now_ms)
{
    static ButtonState state;
    const ButtonPin pin = {B_MINUS_GPIO_Port, B_MINUS_Pin};
    return Button_Is_Pressed(&state, pin, now_ms);
}
