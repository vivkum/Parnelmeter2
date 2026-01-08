# The following functions contains all the flags passed to the different build stages.

set(PACK_REPO_PATH "C:/Users/Vivek/.mchp_packs" CACHE PATH "Path to the root of a pack repository.")

function(PanelMeter_default_default_XC32_assemble_rule target)
    set(options
        "-g"
        "${ASSEMBLER_PRE}"
        "-mprocessor=32CK1025GC01100"
        "-Wa,--defsym=__MPLAB_BUILD=1${MP_EXTRA_AS_POST},--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,--gdwarf-2"
        "-mdfp=${PACK_REPO_PATH}/Microchip/PIC32CK-GC_DFP/1.2.168/PIC32CK-GC01")
    list(REMOVE_ITEM options "")
    target_compile_options(${target} PRIVATE "${options}")
    target_compile_definitions(${target} PRIVATE "__DEBUG=1")
endfunction()
function(PanelMeter_default_default_XC32_assembleWithPreprocess_rule target)
    set(options
        "-x"
        "assembler-with-cpp"
        "-g"
        "${MP_EXTRA_AS_PRE}"
        "${DEBUGGER_NAME_AS_MACRO}"
        "-mdfp=${PACK_REPO_PATH}/Microchip/PIC32CK-GC_DFP/1.2.168/PIC32CK-GC01"
        "-mprocessor=32CK1025GC01100"
        "-Wa,--defsym=__MPLAB_BUILD=1${MP_EXTRA_AS_POST},--defsym=__MPLAB_DEBUG=1,--gdwarf-2,--defsym=__DEBUG=1")
    list(REMOVE_ITEM options "")
    target_compile_options(${target} PRIVATE "${options}")
    target_compile_definitions(${target}
        PRIVATE "__DEBUG=1"
        PRIVATE "XPRJ_default=default")
endfunction()
function(PanelMeter_default_default_XC32_compile_rule target)
    set(options
        "-g"
        "${CC_PRE}"
        "-x"
        "c"
        "-c"
        "-mprocessor=32CK1025GC01100"
        "-ffunction-sections"
        "-fdata-sections"
        "-O1"
        "-mdfp=${PACK_REPO_PATH}/Microchip/PIC32CK-GC_DFP/1.2.168/PIC32CK-GC01")
    list(REMOVE_ITEM options "")
    target_compile_options(${target} PRIVATE "${options}")
    target_compile_definitions(${target}
        PRIVATE "__DEBUG"
        PRIVATE "XPRJ_default=default")
    target_include_directories(${target}
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/mcc"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/file_system"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/hardware_access"
        PRIVATE "MCC_Panel/src/packs/CMSIS"
        PRIVATE "MCC_Panel/src/packs/CMSIS/CMSIS/Core/Include"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/packs/PIC32CK1025GC01100_DFP"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/mcc"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/file_system"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/hardware_access"
        PRIVATE "MCC_Panel/src/packs/CMSIS"
        PRIVATE "MCC_Panel/src/packs/CMSIS/CMSIS/Core/Include"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/packs/PIC32CK1025GC01100_DFP"
        PRIVATE "${PACK_REPO_PATH}/ARM/CMSIS/6.2.0/CMSIS/Core/Include")
endfunction()
function(PanelMeter_default_default_XC32_compile_cpp_rule target)
    set(options
        "-g"
        "${CC_PRE}"
        "${DEBUGGER_NAME_AS_MACRO}"
        "-mprocessor=32CK1025GC01100"
        "-frtti"
        "-fexceptions"
        "-fno-check-new"
        "-fenforce-eh-specs"
        "-ffunction-sections"
        "-O1"
        "-fno-common"
        "-mdfp=${PACK_REPO_PATH}/Microchip/PIC32CK-GC_DFP/1.2.168/PIC32CK-GC01")
    list(REMOVE_ITEM options "")
    target_compile_options(${target} PRIVATE "${options}")
    target_compile_definitions(${target}
        PRIVATE "__DEBUG"
        PRIVATE "XPRJ_default=default")
    target_include_directories(${target}
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/mcc"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/file_system"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/hardware_access"
        PRIVATE "MCC_Panel/src/packs/CMSIS"
        PRIVATE "MCC_Panel/src/packs/CMSIS/CMSIS/Core/Include"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/packs/PIC32CK1025GC01100_DFP"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/mcc"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/file_system"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/hardware_access"
        PRIVATE "MCC_Panel/src/packs/CMSIS"
        PRIVATE "MCC_Panel/src/packs/CMSIS/CMSIS/Core/Include"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/packs/PIC32CK1025GC01100_DFP"
        PRIVATE "${PACK_REPO_PATH}/ARM/CMSIS/6.2.0/CMSIS/Core/Include")
endfunction()
function(PanelMeter_default_dependentObject_rule target)
    set(options
        "-mprocessor=32CK1025GC01100"
        "-mdfp=${PACK_REPO_PATH}/Microchip/PIC32CK-GC_DFP/1.2.168/PIC32CK-GC01")
    list(REMOVE_ITEM options "")
    target_compile_options(${target} PRIVATE "${options}")
endfunction()
function(PanelMeter_default_link_rule target)
    set(options
        "-g"
        "${MP_EXTRA_LD_PRE}"
        "${DEBUGGER_OPTION_TO_LINKER}"
        "${DEBUGGER_NAME_AS_MACRO}"
        "-mprocessor=32CK1025GC01100"
        "-mno-device-startup-code"
        "-Wl,--defsym=__MPLAB_BUILD=1${MP_EXTRA_LD_POST},--script=${PanelMeter_default_LINKER_SCRIPT},--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,--defsym=_min_heap_size=4096,--gc-sections,-Map=mem.map,--report-mem,--memorysummary,memoryfile.xml"
        "-mdfp=${PACK_REPO_PATH}/Microchip/PIC32CK-GC_DFP/1.2.168/PIC32CK-GC01")
    list(REMOVE_ITEM options "")
    target_link_options(${target} PRIVATE "${options}")
    target_compile_definitions(${target} PRIVATE "XPRJ_default=default")
endfunction()
function(PanelMeter_default_bin2hex_rule target)
    add_custom_target(
        PanelMeter_default_Bin2Hex ALL
        COMMAND ${MP_BIN2HEX} ${PanelMeter_default_image_name}
        WORKING_DIRECTORY ${PanelMeter_default_output_dir}
        BYPRODUCTS "${PanelMeter_default_output_dir}/${PanelMeter_default_image_base_name}.hex"
        COMMENT "Convert build file to .hex")
    add_dependencies(PanelMeter_default_Bin2Hex ${target})
endfunction()
