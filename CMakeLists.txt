project(
    tla2024
    DESCRIPTION "TLA2024 ADC driver"
    LANGUAGES C
)

include(${PROJECT_NAME} OPTIONAL)

add_library(tla2024 STATIC
    src/tla2024.c
)

target_include_directories(tla2024
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/include
    PUBLIC  ${GENERATED_INCLUDE_DIR}
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(tla2024
    PRIVATE stm32cubemx
)
