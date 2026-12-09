/*
 * buttons.c
 *
 *  Created on: Nov 30, 2026
 *      Author: sonam
 */

#include "buttons.h"
#include "main.h"
#include "hub75e.h"
#include <stdbool.h>

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
} ButtonPin;

static const ButtonPin button_pins[] = {
    {BT1_GPIO_Port,  BT1_Pin},   {BT2_GPIO_Port,  BT2_Pin},
    {BT3_GPIO_Port,  BT3_Pin},   {BT4_GPIO_Port,  BT4_Pin},
    {BT5_GPIO_Port,  BT5_Pin},   {BT6_GPIO_Port,  BT6_Pin},
    {BT7_GPIO_Port,  BT7_Pin},   {BT8_GPIO_Port,  BT8_Pin},
    {BT9_GPIO_Port,  BT9_Pin},   {BT10_GPIO_Port, BT10_Pin},
    {BT11_GPIO_Port, BT11_Pin},  {BT12_GPIO_Port, BT12_Pin}
};

#define BUTTON_COUNT (sizeof(button_pins) / sizeof(button_pins[0])) //12
#define MIN_STABLE_MS 25U

typedef struct {
    bool candidate_pressed;
    bool stable_pressed;
    uint32_t candidate_since_ms;
} ButtonState;

static ButtonState buttons[BUTTON_COUNT];

uint16_t Buttons_Update(uint32_t now_ms) {
    uint16_t held = 0U;

    ButtonState* button = NULL;
    for (unsigned i = 0; i < BUTTON_COUNT; ++i) {

        button = &buttons[i];
        const bool pressed = (HAL_GPIO_ReadPin(button_pins[i].port,
                            button_pins[i].pin) == GPIO_PIN_RESET);

        if (pressed != button->candidate_pressed) {
            button->candidate_pressed = pressed;
            button->candidate_since_ms = now_ms;
        }

        if (now_ms - button->candidate_since_ms >= MIN_STABLE_MS)
            button->stable_pressed = button->candidate_pressed;

        if (button->stable_pressed) {
            held |= (uint16_t)(1U << i);
//            HUB75_SetTest(0, i); // TEST, REMOVE LATER
        }

    }

    return held;
}
