/**
 * @file timer_config_2026.h
 * @brief Definicion de registros y macros del Timer del ESP32.
 *
 * @details Contiene las direcciones de memoria, punteros a registros,
 * mascaras de bits, constantes y macros de validacion necesarias
 * para controlar los temporizadores T0 y T1 del grupo 0.
 *
 * @author Leonardo Marquez
 * @date 23 de noviembre de 2026
 *
 * @note Procesador: ESP32.
 * @note Tarjeta de desarrollo: PANTHER48.
 * @note Entorno de desarrollo: ESP-IDF v5.3.1.
 *
 * @see timer_2026.h
 * @see timer_2026.c
 */

#ifndef TIMER_CONFIG_2026_H
#define TIMER_CONFIG_2026_H

#include <stdint.h>

/* ================= REGISTROS TIMER 0 ================= */

/**
 * @defgroup timer0_registers Registros del Timer 0
 * @brief Registros de hardware del temporizador 0 del grupo 0.
 *
 * @details Cada puntero es constante y apunta a un registro
 * volatile, permitiendo el acceso directo al hardware.
 *
 * @{
 */

static volatile uint32_t * const ptr_timg_t0config  = (uint32_t *)0x3FF5F000UL; /**< Registro de configuracion. */
static volatile uint32_t * const ptr_timg_t0lo      = (uint32_t *)0x3FF5F004UL; /**< Parte baja del contador. */
static volatile uint32_t * const ptr_timg_t0hi      = (uint32_t *)0x3FF5F008UL; /**< Parte alta del contador. */
static volatile uint32_t * const ptr_timg_t0update  = (uint32_t *)0x3FF5F00CUL; /**< Actualizacion del valor de lectura. */
static volatile uint32_t * const ptr_timg_t0alarmlo = (uint32_t *)0x3FF5F010UL; /**< Parte baja de la alarma. */
static volatile uint32_t * const ptr_timg_t0alarmhi = (uint32_t *)0x3FF5F014UL; /**< Parte alta de la alarma. */
static volatile uint32_t * const ptr_timg_t0loadlo  = (uint32_t *)0x3FF5F018UL; /**< Parte baja del valor de recarga. */
static volatile uint32_t * const ptr_timg_t0loadhi  = (uint32_t *)0x3FF5F01CUL; /**< Parte alta del valor de recarga. */
static volatile uint32_t * const ptr_timg_t0load    = (uint32_t *)0x3FF5F020UL; /**< Aplica el valor de recarga al contador. */

/** @} */


/* ================= REGISTROS TIMER 1 ================= */

/**
 * @defgroup timer1_registers Registros del Timer 1
 * @brief Registros de hardware del temporizador 1 del grupo 0.
 *
 * @details Permiten configurar, controlar y consultar
 * el segundo temporizador del grupo 0 del ESP32.
 *
 * @{
 */

static volatile uint32_t * const ptr_timg_t1config  = (uint32_t *)0x3FF5F024UL; /**< Registro de configuracion. */
static volatile uint32_t * const ptr_timg_t1lo      = (uint32_t *)0x3FF5F028UL; /**< Parte baja del contador. */
static volatile uint32_t * const ptr_timg_t1hi      = (uint32_t *)0x3FF5F02CUL; /**< Parte alta del contador. */
static volatile uint32_t * const ptr_timg_t1update  = (uint32_t *)0x3FF5F030UL; /**< Actualizacion del valor de lectura. */
static volatile uint32_t * const ptr_timg_t1alarmlo = (uint32_t *)0x3FF5F034UL; /**< Parte baja de la alarma. */
static volatile uint32_t * const ptr_timg_t1alarmhi = (uint32_t *)0x3FF5F038UL; /**< Parte alta de la alarma. */
static volatile uint32_t * const ptr_timg_t1loadlo  = (uint32_t *)0x3FF5F03CUL; /**< Parte baja del valor de recarga. */
static volatile uint32_t * const ptr_timg_t1loadhi  = (uint32_t *)0x3FF5F040UL; /**< Parte alta del valor de recarga. */
static volatile uint32_t * const ptr_timg_t1load    = (uint32_t *)0x3FF5F044UL; /**< Aplica el valor de recarga al contador. */

/** @} */


/* ================= REGISTROS DE INTERRUPCION ================= */

/**
 * @defgroup timer_interrupt_registers Registros de interrupcion
 * @brief Registros de interrupcion compartidos por el grupo 0.
 *
 * @details Permiten habilitar, consultar y limpiar los eventos
 * de interrupcion generados por los temporizadores.
 *
 * @{
 */

