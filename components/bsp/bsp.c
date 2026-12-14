/**
 * @file bsp.c
 * @brief Implementacion del BSP para la tarjeta PANTHER48.
 * @details Gestion de dispositivos mediante punteros
 *          a estructuras y funciones de la HAL.
 * @version 1.0
 * @date 2026
 */

#include "bsp.h"
#include "hal_gpio.h"

/************************************************************
                   PUNTERO A LA HAL
 ************************************************************/

static const hal_gpio_t *gpio = &HAL_GPIO;

/************************************************************
                CONFIGURACION LED INDICADOR
 ************************************************************/

bsp_gpio_config_e_t led_indicador = {

    .pin = LED2,
    .inv_logic = false,
    .state = false,
    .state_old = false

};

/************************************************************
                 CONFIGURACION BOTONES
 ************************************************************/

bsp_gpio_config_e_t boton_izquierdo = {

    .pin = BTN_IZQ,
    .pull_mode = PULLUP,
    .inv_logic = true,
    .state = false,
    .state_old = false

};

bsp_gpio_config_e_t boton_derecho = {

    .pin = BTN_DER,
    .pull_mode = PULLUP,
    .inv_logic = true,
    .state = false,
    .state_old = false

};

/************************************************************
                   CONFIGURACION RGB
 ************************************************************/

static bsp_gpio_config_e_t led_rojo = {

    .pin = LEDR,
    .inv_logic = false

};

static bsp_gpio_config_e_t led_verde = {

    .pin = LEDG,
    .inv_logic = false

};

static bsp_gpio_config_e_t led_azul = {

    .pin = LEDB,
    .inv_logic = false

};

/************************************************************
                  INTERFAZ GPIO BASICA
 ************************************************************/

esp_err_t bsp_gpio_salida(uint8_t num) {

    return gpio->salida(num);
}

esp_err_t bsp_gpio_entrada(
    uint8_t num,
    pull_type_e_t pull_type
) {

    return gpio->entrada(num, pull_type);
}

esp_err_t bsp_gpio_write(
    uint8_t num,
    bool state
) {

    return gpio->write(num, state);
}

esp_err_t bsp_gpio_read(uint8_t num, bool *state)
{
    return gpio->read(num, state);
}

/************************************************************
                   ESCRITURA DE LED
 ************************************************************/

esp_err_t bsp_led_write(
    bsp_gpio_config_e_t *led,
    bool state
) {

    if (led == NULL) {

        return ESP_ERR_INVALID_ARG;
    }

    bool nivel;

    if (led->inv_logic) {

        nivel = !state;

    } else {

        nivel = state;
    }

    esp_err_t error =
        gpio->write(led->pin, nivel);

    if (error == ESP_OK) {

        led->state_old = led->state;

        led->state = state;
    }

    return error;
}

/************************************************************
                 LECTURA DE BOTONES
 ************************************************************/

bool bsp_boton_read(
    bsp_gpio_config_e_t *boton
) {

    if (boton == NULL) {

        return false;
    }

    bool nivel = false;

    esp_err_t error = gpio->read(
        boton->pin,
        &nivel
    );

    if (error != ESP_OK) {

        return false;
    }

    boton->state_old = boton->state;

    if (boton->inv_logic) {

        boton->state = !nivel;

    } else {

        boton->state = nivel;
    }

    return boton->state;
}

/************************************************************
                  DETECCION DE PULSACION
 ************************************************************/

bool bsp_boton_pressed(
    bsp_gpio_config_e_t *boton
) {

    if (boton == NULL) {

        return false;
    }

    if (!bsp_boton_read(boton)) {

        return false;
    }

    return (
        boton->state &&
        !boton->state_old
    );
}

/************************************************************
                 INICIALIZACION DE SALIDAS
 ************************************************************/

esp_err_t bsp_init_salidas(void) {

    bsp_gpio_config_e_t *salidas[] = {

        &led_indicador,
        &led_rojo,
        &led_verde,
        &led_azul

    };

    uint8_t cantidad =
        sizeof(salidas) / sizeof(salidas[0]);

    for (uint8_t i = 0; i < cantidad; i++) {

        bsp_gpio_config_e_t *led =
            *(salidas + i);

        esp_err_t error =
            gpio->salida(led->pin);

        if (error != ESP_OK) {

            return error;
        }

        error = bsp_led_write(led, false);

        if (error != ESP_OK) {

            return error;
        }
    }

    return ESP_OK;
}

/************************************************************
                 INICIALIZACION DE ENTRADAS
 ************************************************************/

esp_err_t bsp_init_entradas(void) {

    bsp_gpio_config_e_t *entradas[] = {

        &boton_izquierdo,
        &boton_derecho

    };

    uint8_t cantidad =
        sizeof(entradas) / sizeof(entradas[0]);

    for (uint8_t i = 0; i < cantidad; i++) {

        bsp_gpio_config_e_t *boton =
            *(entradas + i);

        esp_err_t error =
            gpio->entrada(
                boton->pin,
                boton->pull_mode
            );

        if (error != ESP_OK) {

            return error;
        }

        bool nivel = false;

error = gpio->read(
    boton->pin,
    &nivel
);

if (error != ESP_OK) {

    return error;
}

boton->state = boton->inv_logic ? !nivel : nivel;

boton->state_old = boton->state;
    }

    return ESP_OK;
}

/************************************************************
                      CONTROL RGB
 ************************************************************/

esp_err_t bsp_rgb_write(
    bsp_rgb_color_t color
) {

    bool rojo = false;
    bool verde = false;
    bool azul = false;

    switch (color) {

        case RGB_APAGADO:
            break;

        case RGB_ROJO:
            rojo = true;
            break;

        case RGB_VERDE:
            verde = true;
            break;

        case RGB_AZUL:
            azul = true;
            break;

        case RGB_CIAN:
            verde = true;
            azul = true;
            break;

        case RGB_MAGENTA:
            rojo = true;
            azul = true;
            break;

        case RGB_AMARILLO:
            rojo = true;
            verde = true;
            break;

        case RGB_BLANCO:
            rojo = true;
            verde = true;
            azul = true;
            break;

        default:
            return ESP_ERR_INVALID_ARG;
    }

    esp_err_t error;

    error = bsp_led_write(&led_rojo, rojo);

    if (error != ESP_OK) {

        return error;
    }

    error = bsp_led_write(&led_verde, verde);

    if (error != ESP_OK) {

        return error;
    }

    return bsp_led_write(&led_azul, azul);
}

/************************************************************
               INICIALIZACION DE LA TARJETA
 ************************************************************/

esp_err_t bsp_gpio_board(void) {

    esp_err_t error = bsp_init_salidas();

    if (error != ESP_OK) {

        return error;
    }

    error = bsp_init_entradas();

    if (error != ESP_OK) {

        return error;
    }

    return ESP_OK;
}
