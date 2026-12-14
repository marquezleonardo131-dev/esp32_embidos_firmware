
/**
 * @file main.c
 * @brief Aplicacion de prueba del firmware ESP32.
 * @details Comprueba el funcionamiento de las capas
 *          BSP, HAL y driver GPIO mediante LED y botones.
 * @version 1.0
 * @date 2026
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "bsp.h"

/**
 * @brief Funcion principal de la aplicacion.
 */
void app_main(void)
{
    printf("Inicio del firmware ESP32\n");
    printf("Inicializando tarjeta PANTHER48\n");

    ESP_ERROR_CHECK(bsp_gpio_board());

    // Configuracion del segundo LED indicador.
    ESP_ERROR_CHECK(bsp_gpio_salida(LED4));
    ESP_ERROR_CHECK(bsp_gpio_write(LED4, false));

    printf("BSP inicializado correctamente\n");
    printf("HAL GPIO disponible\n");
    printf("Sistema listo\n");

    while (true) {

        // Boton izquierdo: encender LED.
        if (bsp_boton_pressed(&boton_izquierdo)) {

            ESP_ERROR_CHECK(
                bsp_led_write(&led_indicador, true)
            );

            ESP_ERROR_CHECK(
                bsp_gpio_write(LED4, true)
            );

            printf("LED encendidos\n");
        }

        // Boton derecho: apagar LED.
        if (bsp_boton_pressed(&boton_derecho)) {

            ESP_ERROR_CHECK(
                bsp_led_write(&led_indicador, false)
            );

            ESP_ERROR_CHECK(
                bsp_gpio_write(LED4, false)
            );

            printf("LED apagados\n");
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
