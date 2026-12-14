
/**
 * @file hal_gpio.c
 * @brief Implementacion de la interfaz HAL GPIO.
 * @details Vincula la capa de abstraccion con las
 *          funciones del driver gpio_2026 mediante
 *          punteros a funciones.
 * @version 1.0
 * @date 2026
 */

#include "hal_gpio.h"

/**
 * @brief Tabla de funciones del hardware GPIO.
 *
 * @details Cada miembro almacena la direccion de una
 *          funcion implementada en el driver GPIO.
 *
 * @note El acceso directo a registros de memoria
 *       se realiza dentro del driver gpio_2026.
 */
const hal_gpio_t HAL_GPIO = {

    .salida  = gpio_salida,
    .entrada = gpio_entrada,
    .write   = gpio_write,
    .ready   = gpio_ready

};
