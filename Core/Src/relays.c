/*
 * relays.c
 *
 *  Created on: Nov 30, 2026
 *      Author: sonam
 */

#include "relays.h"
#include "buttons.h"
#include "hub75e.h"

#define RELAY_COUNT 8U

bool Relays_IsReady(void) {
    return
	HAL_GPIO_ReadPin(RELAY_RST_GPIO_Port, RELAY_RST_Pin) == GPIO_PIN_SET;
}

static void WaitSpiGuardTime(void) {
    /* At least 32 CPU cycles, about 333 ns at 96 MHz. */
    for (unsigned i = 0; i < 32U; ++i) {
        __NOP();
    }
}

HAL_StatusTypeDef Relays_Write(SPI_HandleTypeDef* spi, uint8_t mask) {
    if (!Relays_IsReady()) {
        return HAL_BUSY;
    }

    HAL_GPIO_WritePin(RELAY_NCS_GPIO_Port, RELAY_NCS_Pin, GPIO_PIN_RESET);
    WaitSpiGuardTime();

    const HAL_StatusTypeDef status = HAL_SPI_Transmit(spi, &mask, 1U, 2U);

    WaitSpiGuardTime();
    HAL_GPIO_WritePin(RELAY_NCS_GPIO_Port, RELAY_NCS_Pin, GPIO_PIN_SET);
    WaitSpiGuardTime();

    return status;
}

void Relays_Test(SPI_HandleTypeDef* spi) {
    HAL_Delay(50);  /* Give the relay driver time to come out of reset. */

    volatile HAL_StatusTypeDef on_status = Relays_Write(spi, 0x01U);
    if (on_status != HAL_OK) {
        return;  /* Inspect on_status here in the debugger. */
    }

    HAL_Delay(2000);

    volatile HAL_StatusTypeDef off_status = Relays_Write(spi, 0x00U);
    (void)off_status;

}

void Relays_UpdateFromButtons(SPI_HandleTypeDef* spi) {
    static const uint8_t relay_for_button[] = {
        0x01U, 0x02U, 0x04U, 0x08U,  /* BT1 through BT4 */
        0x10U, 0x20U, 0x40U, 0x80U   /* BT5 through BT8 */
    };
    static bool relays_initialized;
    static uint8_t last_relay_mask;

    const uint16_t held = Buttons_Update(HAL_GetTick());
    uint8_t requested = 0U;


    for (unsigned i = 0; i < RELAY_COUNT; ++i) {
        // This matches only when button i is the only button held.
        if (held == (1U << i)) {
            requested = relay_for_button[i];
            break;
        }
    }

    if (!Relays_IsReady()) {
        relays_initialized = false;
        HUB75_ClearPixel(31, 63);
        return;
    }

    //Test Remove later
    if (Relays_IsReady()) HUB75_SetPixel(31, 63);

    if (!relays_initialized) {
        /* Start with all outputs off after startup or a transfer error. */
        if (Relays_Write(spi, 0U) == HAL_OK) {
            last_relay_mask = 0U;
            relays_initialized = true;
            HUB75_SetPixel(31, 62);
        }
        return;
    }

    if (requested != last_relay_mask) {
        if (Relays_Write(spi, requested) == HAL_OK) {
            last_relay_mask = requested;
            HUB75_SetPixel(30, requested);
        }
         else
            relays_initialized = false;

    }
}
