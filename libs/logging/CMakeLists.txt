# Журнал собирается без SDK: он не знает ни о device, ни о железе
add_library(logging STATIC
    src/log.c
)

target_include_directories(logging PUBLIC
    include
)
