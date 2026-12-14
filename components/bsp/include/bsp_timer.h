/**
 * @file bsp_timer.h
 * @brief Interfaz BSP para los temporizadores de la tarjeta.
 *
 * @details Proporciona funciones para configurar y controlar
 *          los temporizadores mediante la HAL Timer.
 *
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see hal_timer.h
 * @see bsp_timer.c
 */

#ifndef BSP_TIMER_H
#define BSP_TIMER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "hal_timer.h"

/**
 * @brief Frecuencia de referencia del reloj APB.
 */
#define BSP_TIMER_CLOCK_HZ 80000000UL

/**
 * @brief Divisor para obtener una frecuencia de 1 MHz.
 */
#define BSP_TIMER_DIVIDER 80U

/**
 * @brief Frecuencia del contador en Hz.
 */
#define BSP_TIMER_FREQ_HZ 1000000UL

/**
 * @brief Temporizador seleccionado para la aplicacion.
 */
#define BSP_TIMER_APP TIMER_0

/**
 * @brief Estructura de configuracion del temporizador.
 */
typedef struct {

    timer_num_e_t num;           /**< Temporizador seleccionado. */

    uint32_t divider;            /**< Divisor de frecuencia. */

    timer_direction_e_t direction; /**< Direccion de conteo. */

    timer_reload_e_t reload;     /**< Modo de recarga. */

    uint64_t alarm_value;        /**< Valor de alarma en ticks. */

} bsp_timer_config_t;

/**
 * @brief Configuracion del temporizador de la aplicacion.
 */
extern bsp_timer_config_t timer_aplicacion;

/**
 * @brief Inicializa un temporizador.
 *
 * @param[in] config Configuracion del temporizador.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_init(
    const bsp_timer_config_t *config
);

/**
 * @brief Inicia el temporizador.
 *
 * @param num Temporizador seleccionado.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_start(timer_num_e_t num);

/**
 * @brief Detiene el temporizador.
 *
 * @param num Temporizador seleccionado.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_stop(timer_num_e_t num);

/**
 * @brief Reinicia el contador.
 *
 * @param num Temporizador seleccionado.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_reset(timer_num_e_t num);

/**
 * @brief Lee el valor actual del contador.
 *
 * @param[in] num Temporizador seleccionado.
 * @param[out] value Valor del contador en ticks.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_read(
    timer_num_e_t num,
    uint64_t *value
);

/**
 * @brief Configura el valor de alarma.
 *
 * @param num Temporizador seleccionado.
 * @param value Valor de alarma en ticks.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_set_alarm(
    timer_num_e_t num,
    uint64_t value
);

/**
 * @brief Consulta si existe una alarma pendiente.
 *
 * @param[in] num Temporizador seleccionado.
 * @param[out] state Estado de la alarma.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_alarm_status(
    timer_num_e_t num,
    bool *state
);

/**
 * @brief Limpia y rearma la alarma.
 *
 * @param num Temporizador seleccionado.
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_clear_alarm(
    timer_num_e_t num
);

/**
 * @brief Inicializa el temporizador de la tarjeta.
 *
 * @return Codigo de error ESP-IDF.
 */
esp_err_t bsp_timer_board(void);

#endif