
/**
 * @file timer_2026.c
 * @brief Implementacion del driver Timer para ESP32.
 *
 * @details Permite configurar, iniciar, detener y consultar
 * los temporizadores T0 y T1 del grupo 0 mediante el
 * acceso directo a los registros del hardware.
 *
 * @author Leonardo Marquez
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta de desarrollo: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see timer_2026.h
 * @see timer_config_2026.h
 */

#include <stddef.h>

#include "esp_err.h"
#include "esp_log.h"

#include "timer_2026.h"
#include "timer_config_2026.h"

#include "esp_private/periph_ctrl.h"
#include "soc/periph_defs.h"


/* ================= FUNCIONES PRIVADAS ================= */

/**
 * @defgroup timer_private Funciones privadas del Timer
 * @brief Funciones auxiliares de uso interno del driver.
 * @{
 */

/**
 * @brief Verifica si el temporizador seleccionado es valido.
 *
 * @param num Temporizador seleccionado.
 *
 * @retval ESP_OK Temporizador valido.
 * @retval ESP_ERR_INVALID_ARG Temporizador invalido.
 */
static esp_err_t valid_timer(timer_num_e_t num)
{
    const char *tag = "valid_timer";

    if (IS_TIMER(num)) {
        return ESP_OK;
    }

    ESP_LOGE(tag, "Error: Timer invalido");

    return ESP_ERR_INVALID_ARG;
}

/** @} */


/* ================= INICIALIZACION ================= */

/** @copydoc timer_init */
esp_err_t timer_init(
    timer_num_e_t num,
    uint32_t divider,
    timer_direction_e_t direction,
    timer_reload_e_t reload)
{
    const char *tag = "timer_init";

    // Validar temporizador
    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Validar divisor de frecuencia
    if (!IS_DIVIDER(divider)) {
        ESP_LOGE(tag, "Error: Divisor invalido");
        return ESP_ERR_INVALID_ARG;
    }

    // Validar direccion de conteo
    if (direction != TIMER_UP &&
        direction != TIMER_DOWN) {
        ESP_LOGE(tag, "Error: Direccion invalida");
        return ESP_ERR_INVALID_ARG;
    }

    // Validar modo de recarga
    if (reload != TIMER_AUTO &&
        reload != TIMER_MANUAL) {
        ESP_LOGE(tag, "Error: Recarga invalida");
        return ESP_ERR_INVALID_ARG;
    }

    // Habilitar reloj del grupo 0 una sola vez
    static bool clock_enabled = false;

    if (!clock_enabled) {
        periph_module_enable(PERIPH_TIMG0_MODULE);
        clock_enabled = true;
    }

    // Seleccionar registro de configuracion
    volatile uint32_t *config;

    if (num == TIMER_0) {
        config = ptr_timg_t0config;
    } else {
        config = ptr_timg_t1config;
    }

    // Detener y limpiar configuracion
    *config = 0;

    // Configurar divisor de frecuencia
    *config |= ((divider << TIMER_DIVIDER_SHIFT)
                & TIMER_DIVIDER_MASK);

    // Configurar direccion de conteo
    if (direction == TIMER_UP) {
        *config |= TIMER_INCREASE;
    }

    // Configurar recarga automatica
    if (reload == TIMER_AUTO) {
        *config |= TIMER_AUTORELOAD;
    }

    // Habilitar generacion de evento por nivel
    *config |= TIMER_LEVEL_INT_EN;

    // Deshabilitar envio de interrupciones a la CPU
    // y limpiar eventos pendientes
    if (num == TIMER_0) {
        *ptr_timg_int_ena &= ~TIMER0_INT;
        *ptr_timg_int_clr = TIMER0_INT;
    } else {
        *ptr_timg_int_ena &= ~TIMER1_INT;
        *ptr_timg_int_clr = TIMER1_INT;
    }

    // Inicializar contador en cero
    return timer_reset(num);
}


/* ================= CONTROL DEL CONTADOR ================= */

/** @copydoc timer_start */
esp_err_t timer_start(timer_num_e_t num)
{
    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Habilitar contador
    if (num == TIMER_0) {
        *ptr_timg_t0config |= TIMER_EN;
    } else {
        *ptr_timg_t1config |= TIMER_EN;
    }

    return ESP_OK;
}


/** @copydoc timer_stop */
esp_err_t timer_stop(timer_num_e_t num)
{
    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Deshabilitar contador
    if (num == TIMER_0) {
        *ptr_timg_t0config &= ~TIMER_EN;
    } else {
        *ptr_timg_t1config &= ~TIMER_EN;
    }

    return ESP_OK;
}


/* ================= REINICIO DEL CONTADOR ================= */

/** @copydoc timer_reset */
esp_err_t timer_reset(timer_num_e_t num)
{
    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    if (num == TIMER_0) {

        // Establecer valor de recarga en cero
        *ptr_timg_t0loadlo = 0;
        *ptr_timg_t0loadhi = 0;

        // Aplicar valor al contador
        *ptr_timg_t0load = 1;

    } else {

        // Establecer valor de recarga en cero
        *ptr_timg_t1loadlo = 0;
        *ptr_timg_t1loadhi = 0;

        // Aplicar valor al contador
        *ptr_timg_t1load = 1;
    }

    return ESP_OK;
}


