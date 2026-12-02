add_library(app INTERFACE) # TODO clean this up

add_subdirectory(bluetooth)

target_link_libraries(app
    INTERFACE
        bluetooth
)
