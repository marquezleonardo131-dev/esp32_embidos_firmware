/*************************************************************************
* @subject:   SOFTWARE EMBEBIDO
* @filename:   gpio_config_2026.c
* @project:   Workshop_driver_GpioAg2026
* @dependencies: 
* @processor:       ESP32
* @board:           PANTHER48
* @program_version: esp-idf v5.3.1
* @company:         TecNM /IT Chihuahua
* @description:     DEFIICION DE MACROS A REGISTROS
* @authors:         ALFREDO CHACON
* @brief:
* @created_on: 29 sept. 2026
* @updated_on:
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

// REGISTROS

/* ========================= REGISTROS GPIO (banco 1: pines 0-31) =========================
 * Cada puntero es CONSTANTE (la direccion no cambia) y apunta a un registro VOLATIL
 * (el hardware puede cambiarlo solo, el compilador no debe optimizar los accesos).*/
static volatile uint32_t * const ptr_gpio_out         = (uint32_t *)0x3FF44004UL; 
static volatile uint32_t * const ptr_gpio_w1ts        = (uint32_t *)0x3FF44008UL;
static volatile uint32_t * const ptr_gpio_w1tc        = (uint32_t *)0x3FF4400CUL;
static volatile uint32_t * const ptr_gpio_enable_w1ts = (uint32_t *)0x3FF44024UL;
static volatile uint32_t * const ptr_gpio_enable_w1tc = (uint32_t *)0x3FF44028UL;
static volatile uint32_t * const ptr_gpio_in          = (uint32_t *)0x3FF4403CUL;


/* ========================= TABLA IO_MUX: un puntero por pin =========================
 * Los pines que no existen (20, 24, 28-31) quedan en NULL, asi que la tabla tambien sirve
 * para validar:  (pin < 40) && (p_iomux[pin] != NULL)
 * Uso:   *p_iomux[18] |= FUN_IE;
 * ==================================================================================== */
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

/* Compatibilidad: IOMUX_REG(n) sigue funcionando igual que antes, ahora via puntero */
#define IOMUX_REG(NUM)      (*p_iomux[(NUM)])

#define FUN_WPD  (1UL<<7)
#define FUN_WPU  (1UL<<8)
#define FUN_IE   (1UL<<9)
#define MCU_SEL  (1UL<<13)
#define _BIT(X)  (1UL<<X)
// MACROSFUNCIONES
#define IS_IN_RANGE(VAL, MIN, MAX)  ((MIN <= VAL) && (VAL <= MAX))

#define IS_GPIO(NUM)   (((NUM) <= 19)   || (IS_IN_RANGE((NUM), 21, 23)) \
          || IS_IN_RANGE((NUM), 25, 27) \
          || IS_IN_RANGE((NUM), 32, 39))
      
#define IS_ONLY_IN(NUM)       ( IS_IN_RANGE(NUM,34,39) )
#endif