/* ================= LECTURA DEL CONTADOR ================= */

/** @copydoc timer_read */
esp_err_t timer_read(
    timer_num_e_t num,
    uint64_t *value)
{
    const char *tag = "timer_read";

    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Validar puntero de salida
    if (value == NULL) {
        ESP_LOGE(tag, "Error: Puntero invalido");
        return ESP_ERR_INVALID_ARG;
    }

    uint32_t low;
    uint32_t high;

    if (num == TIMER_0) {

        // Capturar valor actual del contador
        *ptr_timg_t0update = 1;

        // Leer registros de 32 bits
        low  = *ptr_timg_t0lo;
        high = *ptr_timg_t0hi;

    } else {

        // Capturar valor actual del contador
        *ptr_timg_t1update = 1;

        // Leer registros de 32 bits
        low  = *ptr_timg_t1lo;
        high = *ptr_timg_t1hi;
    }

    // Combinar las dos partes del contador
    *value = ((uint64_t)high << 32) | low;

    return ESP_OK;
}


/* ================= CONFIGURACION DE ALARMA ================= */

/** @copydoc timer_set_alarm */
esp_err_t timer_set_alarm(
    timer_num_e_t num,
    uint64_t value)
{
    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Separar valor de 64 bits
    uint32_t low  = (uint32_t)value;
    uint32_t high = (uint32_t)(value >> 32);

    if (num == TIMER_0) {

        // Deshabilitar alarma
        *ptr_timg_t0config &= ~TIMER_ALARM_EN;

        // Configurar valor de alarma
        *ptr_timg_t0alarmlo = low;
        *ptr_timg_t0alarmhi = high;

        // Limpiar evento pendiente
        *ptr_timg_int_clr = TIMER0_INT;

        // Habilitar alarma
        *ptr_timg_t0config |= TIMER_ALARM_EN;

    } else {

        // Deshabilitar alarma
        *ptr_timg_t1config &= ~TIMER_ALARM_EN;

        // Configurar valor de alarma
        *ptr_timg_t1alarmlo = low;
        *ptr_timg_t1alarmhi = high;

        // Limpiar evento pendiente
        *ptr_timg_int_clr = TIMER1_INT;

        // Habilitar alarma
        *ptr_timg_t1config |= TIMER_ALARM_EN;
    }

    return ESP_OK;
}


/* ================= CONFIGURACION DE ALARMA ================= */

/** @copydoc timer_set_alarm */
esp_err_t timer_set_alarm(
    timer_num_e_t num,
    uint64_t value)
{
    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Separar valor de 64 bits
    uint32_t low  = (uint32_t)value;
    uint32_t high = (uint32_t)(value >> 32);

    if (num == TIMER_0) {

        // Deshabilitar alarma
        *ptr_timg_t0config &= ~TIMER_ALARM_EN;

        // Configurar valor de alarma
        *ptr_timg_t0alarmlo = low;
        *ptr_timg_t0alarmhi = high;

        // Limpiar evento pendiente
        *ptr_timg_int_clr = TIMER0_INT;

        // Habilitar alarma
        *ptr_timg_t0config |= TIMER_ALARM_EN;

    } else {

        // Deshabilitar alarma
        *ptr_timg_t1config &= ~TIMER_ALARM_EN;

        // Configurar valor de alarma
        *ptr_timg_t1alarmlo = low;
        *ptr_timg_t1alarmhi = high;

        // Limpiar evento pendiente
        *ptr_timg_int_clr = TIMER1_INT;

        // Habilitar alarma
        *ptr_timg_t1config |= TIMER_ALARM_EN;
    }

    return ESP_OK;
}


/* ================= CONSULTA DE ALARMA ================= */

/** @copydoc timer_alarm_status */
esp_err_t timer_alarm_status(
    timer_num_e_t num,
    bool *state)
{
    const char *tag = "timer_alarm_status";

    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Validar puntero de salida
    if (state == NULL) {
        ESP_LOGE(tag, "Error: Puntero invalido");
        return ESP_ERR_INVALID_ARG;
    }

    // Consultar registro de interrupciones RAW
    if (num == TIMER_0) {

        *state = (*ptr_timg_int_raw & TIMER0_INT) != 0;

    } else {

        *state = (*ptr_timg_int_raw & TIMER1_INT) != 0;
    }

    return ESP_OK;
}


/* ================= LIMPIEZA DE ALARMA ================= */

/** @copydoc timer_clear_alarm */
esp_err_t timer_clear_alarm(timer_num_e_t num)
{
    if (valid_timer(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    if (num == TIMER_0) {

        // Limpiar evento pendiente
        *ptr_timg_int_clr = TIMER0_INT;

        // Rearmar alarma
        *ptr_timg_t0config |= TIMER_ALARM_EN;

    } else {

        // Limpiar evento pendiente
        *ptr_timg_int_clr = TIMER1_INT;

        // Rearmar alarma
        *ptr_timg_t1config |= TIMER_ALARM_EN;
    }

    return ESP_OK;
}