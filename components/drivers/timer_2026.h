
/**
 * @file timer_2026.h
 * @brief Interfaz publica del driver Timer para ESP32.
 *
 * @details Contiene las enumeraciones y los prototipos
 * de funciones para configurar, controlar y consultar
 * los temporizadores T0 y T1 del grupo 0.
 *
 * @author Leonardo Marquez
 * @version 1.0
 *
 * @note Tarjeta de desarrollo: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see timer_config_2026.h
 * @see timer_2026.c
 */

#ifndef TIMER_2026_H
#define TIMER_2026_H

#include "esp_err.h"
#include "esp_log.h"
#include <stdbool.h>
#include <stdint.h>


/* ================= ENUMERACIONES ================= */

/**
 * @defgroup timer_types Tipos de datos del Timer
 * @brief Enumeraciones para configurar el temporizador.
 * @{
 */

/**
 * @brief Seleccion del temporizador del grupo 0.
 */
typedef enum {
    TIMER_0 = 0, /**< Temporizador 0. */
    TIMER_1 = 1  /**< Temporizador 1. */
} timer_num_e_t;

/**
 * @brief Direccion de conteo del temporizador.
 */
typedef enum {
    TIMER_DOWN = 0, /**< Conteo descendente. */
    TIMER_UP   = 1  /**< Conteo ascendente. */
} timer_direction_e_t;

/**
 * @brief Modo de recarga del temporizador.
 */
typedef enum {
    TIMER_MANUAL = 0, /**< Sin recarga automatica. */
    TIMER_AUTO   = 1  /**< Con recarga automatica. */
} timer_reload_e_t;

/** @} */


/* ================= PROTOTIPOS DE FUNCIONES ================= */

/**
 * @defgroup timer_functions Funciones del Timer
 * @brief Interfaz publica para el control del temporizador.
 * @{
 */

/**
 * @brief Inicializa y configura el temporizador.
 *
 * @param num Temporizador seleccionado.
 * @param divider Divisor de frecuencia (2 a 65536).
 * @param direction Direccion de conteo.
 * @param reload Modo de recarga.
 *
 * @retval ESP_OK Configuracion exitosa.
 * @retval ESP_ERR_INVALID_ARG Parametro invalido.
 *
 * @note El temporizador permanece detenido
 * hasta llamar a timer_start().
 */
extern esp_err_t timer_init(
    timer_num_e_t num,
    uint32_t divider,
    timer_direction_e_t direction,
    timer_reload_e_t reload
);

/**
 * @brief Inicia el contador del temporizador.
 *
 * @param num Temporizador seleccionado.
 *
 * @retval ESP_OK Operacion exitosa.
 * @retval ESP_ERR_INVALID_ARG Temporizador invalido.
 */
extern esp_err_t timer_start(timer_num_e_t num);

/**
 * @brief Detiene el contador del temporizador.
 *
 * @param num Temporizador seleccionado.
 *
 * @retval ESP_OK Operacion exitosa.
 * @retval ESP_ERR_INVALID_ARG Temporizador invalido.
 */
extern esp_err_t timer_stop(timer_num_e_t num);

/**
 * @brief Reinicia el valor del contador a cero.
 *
 * @param num Temporizador seleccionado.
 *
 * @retval ESP_OK Operacion exitosa.
 * @retval ESP_ERR_INVALID_ARG Temporizador invalido.
 */
extern esp_err_t timer_reset(timer_num_e_t num);

/**
 * @brief Obtiene el valor actual del contador.
 *
 * @param[in] num Temporizador seleccionado.
 * @param[out] value Puntero donde se almacena
 * el valor del contador de 64 bits.
 *
 * @retval ESP_OK Lectura exitosa.
 * @retval ESP_ERR_INVALID_ARG Parametro invalido.
 */
extern esp_err_t timer_read(
    timer_num_e_t num,
    uint64_t *value
);

/**
 * @brief Configura y habilita una alarma.
 *
 * @param num Temporizador seleccionado.
 * @param value Valor de alarma expresado en ticks.
 *
 * @retval ESP_OK Configuracion exitosa.
 * @retval ESP_ERR_INVALID_ARG Temporizador invalido.
 */
extern esp_err_t timer_set_alarm(
    timer_num_e_t num,
    uint64_t value
);

/**
 * @brief Consulta el estado de la alarma.
 *
 * @param[in] num Temporizador seleccionado.
 * @param[out] state Estado de la alarma.
 * true si existe un evento pendiente,
 * false en caso contrario.
 *
 * @retval ESP_OK Consulta exitosa.
 * @retval ESP_ERR_INVALID_ARG Parametro invalido.
 *
 * @note La consulta se realiza mediante polling.
 */
extern esp_err_t timer_alarm_status(
    timer_num_e_t num,
    bool *state
);

/**
 * @brief Limpia el evento pendiente y rearma la alarma.
 *
 * @param num Temporizador seleccionado.
 *
 * @retval ESP_OK Operacion exitosa.
 * @retval ESP_ERR_INVALID_ARG Temporizador invalido.
 */
extern esp_err_t timer_clear_alarm(timer_num_e_t num);

/** @} */

#endif
