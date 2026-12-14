
# Componente: Driver Timer 2026
# Autor: Leonardo Marquez
# Plataforma: ESP32 - PANTHER48
# Entorno: ESP-IDF v5.3.1

idf_component_register(
    SRCS
        "timer_2026.c"

    INCLUDE_DIRS
        "include"

    PRIV_REQUIRES
        esp_hw_support
        soc
)
