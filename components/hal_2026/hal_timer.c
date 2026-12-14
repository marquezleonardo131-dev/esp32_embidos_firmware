/**
 * @file hal_timer.c
 * @brief Implementacion de la HAL Timer para ESP32.
 *
 * @details Establece la relacion entre la interfaz
 *          de abstraccion HAL y las funciones del
 *          driver timer_2026 mediante punteros.
 *
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta de desarrollo: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see hal_timer.h
 * @see timer_2026.h
 */

#include "hal_timer.h"

/**
 * @brief Tabla de funciones de la HAL Timer.
 *
 * @details Asocia cada miembro de la estructura
 *          hal_timer_t con su correspondiente
 *          funcion del driver timer_2026.
 */
const hal_timer_t HAL_TIMER = {

    .init         = timer_init,

    .start        = timer_start,

    .stop         = timer_stop,

    .reset        = timer_reset,

    .read         = timer_read,

    .set_alarm    = timer_set_alarm,

    .alarm_status = timer_alarm_status,

    .clear_alarm  = timer_clear_alarm

};