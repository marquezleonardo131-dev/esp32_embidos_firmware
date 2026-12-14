
/**
 * @file gpio_2026.c
 * @brief Implementacion del driver GPIO para ESP32.
 *
 * @details Permite configurar, escribir y leer los
 * pines GPIO mediante el acceso directo a los registros
 * del hardware.
 *
 * @author Alfredo Chacon
 * @author Leonardo Marquez (modificaciones)
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta de desarrollo: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 *
 * @see gpio_2026.h
 * @see gpio_config_2026.h
 */

#include <stddef.h>

#include "esp_err.h"
#include "esp_log.h"

#include "gpio_2026.h"
#include "gpio_config_2026.h"

#include "soc/gpio_reg.h"
#include "soc/gpio_sig_map.h"


/* ================= FUNCIONES PRIVADAS ================= */

/**
 * @defgroup gpio_private Funciones privadas GPIO
 * @brief Funciones auxiliares de uso interno del driver.
 * @{
 */

/**
 * @brief Verifica si el GPIO seleccionado es valido.
 *
 * @param num Numero del GPIO.
 *
 * @retval ESP_OK GPIO valido.
 * @retval ESP_ERR_INVALID_ARG GPIO invalido.
 */
static esp_err_t valid_gpio(uint8_t num)
{
    const char *tag = "valid_gpio";

    if (IS_GPIO(num)) {
        return ESP_OK;
    }

    ESP_LOGE(tag, "Error: GPIO invalido (%u)",
             (unsigned int)num);

    return ESP_ERR_INVALID_ARG;
}

/** @} */

/* ================= CONFIGURACION DE SALIDA ================= */

/** @copydoc gpio_salida */
esp_err_t gpio_salida(uint8_t num)
{
    const char *tag = "gpio_salida";

    // Validar numero de GPIO
    if (valid_gpio(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Verificar capacidad de salida
    if (IS_ONLY_IN(num)) {
        ESP_LOGE(tag, "Error: GPIO de solo entrada");
        return ESP_ERR_INVALID_ARG;
    }

    // Obtener mascara del GPIO
    uint32_t mask = _BIT(GPIO_BIT(num));

    // Deshabilitar salida durante la configuracion
    if (IS_GPIO_BANK1(num)) {
        *ptr_gpio_enable1_w1tc = mask;
    } else {
        *ptr_gpio_enable_w1tc = mask;
    }

    // Seleccionar funcion GPIO
    IOMUX_REG(num) &= ~MCU_SEL_MASK;
    IOMUX_REG(num) |= MCU_SEL;

    // Deshabilitar entrada y resistencias internas
    IOMUX_REG(num) &= ~(FUN_IE | FUN_WPU | FUN_WPD);

    // Seleccionar salida digital mediante matriz GPIO
    volatile uint32_t *out_sel =
        (volatile uint32_t *)
        (GPIO_FUNC0_OUT_SEL_CFG_REG + (4UL * num));

    // Seleccionar señal GPIO y habilitacion por software
    *out_sel = SIG_GPIO_OUT_IDX | (1UL << 10);

    // Deshabilitar modo open-drain
    volatile uint32_t *pin_reg =
        (volatile uint32_t *)
        (GPIO_PIN0_REG + (4UL * num));

    *pin_reg &= ~GPIO_PIN0_PAD_DRIVER;

    // Inicializar salida en nivel bajo y habilitarla
    if (IS_GPIO_BANK1(num)) {

        *ptr_gpio1_w1tc = mask;
        *ptr_gpio_enable1_w1ts = mask;

    } else {

        *ptr_gpio_w1tc = mask;
        *ptr_gpio_enable_w1ts = mask;
    }

    return ESP_OK;
}


/* ================= CONFIGURACION DE ENTRADA ================= */

/** @copydoc gpio_entrada */
esp_err_t gpio_entrada(
    uint8_t num,
    pull_type_e_t pull_type)
{
    const char *tag = "gpio_entrada";

    // Validar numero de GPIO
    if (valid_gpio(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Validar tipo de resistencia
    if (pull_type != NONE_PULL &&
        pull_type != PULLUP &&
        pull_type != PULLDOWN) {

        ESP_LOGE(tag, "Error: Resistencia invalida");

        return ESP_ERR_INVALID_ARG;
    }

    // Verificar disponibilidad de resistencias internas
    if (pull_type != NONE_PULL &&
        !IS_GPIO_PULL(num)) {

        ESP_LOGE(tag, "Error: GPIO sin resistencias internas");

        return ESP_ERR_INVALID_ARG;
    }

    // Obtener mascara del GPIO
    uint32_t mask = _BIT(GPIO_BIT(num));

    // Deshabilitar salida digital
    if (IS_GPIO_BANK1(num)) {
        *ptr_gpio_enable1_w1tc = mask;
    } else {
        *ptr_gpio_enable_w1tc = mask;
    }

    // Seleccionar funcion GPIO
    IOMUX_REG(num) &= ~MCU_SEL_MASK;
    IOMUX_REG(num) |= MCU_SEL;

    // Habilitar entrada digital
    IOMUX_REG(num) |= FUN_IE;

    // Limpiar configuracion de resistencias
    IOMUX_REG(num) &= ~(FUN_WPU | FUN_WPD);

    // Configurar resistencia seleccionada
    switch (pull_type) {

        case NONE_PULL:
            // Sin resistencias internas
            break;

        case PULLUP:
            IOMUX_REG(num) |= FUN_WPU;
            break;

        case PULLDOWN:
            IOMUX_REG(num) |= FUN_WPD;
            break;

        default:
            return ESP_ERR_INVALID_ARG;
    }

    return ESP_OK;
}


/* ================= ESCRITURA DIGITAL ================= */

/** @copydoc gpio_write */
esp_err_t gpio_write(
    uint8_t num,
    bool state)
{
    const char *tag = "gpio_write";

    // Validar numero de GPIO
    if (valid_gpio(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Verificar capacidad de salida
    if (IS_ONLY_IN(num)) {
        ESP_LOGE(tag, "Error: GPIO de solo entrada");
        return ESP_ERR_INVALID_ARG;
    }

    // Obtener mascara del GPIO
    uint32_t mask = _BIT(GPIO_BIT(num));

    // Seleccionar banco de registros
    if (IS_GPIO_BANK1(num)) {

        if (state) {
            *ptr_gpio1_w1ts = mask;
        } else {
            *ptr_gpio1_w1tc = mask;
        }

    } else {

        if (state) {
            *ptr_gpio_w1ts = mask;
        } else {
            *ptr_gpio_w1tc = mask;
        }
    }

    return ESP_OK;
}


/* ================= LECTURA DIGITAL ================= */

/** @copydoc gpio_read */
esp_err_t gpio_read(
    uint8_t num,
    bool *state)
{
    const char *tag = "gpio_read";

    // Validar numero de GPIO
    if (valid_gpio(num) != ESP_OK) {
        return ESP_ERR_INVALID_ARG;
    }

    // Validar puntero de salida
    if (state == NULL) {
        ESP_LOGE(tag, "Error: Puntero invalido");
        return ESP_ERR_INVALID_ARG;
    }

    // Obtener mascara del GPIO
    uint32_t mask = _BIT(GPIO_BIT(num));

    // Leer registro del banco correspondiente
    if (IS_GPIO_BANK1(num)) {

        *state = (*ptr_gpio_in1 & mask) != 0;

    } else {

        *state = (*ptr_gpio_in & mask) != 0;
    }

    return ESP_OK;
}

