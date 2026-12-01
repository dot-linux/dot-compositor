add_library(dot-shell-launchpad STATIC
    launchpad.cpp
    launchpad.h
    launchpad_model.cpp
    launchpad_model.h
)
target_link_libraries(dot-shell-launchpad PUBLIC dot-shell-dock)
