# The following variables contains the files used by the different stages of the build process.
set(PanelMeter_default_default_XC32_FILE_TYPE_assemble)
set_source_files_properties(${PanelMeter_default_default_XC32_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${PanelMeter_default_default_XC32_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(PanelMeter_default_default_XC32_FILE_TYPE_assembleWithPreprocess)
set_source_files_properties(${PanelMeter_default_default_XC32_FILE_TYPE_assembleWithPreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${PanelMeter_default_default_XC32_FILE_TYPE_assembleWithPreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(PanelMeter_default_default_XC32_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/LCD_FTI/lcd_7seg.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/app.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/app_demand.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/app_minmax.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/app_modbus.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/app_pulse.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/app_settings.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/app_status.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/appcom485.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/appcomm.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/appdataflash.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/appeeprom.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/applcd.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/appmeter.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/apprtc.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/apptouch.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/at90e_xx/at90e_xx.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/driver/i2c/src/drv_i2c.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/driver/memory/src/drv_memory.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/driver/memory/src/drv_memory_file_system.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/driver/sst26/src/drv_sst26.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/driver/sst26/src/drv_sst26_spi_interface.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/exceptions.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/initialization.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/interrupts.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/libc_syscalls.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/clock/plib_clock.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/cmcc/plib_cmcc.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/evsys/plib_evsys.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/nvic/plib_nvic.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/pm/plib_pm.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/port/plib_port.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/rtc/plib_rtc_timer.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/sercom/i2c_master/plib_sercom3_i2c_master.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/sercom/i2c_master/plib_sercom5_i2c_master.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/sercom/spi_master/plib_sercom4_spi_master.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/sercom/spi_master/plib_sercom6_spi_master.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/sercom/usart/plib_sercom0_usart.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/sercom/usart/plib_sercom1_usart.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/systick/plib_systick.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/peripheral/tcc/plib_tcc0.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/startup_xc32.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/stdio/xc32_monitor.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/cache/sys_cache.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/file_system/ff.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/file_system/ffunicode.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/fat_fs/hardware_access/diskio.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/src/sys_fs.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/src/sys_fs_fat_interface.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/fs/src/sys_fs_media_manager.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/int/src/sys_int.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/system/time/src/sys_time.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/tasks.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/touch/touch.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/touch/touch_example.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/i2c_disp/I2C.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/lcd_icons.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/meter_math/meter_math.c")
set_source_files_properties(${PanelMeter_default_default_XC32_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(PanelMeter_default_default_XC32_FILE_TYPE_compile_cpp)
set_source_files_properties(${PanelMeter_default_default_XC32_FILE_TYPE_compile_cpp} PROPERTIES LANGUAGE CXX)
set(PanelMeter_default_default_XC32_FILE_TYPE_link
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/touch/lib/qtm_acq_pic32ckgc_0x004e.X.a"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/touch/lib/qtm_freq_hop_auto_cm33_0x0004.X.a"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/touch/lib/qtm_freq_hop_cm33_0x0006.X.a"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/touch/lib/qtm_touch_key_cm33_0x0002.X.a")
set(PanelMeter_default_default_XC32_FILE_TYPE_bin2hex)

# The linker script used for the build.
set(PanelMeter_default_LINKER_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/../../../MCC_Panel/src/config/default/PIC32CK1025GC01100.ld")
set(PanelMeter_default_image_name "default.elf")
set(PanelMeter_default_image_base_name "default")

# The output directory of the final image.
set(PanelMeter_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/PanelMeter")

# The full path to the final image.
set(PanelMeter_default_full_path_to_image ${PanelMeter_default_output_dir}/${PanelMeter_default_image_name})
