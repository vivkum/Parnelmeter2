# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "C:\\work2\\asdaq_git\\PanelMetermplab\\PanalMeter_VS\\Software\\PanelMeter\\out\\PanelMeter"
  )
endif()
