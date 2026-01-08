set(DEPENDENT_MP_BIN2HEXPanelMeter_default_iraoFnaU "c:/Program Files/Microchip/xc32/v4.60/bin/xc32-bin2hex.exe")
set(DEPENDENT_DEPENDENT_TARGET_ELFPanelMeter_default_iraoFnaU ${CMAKE_CURRENT_LIST_DIR}/../../../../out/PanelMeter/default.elf)
set(DEPENDENT_TARGET_DIRPanelMeter_default_iraoFnaU ${CMAKE_CURRENT_LIST_DIR}/../../../../out/PanelMeter)
set(DEPENDENT_BYPRODUCTSPanelMeter_default_iraoFnaU ${DEPENDENT_TARGET_DIRPanelMeter_default_iraoFnaU}/${sourceFileNamePanelMeter_default_iraoFnaU}.c)
add_custom_command(
    OUTPUT ${DEPENDENT_TARGET_DIRPanelMeter_default_iraoFnaU}/${sourceFileNamePanelMeter_default_iraoFnaU}.c
    COMMAND ${DEPENDENT_MP_BIN2HEXPanelMeter_default_iraoFnaU} --image ${DEPENDENT_DEPENDENT_TARGET_ELFPanelMeter_default_iraoFnaU} --image-generated-c ${sourceFileNamePanelMeter_default_iraoFnaU}.c --image-generated-h ${sourceFileNamePanelMeter_default_iraoFnaU}.h --image-copy-mode ${modePanelMeter_default_iraoFnaU} --image-offset ${addressPanelMeter_default_iraoFnaU} 
    WORKING_DIRECTORY ${DEPENDENT_TARGET_DIRPanelMeter_default_iraoFnaU}
    DEPENDS ${DEPENDENT_DEPENDENT_TARGET_ELFPanelMeter_default_iraoFnaU})
add_custom_target(
    dependent_produced_source_artifactPanelMeter_default_iraoFnaU 
    DEPENDS ${DEPENDENT_TARGET_DIRPanelMeter_default_iraoFnaU}/${sourceFileNamePanelMeter_default_iraoFnaU}.c
    )
