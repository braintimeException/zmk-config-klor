#include <zephyr/init.h>
#include <zephyr/logging/log.h>
#include <hal/nrf_uarte.h>

LOG_MODULE_REGISTER(ps2_baud_override, CONFIG_ZMK_LOG_LEVEL);

/*
 * HP tc4400 Synaptics TouchStyk (TS42PG017 / 920-354-3RA) clocks at ~13,315 Hz at 3.3V.
 * Zephyr's nrf-uarte lookup table only offers 9600 or 14400, so override the fractional
 * UARTE0->BAUDRATE register directly after uart0/ps2_uart init:
 *   0x00369000 * 16,000,000 / 2^32 = 13,321.0 Hz (0.04% error).
 */
#define SYNAPTICS_TS42_BAUDRATE_REG 0x00369000UL

static int ps2_uart_baud_override(void) {
    nrf_uarte_baudrate_set(NRF_UARTE0, (nrf_uarte_baudrate_t)SYNAPTICS_TS42_BAUDRATE_REG);
    LOG_INF("Set NRF_UARTE0->BAUDRATE = 0x%08x (~13321 Hz)", (uint32_t)NRF_UARTE0->BAUDRATE);
    return 0;
}

SYS_INIT(ps2_uart_baud_override, POST_KERNEL, 99);
