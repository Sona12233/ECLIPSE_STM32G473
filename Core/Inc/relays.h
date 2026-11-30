/*
 * relays.h
 *
 *  Created on: Nov 30, 2026
 *      Author: sonam
 */

#ifndef INC_RELAYS_H_
#define INC_RELAYS_H_

#include "main.h"
#include <stdbool.h>

bool Relays_IsReady(void);
HAL_StatusTypeDef Relays_Write(SPI_HandleTypeDef* spi, uint8_t mask);
void Relays_UpdateFromButtons(SPI_HandleTypeDef *spi);

#endif /* INC_RELAYS_H_ */
