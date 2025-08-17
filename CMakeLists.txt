cmake_minimum_required(VERSION 4.0)

project(gpio_emul_server)

add_executable(gpio_emul_server)

add_subdirectory(src)
add_subdirectory(vendor/gpio_emul_net/lib)

target_include_directories(gpio_emul_server PRIVATE ${GPIO_EMUL_NET_LIB_INCLUDE_PATH})
target_link_libraries(gpio_emul_server PRIVATE gpio_emul_net_protocol)


