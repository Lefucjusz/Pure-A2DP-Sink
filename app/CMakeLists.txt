add_library(app INTERFACE)

add_subdirectory(bluetooth)

target_link_libraries(app
    INTERFACE
        bluetooth
)
