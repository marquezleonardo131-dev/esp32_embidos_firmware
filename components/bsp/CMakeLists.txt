idf_component_register(
    SRCS
        "bsp.c"
        "bsp_timer.c"

    INCLUDE_DIRS
        "include"

    REQUIRES
        hal_2026
        gpio_2026
        timer_2026
)