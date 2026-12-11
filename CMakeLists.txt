if(CONFIG_SHIELD_KLOR_RIGHT AND CONFIG_SERIAL)
  target_sources(app PRIVATE src/ps2_baud_override.c)
endif()
