/**
 * @file main.c
 * @brief Laboratorio 1 - Version 2 mediante BSP y HAL.
 *
 * @details Implementa una maquina de estados para controlar
 *          dos botones, un LED indicador y un LED RGB.
 *
 *          El acceso al hardware se realiza mediante BSP,
 *          HAL y los drivers GPIO y Timer.
 *
 * @version 2.0
 * @date 2026
 *
 * @note Tarjeta: PANTHER48.
 * @note Procesador: ESP32.
 * @note Entorno: ESP-IDF v5.3.1.
 */

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "bsp.h"
#include "bsp_timer.h"

/************************************************************
                       DEFINICIONES
 ************************************************************/

#define TIEMPO_ESPERA       pdMS_TO_TICKS(3000)
#define TIEMPO_ANTIRREBOTE  pdMS_TO_TICKS(30)
#define TIEMPO_CONSULTA     pdMS_TO_TICKS(10)

#define DOS_SEGUNDOS        2000000ULL
#define MEDIO_SEGUNDO       500000ULL

/************************************************************
                      ENUMERACIONES
 ************************************************************/

/**
 * @brief Estados de funcionamiento del sistema.
 */
typedef enum {

    BIENVENIDA,
    STANDBY,
    RUNNING

} estado_sistema_t;

/**
 * @brief Identificacion de los botones.
 */
typedef enum {

    BOTON_1,
    BOTON_2

} boton_id_t;

/************************************************************
                        ESTRUCTURAS
 ************************************************************/

/**
 * @brief Variables para detectar pulsaciones cortas y largas.
 */
typedef struct {

    bool lectura_anterior;
    bool estado_estable;
    bool pulsacion_larga;

    TickType_t tiempo_cambio;
    TickType_t tiempo_inicio;

} boton_control_t;

/************************************************************
                         VARIABLES
 ************************************************************/

static estado_sistema_t estado_del_sistema = BIENVENIDA;

static bsp_rgb_color_t color_actual = RGB_APAGADO;

static uint8_t boton_1_cuenta = 0;
static uint8_t boton_2_cuenta = 0;

static bool estado_led = false;

static boton_control_t control_botones[2] = {0};

/************************************************************
                         PROTOTIPOS
 ************************************************************/

static void bienvenida(void);

static void process(void);

static void cambiar_estado(estado_sistema_t estado);

static void configurar_periodo_led(uint64_t periodo);

static void actualizar_led_indicador(void);

static void todas_las_variables_a_reiniciadas(void);

static void estado_del_sistema_total(void);

static void led_rgb_color(bsp_rgb_color_t color);

static void funcion_auxiliar_3seg(void);

static void standby(boton_id_t boton);

static void running(boton_id_t boton);

static void procesar_boton(
    boton_id_t id,
    bsp_gpio_config_e_t *boton
);

/************************************************************
                       FUNCION PRINCIPAL
 ************************************************************/

/**
 * @brief Inicializa los recursos y ejecuta la aplicacion.
 */
void app_main(void)
{
    ESP_ERROR_CHECK(bsp_gpio_board());

    ESP_ERROR_CHECK(bsp_timer_board());

    cambiar_estado(BIENVENIDA);

    process();
}

/************************************************************
                         BIENVENIDA
 ************************************************************/

/**
 * @brief Imprime las instrucciones del sistema.
 */
static void bienvenida(void)
{
    printf("\n");
    printf("========================================\n");
    printf("        SISTEMA EMBEBIDO ESP32\n");
    printf("========================================\n");
    printf(" Laboratorio 1 - Version 2\n");
    printf(" Tarjeta PANTHER48\n");
    printf(" Arquitectura Driver - HAL - BSP\n");
    printf("----------------------------------------\n");
    printf(" INSTRUCCIONES DE USO\n");
    printf("----------------------------------------\n");
    printf(" 1. Mantenga un boton durante 3 segundos\n");
    printf("    para entrar a STANDBY.\n");
    printf("\n");
    printf(" 2. Presione cualquier boton para RUNNING.\n");
    printf("\n");
    printf(" 3. BOTON 1:\n");
    printf("    Segunda pulsacion: CIAN.\n");
    printf("\n");
    printf(" 4. BOTON 2:\n");
    printf("    Primera pulsacion: AMARILLO.\n");
    printf("    Segunda pulsacion: MAGENTA.\n");
    printf("\n");
    printf(" 5. Tercera pulsacion del mismo boton:\n");
    printf("    Regresar a STANDBY.\n");
    printf("\n");
    printf(" 6. Mantenga un boton durante 3 segundos\n");
    printf("    para regresar a BIENVENIDA.\n");
    printf("========================================\n");
}

