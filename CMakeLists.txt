cmake_minimum_required(VERSION 3.20)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(my_firmware_app)

# Add the directory to the include path
target_include_directories(app PRIVATE src)

target_sources(app PRIVATE
    src/main.c
    src/app/sys_manager.c
    src/app/gpio_service.c    # Add this line
    src/hardware/io/gpio_mgr.c
)