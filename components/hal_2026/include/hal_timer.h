/**
 * @file hal_timer.h
 * @brief Capa de abstraccion de hardware para el Timer.
 *
 * @details Define una interfaz mediante punteros a funciones
 *          para acceder al driver timer_2026 sin realizar
 *          acceso directo a los registros del ESP32.
 *
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta de desarrollo: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see timer_2026.h
 * @see hal_timer.c
 */

#ifndef HAL_TIMER_2026_H
#define HAL_TIMER_2026_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "timer_2026.h"

/**
 * @brief Interfaz de abstraccion del Timer.
 *
 * @details Cada miembro almacena la direccion de una
 *          funcion implementada en el driver Timer.
 *
 * @note El acceso directo a registros de memoria
 *       se realiza dentro del driver timer_2026.
 */
typedef struct {

    /**
     * @brief Inicializa y configura un temporizador.
     *
     * @param num Temporizador seleccionado.
     * @param divider Divisor de frecuencia.
     * @param direction Direccion de conteo.
     * @param reload Modo de recarga.
     *
     * @return Codigo de error ESP-IDF.
     */
    esp_err_t (*init)(
        timer_num_e_t num,
        uint32_t divider,
        timer_direction_e_t direction,
        timer_reload_e_t reload
    );

    /**
     * @brief Inicia el contador del temporizador.
     *
     * @param num Temporizador seleccionado.
     * @return Codigo de error ESP-IDF.
     */
    esp_err_t (*start)(
        timer_num_e_t num
    );

    /**
     * @brief Detiene el contador del temporizador.
     *
     * @param num Temporizador seleccionado.
     * @return Codigo de error ESP-IDF.
     */
    esp_err_t (*stop)(
        timer_num_e_t num
    );

    /**
     * @brief Reinicia el contador a cero.
     *
     * @param num Temporizador seleccionado.
     * @return Codigo de error ESP-IDF.
     */
    esp_err_t (*reset)(
        timer_num_e_t num
    );

    /**
     * @brief Lee el valor actual del contador.
     *
     * @param[in] num Temporizador seleccionado.
     * @param[out] value Puntero donde se almacena
     *                   el valor del contador.
     *
     * @return Codigo de error ESP-IDF.
     */
    esp_err_t (*read)(
        timer_num_e_t num,
        uint64_t *value
    );

    /**
     * @brief Configura y habilita una alarma.
     *
     * @param num Temporizador seleccionado.
     * @param value Valor de alarma en ticks.
     *
     * @return Codigo de error ESP-IDF.
     */
    esp_err_t (*set_alarm)(
        timer_num_e_t num,
        uint64_t value
    );

    /**
     * @brief Consulta el estado de una alarma.
     *
     * @param[in] num Temporizador seleccionado.
     * @param[out] state Estado de la alarma.
     *
     * @return Codigo de error ESP-IDF.
     *
     * @note La consulta se realiza mediante polling.
     */
    esp_err_t (*alarm_status)(
        timer_num_e_t num,
        bool *state
    );

    /**
     * @brief Limpia y rearma una alarma.
     *
     * @param num Temporizador seleccionado.
     * @return Codigo de error ESP-IDF.
     */
    esp_err_t (*clear_alarm)(
        timer_num_e_t num
    );

} hal_timer_t;

/**
 * @brief Instancia publica de la HAL Timer.
 *
 * @details Contiene los punteros a las funciones
 *          implementadas en el driver timer_2026.
 */
extern const hal_timer_t HAL_TIMER;

#endif