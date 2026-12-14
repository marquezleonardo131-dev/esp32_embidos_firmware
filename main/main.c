/**
 * @file main.c
 * @brief Aplicacion de prueba conjunta GPIO y Timer.
 *
 * @details Verifica el funcionamiento de los drivers,
 *          HAL y BSP mediante botones, LEDs y alarmas
 *          periodicas del temporizador.
 *
 * @version 1.0
 *
 * @note Procesador: ESP32.
 * @note Tarjeta: PANTHER48.
 * @note Entorno: ESP-IDF v5.3.1.
 */

#include <stdio.h>
#include <stdbool.h>
#include <inttypes.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "bsp.h"
#include "bsp_timer.h"

/**
 * @brief Punto de entrada de la aplicacion.
 */
void app_main(void)
{
    printf("\n====================================\n");
    printf(" PRUEBA DE FIRMWARE GPIO Y TIMER\n");
    printf(" Tarjeta PANTHER48\n");
    printf("====================================\n");

    /* Inicializacion GPIO */

    ESP_ERROR_CHECK(bsp_gpio_board());

    ESP_ERROR_CHECK(bsp_gpio_salida(LED4));

    ESP_ERROR_CHECK(bsp_gpio_write(LED4, false));

    printf("BSP GPIO inicializado\n");

    /* Inicializacion Timer */

    ESP_ERROR_CHECK(bsp_timer_board());

    printf("BSP Timer inicializado\n");

    bool estado_led = false;
    bool alarma = false;

    uint32_t eventos = 0;
    uint64_t contador = 0;

    ESP_ERROR_CHECK(
        bsp_timer_start(BSP_TIMER_APP)
    );

    printf("Timer iniciado\n");
    printf("Sistema listo\n\n");

    while (true) {

        /* Boton izquierdo */

        if (bsp_boton_pressed(&boton_izquierdo)) {

            ESP_ERROR_CHECK(
                bsp_led_write(&led_indicador, true)
            );

            printf("GPIO: LED indicador encendido\n");
        }

        /* Boton derecho */

        if (bsp_boton_pressed(&boton_derecho)) {

            ESP_ERROR_CHECK(
                bsp_led_write(&led_indicador, false)
            );

            printf("GPIO: LED indicador apagado\n");
        }

        /* Consulta de alarma del Timer */

        ESP_ERROR_CHECK(
            bsp_timer_alarm_status(
                BSP_TIMER_APP,
                &alarma
            )
        );

        if (alarma) {

            ESP_ERROR_CHECK(
                bsp_timer_read(
                    BSP_TIMER_APP,
                    &contador
                )
            );

            ESP_ERROR_CHECK(
                bsp_timer_clear_alarm(BSP_TIMER_APP)
            );

            estado_led = !estado_led;

            ESP_ERROR_CHECK(
                bsp_gpio_write(LED4, estado_led)
            );

            eventos++;

            printf(
                "TIMER | Evento: %" PRIu32
                " | Contador: %" PRIu64
                " ticks | LED4: %s\n",
                eventos,
                contador,
                estado_led ? "ON" : "OFF"
            );
        }

        /* Cede tiempo de CPU entre consultas */

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}