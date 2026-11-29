idf_component_register(SRCS "Neecathon.cpp" "rfid_block.cpp"
                    INCLUDE_DIRS ".")
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)
