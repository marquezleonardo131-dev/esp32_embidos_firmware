# Firmware ESP32 - PANTHER48

## Descripción del proyecto

Proyecto académico de la asignatura de Programación de Sistemas Embebidos del Instituto Tecnológico de Chihuahua.

El proyecto consiste en el desarrollo de un firmware modular para el microcontrolador ESP32 y la tarjeta PANTHER48, utilizando ESP-IDF y el acceso directo a registros de hardware.

La arquitectura permite separar la lógica de aplicación de la implementación específica del hardware, facilitando el mantenimiento, la reutilización y la escalabilidad del código.

## Objetivos

- Implementar drivers GPIO y Timer mediante acceso directo a registros.
- Desarrollar una capa HAL utilizando punteros a funciones.
- Implementar un BSP para la tarjeta PANTHER48.
- Integrar los componentes mediante una aplicación basada en una máquina de estados.
- Documentar el código fuente mediante Doxygen.
- Utilizar Git y GitHub para el control de versiones y el desarrollo colaborativo.

## Arquitectura del firmware

```text
+----------------------------------+
|           APLICACION             |
|       Laboratorio Version 2      |
+----------------------------------+
                 |
+----------------------------------+
|               BSP                |
|      Board Support Package       |
+----------------------------------+
                 |
+----------------------------------+
|               HAL                |
|    Hardware Abstraction Layer    |
+----------------------------------+
                 |
+----------------------------------+
|             DRIVERS              |
|          GPIO y TIMER            |
+----------------------------------+
                 |
+----------------------------------+
|        ESP32 - PANTHER48         |
+----------------------------------+
```

## Estructura del repositorio

```text
esp32_embidos_firmware/
├── components/
│   ├── gpio_2026/
│   ├── timer_2026/
│   ├── hal_2026/
│   └── bsp/
├── main/
├── docs/
├── CMakeLists.txt
├── Doxyfile
├── README.md
└── sdkconfig
```

## Componentes

| Componente | Descripción |
|---|---|
| gpio_2026 | Driver para configuración, lectura y escritura de GPIO. |
| timer_2026 | Driver para configuración y control de temporizadores. |
| hal_2026 | Abstracción de los drivers mediante punteros a funciones. |
| bsp | Configuración y control de los recursos de la tarjeta PANTHER48. |
| main | Aplicación principal basada en una máquina de estados. |

## Configuración de hardware

| Dispositivo | GPIO |
|---|---:|
| LED indicador | 2 |
| LED RGB rojo | 14 |
| LED RGB verde | 13 |
| LED RGB azul | 12 |
| Botón izquierdo | 18 |
| Botón derecho | 19 |

## Funcionamiento de la aplicación

La aplicación implementa una máquina de estados con tres estados principales:

- **BIENVENIDA:** estado inicial del sistema.
- **STANDBY:** estado de espera con parpadeo del LED indicador.
- **RUNNING:** estado de operación y control del LED RGB mediante los botones.

El sistema utiliza temporizadores para controlar los intervalos de parpadeo y detectar pulsaciones cortas y largas.

La consulta de botones y eventos de temporización se realiza mediante polling.

## Herramientas utilizadas

- Microcontrolador ESP32.
- Tarjeta PANTHER48.
- ESP-IDF v5.3.1.
- Lenguaje C.
- FreeRTOS.
- Visual Studio Code.
- Git y GitHub.
- Doxygen.
- Graphviz.

## Compilación y ejecución

Desde una terminal configurada para ESP-IDF:

```bash
idf.py build
idf.py flash
idf.py monitor
```

También es posible utilizar los comandos de la extensión ESP-IDF para Visual Studio Code:

- ESP-IDF: Build your project.
- ESP-IDF: Flash your project.
- ESP-IDF: Monitor your device.

## Documentación

La documentación técnica se genera mediante Doxygen y Graphviz.

Para generar la documentación, ejecutar desde la raíz del repositorio:

```bash
doxygen Doxyfile
```

La documentación HTML se encuentra en:

```text
docs/html/index.html
```

Incluye funciones, estructuras, enumeraciones, parámetros, código fuente y diagramas de dependencias.

## Créditos

Proyecto desarrollado de manera colaborativa como parte de las actividades académicas de Programación de Sistemas Embebidos.

Se reconocen las contribuciones de los autores originales y de los integrantes del equipo mediante los comentarios del código fuente y el historial de commits de Git.

## Licencia

Consultar el archivo LICENSE del repositorio y los avisos de autoría y licencia correspondientes a cada componente.

---

Instituto Tecnológico de Chihuahua — TecNM

2026