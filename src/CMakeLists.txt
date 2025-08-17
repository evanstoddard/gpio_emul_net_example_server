target_sources(gpio_emul_server PRIVATE
  main.c
)

target_include_directories(gpio_emul_server PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
)

add_subdirectory(server)
add_subdirectory(interface)
