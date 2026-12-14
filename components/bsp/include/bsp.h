
/**
 * @file bsp.h
 * @brief Board Support Package para la tarjeta PANTHER48.
 * @details Define los recursos de hardware de la tarjeta
 *          y su interfaz de acceso mediante la HAL GPIO.
 * @version 1.0
 * @date 2026
 */

#ifndef BSP_H
#define BSP_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "hal_gpio.h"

/************************************************************
                 CONFIGURACION DE HARDWARE
 ************************************************************/

/** @brief Pines de los LED indicadores. */
#define LED2   2
#define LED4   4
#define LED5   5
#define LED16 16
#define LED17 17

/** @brief Pines del LED RGB. */
typedef enum {
    LEDB = 12,
    LEDG = 13,
    LEDR = 14
} led_rgb_e_t;

/** @brief Pines de los botones. */
typedef enum {
    BTN_IZQ = 18,
    BTN_DER = 19
} boton_e_t;

/** @brief Pines de los sensores. */
typedef enum {
    LDR = 39,
    NTC = 36
} sensores_e_t;

/** @brief Pines de comunicacion OLED. */
typedef enum {
    SDA = 21,
    SLA = 22
} oled_e_t;

/** @brief Colores disponibles del LED RGB. */
typedef enum {
    RGB_APAGADO,
    RGB_ROJO,
    RGB_VERDE,
    RGB_AZUL,
    RGB_CIAN,
    RGB_MAGENTA,
    RGB_AMARILLO,
    RGB_BLANCO
} bsp_rgb_color_t;

/** @brief Puntero a funcion de interrupcion GPIO. */
typedef void (*isr_gpio_t)(void *arg);

/************************************************************
                       ESTRUCTURAS
 ************************************************************/

/**
 * @struct pwm_t
 * @brief Configuracion de una salida PWM.
 */
typedef struct {

    uint8_t timer;
    uint8_t frec;
    uint8_t resolution;
    uint8_t channel;

    union {
        uint8_t duty;
        uint8_t duty_percent;
    } pwm_value;

} pwm_t;

/**
 * @struct bsp_gpio_config_e_t
 * @brief Configuracion y estado de un dispositivo GPIO.
 */
typedef struct {

    uint8_t pin;
    gpio_mode_e_t mode;
    pull_type_e_t pull_mode;
    uint8_t intr_type;
    bool inv_logic;
    uint8_t state;
    uint8_t state_old;
    isr_gpio_t callback;
    pwm_t pwm;

} bsp_gpio_config_e_t;

/************************************************************
                  DISPOSITIVOS DE LA TARJETA
 ************************************************************/

/** @brief LED indicador principal. */
extern bsp_gpio_config_e_t led_indicador;

/** @brief Boton izquierdo de la tarjeta. */
extern bsp_gpio_config_e_t boton_izquierdo;

/** @brief Boton derecho de la tarjeta. */
extern bsp_gpio_config_e_t boton_derecho;

/************************************************************
                   INTERFAZ DE INICIALIZACION
 ************************************************************/

/** @brief Inicializa las salidas de la tarjeta. */
esp_err_t bsp_init_salidas(void);

/** @brief Inicializa las entradas de la tarjeta. */
esp_err_t bsp_init_entradas(void);

/** @brief Inicializa los dispositivos GPIO de la tarjeta. */
esp_err_t bsp_gpio_board(void);

/************************************************************
                     INTERFAZ GPIO
 ************************************************************/

/**
 * @brief Configura un GPIO como salida.
 * @param num Numero del GPIO.
 * @return Estado de la operacion.
 */
esp_err_t bsp_gpio_salida(uint8_t num);

/**
 * @brief Configura un GPIO como entrada.
 * @param num Numero del GPIO.
 * @param pull_type Configuracion de resistencia interna.
 * @return Estado de la operacion.
 */
esp_err_t bsp_gpio_entrada(
    uint8_t num,
    pull_type_e_t pull_type
);

/**
 * @brief Escribe un nivel logico en un GPIO.
 * @param num Numero del GPIO.
 * @param state Nivel logico.
 * @return Estado de la operacion.
 */
esp_err_t bsp_gpio_write(
    uint8_t num,
    bool state
);

/**
 * @brief Lee el nivel logico de un GPIO.
 * @param num Numero del GPIO.
 * @param[out] state Puntero donde se almacena
 *                   el nivel logico del pin.
 * @return Estado de la operacion.
 */
esp_err_t bsp_gpio_read(uint8_t num, bool *state);

/************************************************************
                   INTERFAZ DE DISPOSITIVOS
 ************************************************************/

/**
 * @brief Controla un LED mediante un puntero.
 * @param led Puntero a la estructura del LED.
 * @param state Estado logico deseado.
 * @return Estado de la operacion.
 */
esp_err_t bsp_led_write(
    bsp_gpio_config_e_t *led,
    bool state
);

/**
 * @brief Lee el estado logico de un boton.
 * @param boton Puntero a la estructura del boton.
 * @return Estado del boton.
 */
bool bsp_boton_read(
    bsp_gpio_config_e_t *boton
);

/**
 * @brief Detecta una nueva pulsacion del boton.
 * @param boton Puntero a la estructura del boton.
 * @return true cuando se detecta una pulsacion.
 */
bool bsp_boton_pressed(
    bsp_gpio_config_e_t *boton
);

/**
 * @brief Establece el color del LED RGB.
 * @param color Color seleccionado.
 * @return Estado de la operacion.
 */
esp_err_t bsp_rgb_write(
    bsp_rgb_color_t color
);

#endif
