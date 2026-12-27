/*
 * buttons.h
 *
 *  Created on: Nov 30, 2026
 *      Author: sonam
 */

#ifndef INC_BUTTONS_H_
#define INC_BUTTONS_H_

#include <stdint.h>
#include <stdbool.h>

// Bit 0 is BT1, bit 1 is BTT2, and so on.
uint16_t Buttons_Update(uint32_t now_ms);

bool Buttons_is_PLUS_pressed(uint32_t now_ms);
bool Buttons_is_OK_pressed(uint32_t now_ms);
bool Buttons_is_MINUS_pressed(uint32_t now_ms);


#endif /* INC_BUTTONS_H_ */
