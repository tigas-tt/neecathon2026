idf_component_register(SRCS "alarm_block.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES esp_driver_gpio esp_timer)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)
