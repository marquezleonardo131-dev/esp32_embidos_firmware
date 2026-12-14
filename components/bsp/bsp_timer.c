/**
 * @file bsp_timer.c
 * @brief Implementacion del BSP Timer.
 *
 * @details Configura y controla los temporizadores
 *          mediante la interfaz HAL_TIMER.
 *
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see bsp_timer.h
 * @see hal_timer.h
 */

#include <stddef.h>
#include "bsp_timer.h"

/**
 * @brief Puntero a la interfaz HAL Timer.
 */
static const hal_timer_t *timer = &HAL_TIMER;

/**
 * @brief Configuracion predeterminada del temporizador.
 *
 * @details Utiliza un divisor de 80 y una alarma
 *          de 1000000 ticks, equivalente a un segundo
 *          cuando el reloj APB funciona a 80 MHz.
 */
bsp_timer_config_t timer_aplicacion = {

    .num = BSP_TIMER_APP,

    .divider = BSP_TIMER_DIVIDER,

    .direction = TIMER_UP,

    .reload = TIMER_AUTO,

    .alarm_value = 1000000ULL

};

/************************************************************
              INICIALIZACION DEL TEMPORIZADOR
 ************************************************************/

esp_err_t bsp_timer_init(
    const bsp_timer_config_t *config
) {

    if (config == NULL) {

        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t error = timer->init(
        config->num,
        config->divider,
        config->direction,
        config->reload
    );

    if (error != ESP_OK) {

        return error;
    }

    error = timer->reset(config->num);

    if (error != ESP_OK) {

        return error;
    }

    error = timer->set_alarm(
        config->num,
        config->alarm_value
    );

    return error;
}

/************************************************************
                  INICIO DEL TEMPORIZADOR
 ************************************************************/

esp_err_t bsp_timer_start(timer_num_e_t num) {

    return timer->start(num);
}

/************************************************************
                 DETENCION DEL TEMPORIZADOR
 ************************************************************/

esp_err_t bsp_timer_stop(timer_num_e_t num) {

    return timer->stop(num);
}

/************************************************************
                  REINICIO DEL CONTADOR
 ************************************************************/

esp_err_t bsp_timer_reset(timer_num_e_t num) {

    return timer->reset(num);
}

/************************************************************
                    LECTURA DEL CONTADOR
 ************************************************************/

esp_err_t bsp_timer_read(
    timer_num_e_t num,
    uint64_t *value
) {

    return timer->read(num, value);
}

/************************************************************
                  CONFIGURACION DE ALARMA
 ************************************************************/

esp_err_t bsp_timer_set_alarm(
    timer_num_e_t num,
    uint64_t value
) {

    return timer->set_alarm(num, value);
}

/************************************************************
                    ESTADO DE LA ALARMA
 ************************************************************/

esp_err_t bsp_timer_alarm_status(
    timer_num_e_t num,
    bool *state
) {

    return timer->alarm_status(num, state);
}

/************************************************************
                   LIMPIEZA DE LA ALARMA
 ************************************************************/

esp_err_t bsp_timer_clear_alarm(
    timer_num_e_t num
) {

    return timer->clear_alarm(num);
}

/************************************************************
              INICIALIZACION TIMER DE LA TARJETA
 ************************************************************/

esp_err_t bsp_timer_board(void) {

    return bsp_timer_init(&timer_aplicacion);
}