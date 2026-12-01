find_package(DotClients REQUIRED COMPONENTS accounts)

add_library(dot-shell-app-menus STATIC
    src/shell/menubar/app_menus_model.cpp
    src/shell/menubar/app_menus_model.h
    src/shell/menubar/app_menus_view.cpp
    src/shell/menubar/app_menus_view.h
)
target_link_libraries(dot-shell-app-menus PUBLIC dot-shell dot-shell-menubar
    dot-shell-menubar-view Dot::AccountsClient)
target_link_libraries(dot-compositor PRIVATE dot-shell-app-menus)
