# USB/Bluetooth output indicator: only for the half that talks to the host,
# and only when the cornix_indicator shield enables the WS2812 widget.
if(CONFIG_RGBLED_WIDGET_WS2812 AND CONFIG_ZMK_SPLIT_ROLE_CENTRAL AND CONFIG_ZMK_USB)
  target_sources(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/output_indicator.c)
endif()
