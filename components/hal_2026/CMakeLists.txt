idf_component_register(
    SRCS
        "hal_gpio.c"
        "hal_timer.c"

    INCLUDE_DIRS
        "include"

    REQUIRES
        gpio_2026
        timer_2026
)