/************************************************************
                   CONFIGURACION DEL TIMER
 ************************************************************/

/**
 * @brief Configura el periodo completo del LED indicador.
 *
 * @param periodo Periodo de encendido y apagado en ticks.
 */
static void configurar_periodo_led(uint64_t periodo)
{
    ESP_ERROR_CHECK(
        bsp_timer_stop(BSP_TIMER_APP)
    );

    ESP_ERROR_CHECK(
        bsp_timer_reset(BSP_TIMER_APP)
    );

    ESP_ERROR_CHECK(
        bsp_timer_clear_alarm(BSP_TIMER_APP)
    );

    ESP_ERROR_CHECK(
        bsp_timer_set_alarm(
            BSP_TIMER_APP,
            periodo / 2
        )
    );

    estado_led = false;

    ESP_ERROR_CHECK(
        bsp_led_write(&led_indicador, false)
    );

    ESP_ERROR_CHECK(
        bsp_timer_start(BSP_TIMER_APP)
    );
}

/************************************************************
                    CONTROL LED INDICADOR
 ************************************************************/

/**
 * @brief Alterna el LED cuando existe una alarma pendiente.
 */
static void actualizar_led_indicador(void)
{
    if (estado_del_sistema == BIENVENIDA) {

        return;
    }

    bool alarma = false;

    ESP_ERROR_CHECK(
        bsp_timer_alarm_status(
            BSP_TIMER_APP,
            &alarma
        )
    );

    if (alarma) {

        ESP_ERROR_CHECK(
            bsp_timer_clear_alarm(BSP_TIMER_APP)
        );

        estado_led = !estado_led;

        ESP_ERROR_CHECK(
            bsp_led_write(
                &led_indicador,
                estado_led
            )
        );
    }
}

/************************************************************
                      CAMBIO DE ESTADO
 ************************************************************/

/**
 * @brief Ejecuta las acciones de entrada de cada estado.
 *
 * @param estado Nuevo estado del sistema.
 */
static void cambiar_estado(estado_sistema_t estado)
{
    estado_del_sistema = estado;

    switch (estado) {

        case BIENVENIDA:

            ESP_ERROR_CHECK(
                bsp_timer_stop(BSP_TIMER_APP)
            );

            estado_led = false;

            ESP_ERROR_CHECK(
                bsp_led_write(
                    &led_indicador,
                    false
                )
            );

            todas_las_variables_a_reiniciadas();

            bienvenida();

            break;

        case STANDBY:

            todas_las_variables_a_reiniciadas();

            configurar_periodo_led(DOS_SEGUNDOS);

            printf("\nEstado: STANDBY\n");

            break;

        case RUNNING:

            configurar_periodo_led(MEDIO_SEGUNDO);

            printf("\nEstado: RUNNING\n");

            break;
    }

    estado_del_sistema_total();
}

/************************************************************
                    PULSACION PROLONGADA
 ************************************************************/

/**
 * @brief Cambia el estado despues de una pulsacion de 3 s.
 */
static void funcion_auxiliar_3seg(void)
{
    if (estado_del_sistema == BIENVENIDA) {

        cambiar_estado(STANDBY);

    } else {

        cambiar_estado(BIENVENIDA);
    }
}

/************************************************************
                          STANDBY
 ************************************************************/

/**
 * @brief Inicia RUNNING mediante una pulsacion corta.
 *
 * @param boton Boton que genero el evento.
 */
static void standby(boton_id_t boton)
{
    cambiar_estado(RUNNING);

    running(boton);
}

/************************************************************
                          RUNNING
 ************************************************************/

/**
 * @brief Procesa los contadores y colores del sistema.
 *
 * @param boton Boton que genero el evento.
 */
static void running(boton_id_t boton)
{
    if (boton == BOTON_1) {

        boton_1_cuenta++;

        switch (boton_1_cuenta) {

            case 1:

                led_rgb_color(color_actual);

                break;

            case 2:

                led_rgb_color(RGB_CIAN);

                break;

            default:

                printf("Reiniciando cuentas\n");

                cambiar_estado(STANDBY);

                return;
        }

    } else if (boton == BOTON_2) {

        boton_2_cuenta++;

        switch (boton_2_cuenta) {

            case 1:

                led_rgb_color(RGB_AMARILLO);

                break;

            case 2:

                led_rgb_color(RGB_MAGENTA);

                break;

            default:

                printf("Reiniciando cuentas\n");

                cambiar_estado(STANDBY);

                return;
        }
    }

    estado_del_sistema_total();
}

