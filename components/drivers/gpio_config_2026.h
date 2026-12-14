
/**
 * @file gpio_config_2026.h
 * @brief Definicion de registros y macros del GPIO del ESP32.
 *
 * @details Contiene las direcciones de memoria, punteros a
 * registros, tabla IO_MUX, mascaras de bits y macros de
 * validacion necesarias para controlar los pines GPIO.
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
 * @see gpio_2026.c
 */

/**************************************************************************
 * * Copyright (C) 2026 by Alfredo Chacon - TecNM /IT Chihuahua
 *
 * Se permite la redistribucion, modificacion o uso de este software en 
 * formato fuente o binario siempre que los archivos mantengan estos derechos de autor.
 * Los usuarios pueden modificar esto y usarlo para aprender sobre el campo de software embebido.
 * Alfredo Chacon y el TecNM /IT Chihuahua no son responsables del mal uso de este material.
 *************************************************************************************************/

#ifndef GPIO_CONFIG_2026_H
#define GPIO_CONFIG_2026_H

#include <stdint.h>
#include <stddef.h>

// REGISTROS


/* ================= REGISTROS GPIO BANCO 0 ================= */

/**
 * @defgroup gpio_bank0_registers Registros GPIO banco 0
 * @brief Registros correspondientes a los GPIO del 0 al 31.
 *
 * @details Cada puntero es constante y apunta a un registro
 * volatile para permitir el acceso directo al hardware.
 *
 * @{
 */

static volatile uint32_t * const ptr_gpio_out         = (uint32_t *)0x3FF44004UL; /**< Estado de salida. */
static volatile uint32_t * const ptr_gpio_w1ts        = (uint32_t *)0x3FF44008UL; /**< Establece salida en nivel alto. */
static volatile uint32_t * const ptr_gpio_w1tc        = (uint32_t *)0x3FF4400CUL; /**< Establece salida en nivel bajo. */
static volatile uint32_t * const ptr_gpio_enable_w1ts = (uint32_t *)0x3FF44024UL; /**< Habilita la salida. */
static volatile uint32_t * const ptr_gpio_enable_w1tc = (uint32_t *)0x3FF44028UL; /**< Deshabilita la salida. */
static volatile uint32_t * const ptr_gpio_in          = (uint32_t *)0x3FF4403CUL; /**< Estado logico de entrada. */

/** @} */


/* ================= REGISTROS GPIO BANCO 1 ================= */

/**
 * @defgroup gpio_bank1_registers Registros GPIO banco 1
 * @brief Registros correspondientes a los GPIO del 32 al 39.
 *
 * @details Los bits 0 al 7 representan los GPIO 32 al 39.
 *
 * @note Los GPIO 34 al 39 solamente funcionan como entradas.
 *
 * @{
 */

static volatile uint32_t * const ptr_gpio_out1         = (uint32_t *)0x3FF44010UL; /**< Estado de salida. */
static volatile uint32_t * const ptr_gpio1_w1ts         = (uint32_t *)0x3FF44014UL; /**< Establece salida en nivel alto. */
static volatile uint32_t * const ptr_gpio1_w1tc         = (uint32_t *)0x3FF44018UL; /**< Establece salida en nivel bajo. */
static volatile uint32_t * const ptr_gpio_enable1_w1ts = (uint32_t *)0x3FF44030UL; /**< Habilita la salida. */
static volatile uint32_t * const ptr_gpio_enable1_w1tc = (uint32_t *)0x3FF44034UL; /**< Deshabilita la salida. */
static volatile uint32_t * const ptr_gpio_in1          = (uint32_t *)0x3FF44040UL; /**< Estado logico de entrada. */

/** @} */



/* ================= TABLA IO_MUX ================= */

/**
 * @defgroup gpio_iomux Registros IO_MUX
 * @brief Registros de multiplexacion de los pines GPIO.
 *
 * @{
 */

/**
 * @brief Tabla de punteros a los registros IO_MUX.
 *
 * @details Cada posicion contiene la direccion del registro
 * IO_MUX correspondiente al numero de GPIO.
 *
 * Los registros permiten configurar la funcion del pin,
 * habilitar la entrada y seleccionar resistencias internas.
 *
 * @note Los GPIO inexistentes contienen un puntero NULL.
 * @warning Validar el numero de GPIO antes de acceder
 * a la tabla.
 */

