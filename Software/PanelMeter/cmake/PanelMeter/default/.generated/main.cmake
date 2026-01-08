# cmake files support debug production
include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(PanelMeter_default_library_list )

# Handle files with suffix s, for group default-XC32
if(PanelMeter_default_default_XC32_FILE_TYPE_assemble)
add_library(PanelMeter_default_default_XC32_assemble OBJECT ${PanelMeter_default_default_XC32_FILE_TYPE_assemble})
    PanelMeter_default_default_XC32_assemble_rule(PanelMeter_default_default_XC32_assemble)
    list(APPEND PanelMeter_default_library_list "$<TARGET_OBJECTS:PanelMeter_default_default_XC32_assemble>")

endif()

# Handle files with suffix S, for group default-XC32
if(PanelMeter_default_default_XC32_FILE_TYPE_assembleWithPreprocess)
add_library(PanelMeter_default_default_XC32_assembleWithPreprocess OBJECT ${PanelMeter_default_default_XC32_FILE_TYPE_assembleWithPreprocess})
    PanelMeter_default_default_XC32_assembleWithPreprocess_rule(PanelMeter_default_default_XC32_assembleWithPreprocess)
    list(APPEND PanelMeter_default_library_list "$<TARGET_OBJECTS:PanelMeter_default_default_XC32_assembleWithPreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC32
if(PanelMeter_default_default_XC32_FILE_TYPE_compile)
add_library(PanelMeter_default_default_XC32_compile OBJECT ${PanelMeter_default_default_XC32_FILE_TYPE_compile})
    PanelMeter_default_default_XC32_compile_rule(PanelMeter_default_default_XC32_compile)
    list(APPEND PanelMeter_default_library_list "$<TARGET_OBJECTS:PanelMeter_default_default_XC32_compile>")

endif()

# Handle files with suffix cpp, for group default-XC32
if(PanelMeter_default_default_XC32_FILE_TYPE_compile_cpp)
add_library(PanelMeter_default_default_XC32_compile_cpp OBJECT ${PanelMeter_default_default_XC32_FILE_TYPE_compile_cpp})
    PanelMeter_default_default_XC32_compile_cpp_rule(PanelMeter_default_default_XC32_compile_cpp)
    list(APPEND PanelMeter_default_library_list "$<TARGET_OBJECTS:PanelMeter_default_default_XC32_compile_cpp>")

endif()

# Handle files with suffix [cC], for group default-XC32
if(PanelMeter_default_default_XC32_FILE_TYPE_dependentObject)
add_library(PanelMeter_default_default_XC32_dependentObject OBJECT ${PanelMeter_default_default_XC32_FILE_TYPE_dependentObject})
    PanelMeter_default_default_XC32_dependentObject_rule(PanelMeter_default_default_XC32_dependentObject)
    list(APPEND PanelMeter_default_library_list "$<TARGET_OBJECTS:PanelMeter_default_default_XC32_dependentObject>")

endif()

# Handle files with suffix elf, for group default-XC32
if(PanelMeter_default_default_XC32_FILE_TYPE_bin2hex)
add_library(PanelMeter_default_default_XC32_bin2hex OBJECT ${PanelMeter_default_default_XC32_FILE_TYPE_bin2hex})
    PanelMeter_default_default_XC32_bin2hex_rule(PanelMeter_default_default_XC32_bin2hex)
    list(APPEND PanelMeter_default_library_list "$<TARGET_OBJECTS:PanelMeter_default_default_XC32_bin2hex>")

endif()


# Main target for this project
add_executable(PanelMeter_default_image_iraoFnaU ${PanelMeter_default_library_list})

if(NOT CMAKE_HOST_WIN32)
    set_target_properties(PanelMeter_default_image_iraoFnaU PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${PanelMeter_default_output_dir})
endif()
set_target_properties(PanelMeter_default_image_iraoFnaU PROPERTIES OUTPUT_NAME "default")
set_target_properties(PanelMeter_default_image_iraoFnaU PROPERTIES SUFFIX ".elf")

target_link_libraries(PanelMeter_default_image_iraoFnaU PRIVATE ${PanelMeter_default_default_XC32_FILE_TYPE_link})


# Add the link options from the rule file.
PanelMeter_default_link_rule(PanelMeter_default_image_iraoFnaU)

# Call bin2hex function from the rule file
PanelMeter_default_bin2hex_rule(PanelMeter_default_image_iraoFnaU)

if(CMAKE_HOST_WIN32)
    add_custom_command(
        TARGET PanelMeter_default_image_iraoFnaU
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory ${PanelMeter_default_output_dir}
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:PanelMeter_default_image_iraoFnaU> ${PanelMeter_default_output_dir}/${PanelMeter_default_original_image_name}
        BYPRODUCTS ${PanelMeter_default_output_dir}/${PanelMeter_default_original_image_name}
        COMMENT "Copying elf to out location")
    set_property(
        TARGET PanelMeter_default_image_iraoFnaU
        APPEND PROPERTY ADDITIONAL_CLEAN_FILES
        ${PanelMeter_default_output_dir}/${PanelMeter_default_original_image_name})
endif()