/************************************************************
                       CONTROL DEL RGB
 ************************************************************/

/**
 * @brief Selecciona un color utilizando el BSP GPIO.
 *
 * @param color Color solicitado.
 */
static void led_rgb_color(bsp_rgb_color_t color)
{
    ESP_ERROR_CHECK(
        bsp_rgb_write(color)
    );

    color_actual = color;
}

/************************************************************
                    REINICIO DE VARIABLES
 ************************************************************/

/**
 * @brief Reinicia los contadores y apaga el LED RGB.
 */
static void todas_las_variables_a_reiniciadas(void)
{
    boton_1_cuenta = 0;

    boton_2_cuenta = 0;

    led_rgb_color(RGB_APAGADO);
}

/************************************************************
                     ESTADO DEL SISTEMA
 ************************************************************/

/**
 * @brief Imprime el estado, los contadores y el color.
 */
static void estado_del_sistema_total(void)
{
    static const char *const estados[] = {

        "BIENVENIDA",
        "STANDBY",
        "RUNNING"
    };

    static const char *const colores[] = {

        "APAGADO",
        "ROJO",
        "VERDE",
        "AZUL",
        "CIAN",
        "MAGENTA",
        "AMARILLO",
        "BLANCO"
    };

    printf("\n----------------------------------------\n");

    printf(
        "Estado: %s\n",
        estados[estado_del_sistema]
    );

    printf(
        "Boton 1: %u\n",
        (unsigned int)boton_1_cuenta
    );

    printf(
        "Boton 2: %u\n",
        (unsigned int)boton_2_cuenta
    );

    printf(
        "Color RGB: %s\n",
        colores[color_actual]
    );

    printf("----------------------------------------\n");
}

/************************************************************
                     PROCESAR BOTONES
 ************************************************************/

/**
 * @brief Detecta pulsaciones cortas y largas con antirrebote.
 *
 * @param id Identificador del boton.
 * @param boton Dispositivo GPIO definido por el BSP.
 */
static void procesar_boton(
    boton_id_t id,
    bsp_gpio_config_e_t *boton
) {
    boton_control_t *control = &control_botones[id];

    TickType_t ahora = xTaskGetTickCount();

    bool lectura = bsp_boton_read(boton);

    /* Detectar cambios en la lectura fisica. */

    if (lectura != control->lectura_anterior) {

        control->lectura_anterior = lectura;

        control->tiempo_cambio = ahora;
    }

    /* Validar el cambio despues del antirrebote. */

    if ((lectura != control->estado_estable) &&
        ((TickType_t)(ahora - control->tiempo_cambio)
            >= TIEMPO_ANTIRREBOTE)) {

        control->estado_estable = lectura;

        if (lectura) {

            control->tiempo_inicio = ahora;

            control->pulsacion_larga = false;

        } else {

            /* Pulsacion corta al soltar el boton. */

            if (!control->pulsacion_larga) {

                switch (estado_del_sistema) {

                    case BIENVENIDA:

                        break;

                    case STANDBY:

                        standby(id);

                        break;

                    case RUNNING:

                        running(id);

                        break;
                }
            }
        }
    }

    /* Detectar una pulsacion prolongada. */

    if (control->estado_estable &&
        lectura &&
        !control->pulsacion_larga &&
        ((TickType_t)(ahora - control->tiempo_inicio)
            >= TIEMPO_ESPERA)) {

        control->pulsacion_larga = true;

        funcion_auxiliar_3seg();
    }
}

/************************************************************
                       CICLO PRINCIPAL
 ************************************************************/

/**
 * @brief Ejecuta continuamente la aplicacion.
 */
static void process(void)
{
    while (true) {

        procesar_boton(
            BOTON_1,
            &boton_izquierdo
        );

        procesar_boton(
            BOTON_2,
            &boton_derecho
        );

        actualizar_led_indicador();

        vTaskDelay(
            TIEMPO_CONSULTA > 0 ? TIEMPO_CONSULTA : 1
        );
    }
}