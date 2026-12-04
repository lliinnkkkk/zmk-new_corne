# Keep the upstream RPC implementations and change only their registration policy.
if(CONFIG_ZMK_STUDIO_RPC AND CONFIG_ZMK_STUDIO_LOCKING)
  foreach(subsystem keymap behavior)
    set_property(SOURCE
      "${APPLICATION_SOURCE_DIR}/src/studio/${subsystem}_subsystem.c"
      DIRECTORY "${APPLICATION_SOURCE_DIR}"
      APPEND PROPERTY COMPILE_OPTIONS
      -include "${CMAKE_CURRENT_LIST_DIR}/include/studio_read_only.h")
  endforeach()
endif()
