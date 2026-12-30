add_subdirectory(bridge-protocol/src)
add_subdirectory(no-OS-FatFS-SD-SDIO-SPI-RPi-Pico/src)

add_library(lib INTERFACE)

target_link_libraries(lib INTERFACE
  bridge_protocol
  no-OS-FatFS-SD-SDIO-SPI-RPi-Pico
)