static volatile uint32_t * const p_iomux[40] =
{
    [0]  = (volatile uint32_t *)0x3FF49044UL,
    [1]  = (volatile uint32_t *)0x3FF49088UL,
    [2]  = (volatile uint32_t *)0x3FF49040UL,
    [3]  = (volatile uint32_t *)0x3FF49084UL,
    [4]  = (volatile uint32_t *)0x3FF49048UL,
    [5]  = (volatile uint32_t *)0x3FF4906CUL,
    [6]  = (volatile uint32_t *)0x3FF49060UL,
    [7]  = (volatile uint32_t *)0x3FF49064UL,
    [8]  = (volatile uint32_t *)0x3FF49068UL,
    [9]  = (volatile uint32_t *)0x3FF49054UL,
    [10] = (volatile uint32_t *)0x3FF49058UL,
    [11] = (volatile uint32_t *)0x3FF4905CUL,
    [12] = (volatile uint32_t *)0x3FF49034UL,
    [13] = (volatile uint32_t *)0x3FF49038UL,
    [14] = (volatile uint32_t *)0x3FF49030UL,
    [15] = (volatile uint32_t *)0x3FF4903CUL,
    [16] = (volatile uint32_t *)0x3FF4904CUL,
    [17] = (volatile uint32_t *)0x3FF49050UL,
    [18] = (volatile uint32_t *)0x3FF49070UL,
    [19] = (volatile uint32_t *)0x3FF49074UL,

    [21] = (volatile uint32_t *)0x3FF4907CUL,
    [22] = (volatile uint32_t *)0x3FF49080UL,
    [23] = (volatile uint32_t *)0x3FF4908CUL,

    [25] = (volatile uint32_t *)0x3FF49024UL,
    [26] = (volatile uint32_t *)0x3FF49028UL,
    [27] = (volatile uint32_t *)0x3FF4902CUL,

    [32] = (volatile uint32_t *)0x3FF4901CUL,
    [33] = (volatile uint32_t *)0x3FF49020UL,
    [34] = (volatile uint32_t *)0x3FF49014UL,
    [35] = (volatile uint32_t *)0x3FF49018UL,
    [36] = (volatile uint32_t *)0x3FF49004UL,
    [37] = (volatile uint32_t *)0x3FF49008UL,
    [38] = (volatile uint32_t *)0x3FF4900CUL,
    [39] = (volatile uint32_t *)0x3FF49010UL
};
/** @} */


/* ================= MACROS IO_MUX ================= */

/**
 * @defgroup gpio_iomux_masks Mascaras IO_MUX
 * @brief Mascaras para configurar las funciones de los GPIO.
 *
 * @{
 */

/**
 * @brief Accede al registro IO_MUX del GPIO seleccionado.
 *
 * @param NUM Numero del GPIO.
 * @warning Validar el GPIO antes de utilizar esta macro.
 */
#define IOMUX_REG(NUM)      (*p_iomux[(NUM)])

#define FUN_WPD             (1UL << 7)  /**< Habilita resistencia pull-down. */
#define FUN_WPU             (1UL << 8)  /**< Habilita resistencia pull-up. */
#define FUN_IE              (1UL << 9)  /**< Habilita la entrada del pin. */

#define MCU_SEL_SHIFT       12U          /**< Posicion del campo de funcion. */
#define MCU_SEL_MASK        (7UL << 12) /**< Mascara del campo MCU_SEL. */
#define MCU_SEL             (2UL << 12) /**< Seleccion de funcion GPIO. */

/** @} */


/* ================= MACROS DE OPERACIONES ================= */

/**
 * @defgroup gpio_bit_operations Operaciones de bits
 * @brief Macros auxiliares para manipular registros GPIO.
 *
 * @{
 */

/**
 * @brief Genera una mascara de un solo bit.
 *
 * @param X Posicion del bit (0 a 31).
 */
#define _BIT(X)             (1UL << (X))

/**
 * @brief Obtiene la posicion del GPIO dentro de su banco.
 *
 * @param NUM Numero del GPIO.
 */
#define GPIO_BIT(NUM)       ((NUM) & 0x1FU)

/**
 * @brief Determina si el GPIO pertenece al segundo banco.
 *
 * @param NUM Numero del GPIO previamente validado.
 */
#define IS_GPIO_BANK1(NUM)  ((NUM) >= 32U)

/** @} */


/* ================= MACROS DE VALIDACION ================= */

/**
 * @defgroup gpio_validation Macros de validacion GPIO
 * @brief Validacion de pines y capacidades del GPIO.
 *
 * @{
 */

/**
 * @brief Verifica si un valor pertenece a un rango.
 *
 * @param VAL Valor a verificar.
 * @param MIN Limite inferior.
 * @param MAX Limite superior.
 *
 * @return Verdadero si el valor pertenece al rango.
 */
#define IS_IN_RANGE(VAL, MIN, MAX) \
    (((MIN) <= (VAL)) && ((VAL) <= (MAX)))

/**
 * @brief Verifica si el GPIO existe en el ESP32.
 *
 * @param NUM Numero del GPIO.
 *
 * @return Verdadero si el GPIO es valido.
 *
 * @warning No garantiza que el pin este disponible
 * en la tarjeta de desarrollo.
 */
#define IS_GPIO(NUM) \
    (IS_IN_RANGE((NUM), 0, 19)  || \
     IS_IN_RANGE((NUM), 21, 23) || \
     IS_IN_RANGE((NUM), 25, 27) || \
     IS_IN_RANGE((NUM), 32, 39))

/**
 * @brief Verifica si el GPIO es exclusivamente de entrada.
 *
 * @param NUM Numero del GPIO.
 *
 * @return Verdadero para los GPIO 34 al 39.
 */
#define IS_ONLY_IN(NUM) \
    (IS_IN_RANGE((NUM), 34, 39))

/**
 * @brief Verifica si el GPIO puede funcionar como salida.
 *
 * @param NUM Numero del GPIO.
 *
 * @return Verdadero si admite configuracion de salida.
 */
#define IS_GPIO_OUT(NUM) \
    (IS_GPIO(NUM) && !IS_ONLY_IN(NUM))

/**
 * @brief Verifica si el GPIO admite resistencias internas.
 *
 * @param NUM Numero del GPIO.
 *
 * @return Verdadero si admite pull-up y pull-down.
 */
#define IS_GPIO_PULL(NUM) \
    (IS_GPIO(NUM) && !IS_ONLY_IN(NUM))

/** @} */

#endif
