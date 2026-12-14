
/**
 * @file hal_gpio.h
 * @brief Capa de abstraccion del hardware GPIO.
 * @details Define una interfaz mediante punteros a funciones
 *          para acceder al driver GPIO del ESP32.
 * @version 1.0
 * @date 2026
 */

#ifndef HAL_GPIO_2026_H
#define HAL_GPIO_2026_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "gpio_2026.h"

/**
 * @struct hal_gpio_t
 * @brief Interfaz de abstraccion GPIO.
 *
 * @details Almacena las direcciones de las funciones
 *          implementadas en el driver gpio_2026.
 */
typedef struct {

    /**
     * @brief Configura un GPIO como salida.
     * @param num Numero del GPIO.
     * @return Codigo de estado de la operacion.
     */
    esp_err_t (*salida)(uint8_t num);

    /**
     * @brief Configura un GPIO como entrada.
     * @param num Numero del GPIO.
     * @param pull_type Tipo de resistencia interna.
     * @return Codigo de estado de la operacion.
     */
    esp_err_t (*entrada)(
        uint8_t num,
        pull_type_e_t pull_type
    );

    /**
     * @brief Escribe un nivel logico en un GPIO.
     * @param num Numero del GPIO.
     * @param state Nivel logico de salida.
     * @return Codigo de estado de la operacion.
     */
    esp_err_t (*write)(
        uint8_t num,
        bool state
    );

    /**
 * @brief Lee el estado logico de un GPIO.
 *
 * @param[in] num Numero del GPIO.
 * @param[out] state Puntero donde se almacena
 *                   el estado logico del GPIO.
 *
 * @retval ESP_OK Lectura exitosa.
 * @retval ESP_ERR_INVALID_ARG Parametro invalido.
 */
esp_err_t (*read)(uint8_t num, bool *state);

} hal_gpio_t;

/**
 * @brief Instancia constante de la interfaz HAL GPIO.
 */
extern const hal_gpio_t HAL_GPIO;

#endif