static volatile uint32_t * const ptr_timg_int_ena = (uint32_t *)0x3FF5F098UL; /**< Habilitacion de interrupciones. */
static volatile uint32_t * const ptr_timg_int_raw = (uint32_t *)0x3FF5F09CUL; /**< Estado de interrupciones sin enmascarar. */
static volatile uint32_t * const ptr_timg_int_st  = (uint32_t *)0x3FF5F0A0UL; /**< Estado de interrupciones enmascaradas. */
static volatile uint32_t * const ptr_timg_int_clr = (uint32_t *)0x3FF5F0A4UL; /**< Limpieza de interrupciones pendientes. */

/** @} */


/* ================= MACROS DE REGISTROS ================= */

/**
 * @defgroup timer_config_masks Mascaras de configuracion
 * @brief Mascaras de bits del registro CONFIG del Timer.
 *
 * @details Permiten modificar campos especificos del registro
 * de configuracion mediante operaciones bit a bit.
 *
 * @{
 */

#define TIMER_EN             (1UL << 31) /**< Bit 31: habilita el contador. */
#define TIMER_INCREASE       (1UL << 30) /**< Bit 30: selecciona conteo ascendente. */
#define TIMER_AUTORELOAD     (1UL << 29) /**< Bit 29: habilita recarga automatica. */

#define TIMER_DIVIDER_SHIFT  13U             /**< Posicion inicial del divisor. */
#define TIMER_DIVIDER_MASK   (0xFFFFUL << 13) /**< Bits 28-13: mascara del divisor. */

#define TIMER_EDGE_INT_EN    (1UL << 12) /**< Bit 12: interrupcion por flanco. */
#define TIMER_LEVEL_INT_EN   (1UL << 11) /**< Bit 11: interrupcion por nivel. */
#define TIMER_ALARM_EN       (1UL << 10) /**< Bit 10: habilita la alarma. */

/** @} */


/* ================= MACROS DE INTERRUPCION ================= */

/**
 * @defgroup timer_interrupt_masks Mascaras de interrupcion
 * @brief Mascaras para identificar las interrupciones de T0 y T1.
 *
 * @{
 */

#define TIMER0_INT   (1UL << 0) /**< Bit 0: interrupcion del Timer 0. */
#define TIMER1_INT   (1UL << 1) /**< Bit 1: interrupcion del Timer 1. */

/** @} */


/* ================= CONSTANTES ================= */

/**
 * @defgroup timer_constants Constantes del Timer
 * @brief Parametros de frecuencia y limites del temporizador.
 *
 * @{
 */

/**
 * @brief Frecuencia nominal del reloj APB.
 *
 * @details Frecuencia de referencia utilizada para calcular
 * la frecuencia de operacion del contador.
 *
 * @note Valor expresado en Hz (80 MHz).
 * @warning La frecuencia real puede depender de la
 * configuracion del reloj del sistema.
 */
#define TIMER_APB_CLK_HZ     80000000UL

/**
 * @brief Valor minimo permitido del divisor de frecuencia.
 *
 * @details Limite inferior establecido para la configuracion
 * del prescaler en este driver.
 */
#define TIMER_MIN_DIVIDER    2U

/**
 * @brief Valor maximo permitido del divisor de frecuencia.
 *
 * @details Permite obtener la menor frecuencia de conteo
 * dentro del rango admitido por el divisor.
 *
 * @note El divisor 65536 se representa mediante el valor 0
 * en el campo DIVIDER del registro CONFIG.
 */
#define TIMER_MAX_DIVIDER    65536UL

/** @} */


/* ================= MACROS DE VALIDACION ================= */

/**
 * @defgroup timer_validation Macros de validacion
 * @brief Verificacion de parametros del temporizador.
 *
 * @{
 */

/**
 * @brief Verifica si el temporizador seleccionado es valido.
 *
 * @param NUM Numero del temporizador.
 *
 * @retval 1 El temporizador corresponde a T0 o T1.
 * @retval 0 El temporizador no es valido.
 */
#define IS_TIMER(NUM)       (((NUM) == 0) || ((NUM) == 1))

/**
 * @brief Verifica si el divisor de frecuencia es valido.
 *
 * @param DIV Valor del divisor de frecuencia.
 *
 * @retval 1 El divisor se encuentra dentro del rango permitido.
 * @retval 0 El divisor se encuentra fuera del rango permitido.
 *
 * @see TIMER_MIN_DIVIDER
 * @see TIMER_MAX_DIVIDER
 */
#define IS_DIVIDER(DIV)     (((DIV) >= TIMER_MIN_DIVIDER) && \
                             ((DIV) <= TIMER_MAX_DIVIDER))

/** @} */

#endif
