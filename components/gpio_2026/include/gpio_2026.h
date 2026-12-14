
/**
 * @file gpio_2026.h
 * @brief Interfaz publica del driver GPIO para ESP32.
 *
 * @details Contiene las enumeraciones y los prototipos
 * de funciones para configurar, escribir y leer los
 * pines GPIO mediante el acceso directo a registros.
 *
 * @author Alfredo Chacon
 * @author Leonardo Marquez (modificaciones)
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta de desarrollo: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see gpio_config_2026.h
 * @see gpio_2026.c
 */

#ifndef GPIO_2026_H
#define GPIO_2026_H

#include "esp_err.h"
#include "esp_log.h"
#include <stdbool.h>
#include <stdint.h>


/* ================= ENUMERACIONES ================= */

/**
 * @defgroup gpio_types Tipos de datos GPIO
 * @brief Enumeraciones para configurar los pines GPIO.
 *
 * @{
 */

/**
 * @brief Tipo de resistencia interna del GPIO.
 *
 * @note Los GPIO 34 al 39 no disponen de resistencias
 * internas pull-up ni pull-down.
 */
typedef enum {
    NONE_PULL = 0, /**< Sin resistencia interna. */
    PULLUP,        /**< Resistencia pull-up. */
    PULLDOWN       /**< Resistencia pull-down. */
} pull_type_e_t;


/**
 * @brief Modos de operacion del GPIO.
 *
 * @note OUTPWM se reserva para una futura implementacion.
 */
typedef enum {
    INPUT = 0, /**< GPIO configurado como entrada. */
    OUTPUT,    /**< GPIO configurado como salida. */
    OUTPWM     /**< Modo reservado para salida PWM. */
} gpio_mode_e_t;

/** @} */


/* ================= PROTOTIPOS DE FUNCIONES ================= */

/**
 * @defgroup gpio_functions Funciones del GPIO
 * @brief Interfaz publica para el control de los pines GPIO.
 *
 * @{
 */

/**
 * @brief Configura un GPIO como salida digital.
 *
 * @details Selecciona la funcion GPIO y habilita
 * la salida digital del pin correspondiente.
 *
 * @param[in] num Numero del GPIO.
 *
 * @retval ESP_OK Configuracion exitosa.
 * @retval ESP_ERR_INVALID_ARG GPIO invalido o
 * exclusivamente de entrada.
 *
 * @warning Los GPIO 34 al 39 no admiten configuracion
 * como salida digital.
 */
extern esp_err_t gpio_salida(uint8_t num);


/**
 * @brief Configura un GPIO como entrada digital.
 *
 * @details Habilita la entrada del pin y configura
 * el tipo de resistencia interna seleccionado.
 *
 * @param[in] num Numero del GPIO.
 * @param[in] pull_type Tipo de resistencia interna.
 *
 * @retval ESP_OK Configuracion exitosa.
 * @retval ESP_ERR_INVALID_ARG GPIO o resistencia invalida.
 *
 * @note Utilizar NONE_PULL en los GPIO 34 al 39.
 *
 * @see pull_type_e_t
 */
extern esp_err_t gpio_entrada(
    uint8_t num,
    pull_type_e_t pull_type
);


/**
 * @brief Escribe un estado logico en un GPIO.
 *
 * @details Modifica el nivel logico de salida mediante
 * los registros de escritura del banco correspondiente.
 *
 * @param[in] num Numero del GPIO.
 * @param[in] state Estado logico de salida.
 * - true: nivel alto.
 * - false: nivel bajo.
 *
 * @retval ESP_OK Escritura exitosa.
 * @retval ESP_ERR_INVALID_ARG GPIO invalido para salida.
 *
 * @pre El GPIO debe configurarse previamente como salida.
 *
 * @see gpio_salida()
 */
extern esp_err_t gpio_write(
    uint8_t num,
    bool state
);


/**
 * @brief Lee el estado logico de un GPIO.
 *
 * @details Consulta el registro de entrada del banco
 * correspondiente y almacena el estado logico del pin.
 *
 * @param[in] num Numero del GPIO.
 * @param[out] state Puntero donde se almacena
 * el estado logico de entrada.
 * - true: nivel alto.
 * - false: nivel bajo.
 *
 * @retval ESP_OK Lectura exitosa.
 * @retval ESP_ERR_INVALID_ARG GPIO o puntero invalido.
 *
 * @pre El GPIO debe tener habilitada la entrada digital.
 *
 * @see gpio_entrada()
 */
extern esp_err_t gpio_read(
    uint8_t num,
    bool *state
);

/** @} */

#endif
