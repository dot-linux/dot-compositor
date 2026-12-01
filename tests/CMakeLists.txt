find_package(GTest)
if(NOT GTest_FOUND)
    message(FATAL_ERROR "BUILD_TESTING=ON needs GoogleTest (Debian: libgtest-dev)")
endif()
pkg_check_modules(WaylandClient REQUIRED IMPORTED_TARGET wayland-client)

add_library(dot-test-loop STATIC loop_test_util.cpp)
target_link_libraries(dot-test-loop PUBLIC dot-core)

# dot_add_test(name libraries...)
function(dot_add_test name)
    add_executable(${name} ${name}.cpp gtest_toolkit_main.cpp)
    target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(${name} PRIVATE GTest::gtest dot-core dot-test-loop
        ${ARGN})
    add_test(NAME ${name} COMMAND ${name})
endfunction()

dot_add_test(main_loop_test dot-toolkit-host)
dot_add_test(core_test)
target_sources(core_test PRIVATE ${PROJECT_SOURCE_DIR}/src/core/compositor_options.cpp)
target_compile_definitions(core_test PRIVATE
    DOT_PORTAL_BACKEND="${CMAKE_INSTALL_FULL_LIBEXECDIR}/xdg-desktop-portal-dot"
    DOT_SCREEN_RECORDER="${CMAKE_INSTALL_FULL_LIBEXECDIR}/dot-screenrecorder"
    DOT_BINDIR="${CMAKE_INSTALL_FULL_BINDIR}")

dot_add_test(image_capture_test dot-compositor-core dot-session PkgConfig::WaylandClient)
dot_add_test(serial_tracker_test dot-wayland)
dot_add_test(client_tracker_test dot-wayland)
dot_add_test(wayland_server_test dot-wayland PkgConfig::WaylandClient)
dot_add_test(scene_test dot-scene)
dot_add_test(shm_pool_test dot-compositor-core)
dot_add_test(buffer_test dot-compositor-core)
dot_add_test(surface_test dot-compositor-core)
dot_add_test(wayland_protocol_test dot-compositor-core dot-wayland-dmabuf
    PkgConfig::WaylandClient)
dot_add_test(xkb_tracker_test dot-input)
dot_add_test(key_translator_test dot-input)
dot_add_test(input_test dot-input)
dot_add_test(vt_switch_test dot-input)
dot_add_test(computer_control_test dot-computer-control)
dot_add_test(remembered_apps_test dot-computer-control)
dot_add_test(touch_test dot-input)
foreach(test pointer_acceleration_test touchpad_click_test)
    add_executable(${test} ${test}.cpp)
    target_link_libraries(${test} PRIVATE dot-mouse-settings GTest::gtest_main)
    add_test(NAME ${test} COMMAND ${test})
endforeach()
add_executable(mouse_settings_test mouse_settings_test.cpp)
target_include_directories(mouse_settings_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(mouse_settings_test PRIVATE dot-mouse-settings GTest::gtest_main)
add_test(NAME mouse_settings_test COMMAND mouse_settings_test)
add_executable(touchpad_settings_test touchpad_settings_test.cpp)
target_include_directories(touchpad_settings_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(touchpad_settings_test PRIVATE dot-mouse-settings GTest::gtest_main)
add_test(NAME touchpad_settings_test COMMAND touchpad_settings_test)
add_executable(touchscreen_settings_test touchscreen_settings_test.cpp)
target_include_directories(touchscreen_settings_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(touchscreen_settings_test PRIVATE dot-mouse-settings GTest::gtest_main)
add_test(NAME touchscreen_settings_test COMMAND touchscreen_settings_test)
add_executable(keyboard_settings_test keyboard_settings_test.cpp)
target_include_directories(keyboard_settings_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(keyboard_settings_test PRIVATE dot-keyboard-settings GTest::gtest_main)
add_test(NAME keyboard_settings_test COMMAND keyboard_settings_test)
dot_add_test(drm_selection_test dot-backend)
dot_add_test(drm_properties_test dot-backend)
dot_add_test(drm_configuration_planner_test dot-fake-drm)
dot_add_test(drm_multi_device_planner_test dot-backend)
dot_add_test(drm_hotplug_monitor_test dot-backend)
dot_add_test(gpu_boost_policy_test dot-backend)
dot_add_test(libseat_session_test dot-backend)

add_executable(dot-shm-demo manual/shm_client.cpp)
target_link_libraries(dot-shm-demo PRIVATE PkgConfig::WaylandClient)

dot_add_test(sub_surface_test dot-compositor-core)
dot_add_test(wm_test dot-wm)
dot_add_test(subsurface_output_protocol_test dot-compositor-core PkgConfig::WaylandClient)
dot_add_test(seat_protocol_test dot-wayland-input dot-wm
    PkgConfig::WaylandClient PkgConfig::Xkbcommon)
dot_add_test(xdg_positioner_test dot-wayland-shell)
dot_add_test(shell_surface_test dot-decoration)
dot_add_test(shell_surface_crossfade_test dot-decoration)
dot_add_test(shell_surface_multi_display_test dot-decoration)
dot_add_test(shell_surface_popup_test dot-decoration)
dot_add_test(shell_surface_shadow_test dot-decoration)
dot_add_test(decoration_test dot-decoration)
dot_add_test(text_test dot-decoration PkgConfig::TitleText)
dot_add_test(xdg_shell_protocol_test dot-wayland-shell dot-wayland-input
    dot-wayland-private-shell PkgConfig::WaylandClient)
dot_add_test(status_item_protocol_test dot-wayland-shell dot-wayland-input
    PkgConfig::WaylandClient)
dot_add_test(main_menu_protocol_test dot-wayland-shell dot-wayland-input
    PkgConfig::WaylandClient)
dot_add_test(gtk_shell_protocol_test dot-wayland-shell PkgConfig::WaylandClient)
dot_add_test(protocol_binding_test dot-wayland-globals PkgConfig::WaylandClient)
set_tests_properties(protocol_binding_test PROPERTIES TIMEOUT 60)
# DOT_LIBFUZZER needs clang.
option(DOT_LIBFUZZER "Build protocol_fuzzer for libFuzzer" OFF)
add_executable(protocol_fuzzer protocol_fuzzer.cpp)
target_include_directories(protocol_fuzzer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(protocol_fuzzer PRIVATE dot-wayland-globals PkgConfig::WaylandClient)
if(DOT_LIBFUZZER)
    target_compile_definitions(protocol_fuzzer PRIVATE DOT_LIBFUZZER)
    target_compile_options(protocol_fuzzer PRIVATE -fsanitize=fuzzer,address)
    target_link_options(protocol_fuzzer PRIVATE -fsanitize=fuzzer,address)
else()
    add_test(NAME protocol_fuzzer COMMAND protocol_fuzzer)
    set_tests_properties(protocol_fuzzer PROPERTIES TIMEOUT 300)
endif()
dot_add_test(xdg_foreign_protocol_test dot-wayland-shell dot-wayland-input
    PkgConfig::WaylandClient)
dot_add_test(xdg_toplevel_drag_protocol_test dot-wayland-shell dot-wayland-input
    PkgConfig::WaylandClient)
dot_add_test(foreign_toplevel_list_test dot-wayland-private-shell dot-input
    dot-compositor-core PkgConfig::WaylandClient)
dot_add_test(private_shell_protocol_test dot-wayland-private-shell
    dot-wayland-shell dot-wayland-input PkgConfig::WaylandClient)
dot_add_test(work_area_test dot-wm)
dot_add_test(dock_layout_test dot-wm)
dot_add_test(session_lock_test dot-session dot-wm dot-scene dot-decoration)
dot_add_test(accelerator_test dot-accelerators dot-session dot-wm
    dot-scene)
dot_add_test(xdg_decoration_protocol_test dot-wayland-shell dot-wayland-input
    dot-decoration PkgConfig::WaylandClient)
add_executable(dot-subsurface-demo manual/subsurface_client.cpp)
target_link_libraries(dot-subsurface-demo PRIVATE PkgConfig::WaylandClient)

add_executable(dot-xdg-demo manual/xdg_client.cpp)
target_link_libraries(dot-xdg-demo PRIVATE PkgConfig::WaylandClient dot-protocols)

add_executable(dot-decoration-demo manual/decoration_client.cpp)
target_link_libraries(dot-decoration-demo
    PRIVATE PkgConfig::WaylandClient dot-protocols)

add_executable(dot-shell-session-launcher manual/shell_session_launcher.cpp)

add_executable(dot-input-demo manual/input_client.cpp)
target_link_libraries(dot-input-demo PRIVATE PkgConfig::WaylandClient PkgConfig::Xkbcommon)
target_compile_definitions(subsurface_output_protocol_test PRIVATE
    SUBSURFACE_DEMO_PATH="$<TARGET_FILE:dot-subsurface-demo>")
add_dependencies(subsurface_output_protocol_test dot-subsurface-demo)

dot_add_test(output_scheduler_test dot-output-scheduler dot-compositor-core dot-decoration)

dot_add_test(clipboard_protocol_test dot-wayland-input PkgConfig::WaylandClient)
set_tests_properties(clipboard_protocol_test PROPERTIES TIMEOUT 30)

dot_add_test(selection_test dot-input)

dot_add_test(dmabuf_test dot-wayland-dmabuf dot-compositor-core
    PkgConfig::WaylandClient PkgConfig::Libdrm)

dot_add_test(shadow_test dot-decoration)
dot_add_test(shadow_controller_test dot-decoration)
dot_add_test(shadow_pixel_test dot-decoration dot-render)
set_tests_properties(shadow_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")

dot_add_test(motion_test dot-scene)
dot_add_test(window_animation_test dot-scene)
dot_add_test(screen_transition_node_test dot-scene)
dot_add_test(desk_switch_node_test dot-scene)
dot_add_test(desks_test dot-wm)
dot_add_test(overview_layout_test dot-wm)
dot_add_test(overview_node_test dot-scene)
dot_add_test(overview_test dot-wm)
dot_add_test(show_desktop_test dot-wm)
dot_add_test(hot_corner_test dot-accelerators)
dot_add_test(menu_shortcut_test dot-accelerators)

dot_add_test(cursor_test dot-cursor)
dot_add_test(output_cursor_router_test dot-cursor)

dot_add_test(overlay_candidate_test dot-scene)
dot_add_test(plane_assignment_test dot-backend PkgConfig::Libdrm)
dot_add_test(sync_fence_test dot-sync dot-compositor-core)
dot_add_test(commit_readiness_test dot-sync dot-compositor-core)

add_library(dot-fake-drm STATIC fake_drm_device.cpp fake_drm_device.h)
target_include_directories(dot-fake-drm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(dot-fake-drm PUBLIC dot-backend PkgConfig::Libdrm)

dot_add_test(scanout_test dot-fake-drm dot-compositor-core)
dot_add_test(hardware_cursor_test dot-fake-drm dot-cursor dot-session)

dot_add_test(window_hints_protocol_test dot-wayland-shell PkgConfig::WaylandClient)
dot_add_test(surface_blur_protocol_test dot-wayland-shell PkgConfig::WaylandClient)

dot_add_test(dnd_protocol_test dot-cursor dot-wayland-input
    dot-wayland-private-shell PkgConfig::WaylandClient)

dot_add_test(data_control_protocol_test dot-wayland-input dot-wayland-private-shell
    dot-wayland-shell PkgConfig::WaylandClient)

dot_add_test(dnd_toolkit_test dot-wayland-input dot-wayland-shell PkgConfig::WaylandClient)
target_compile_definitions(dnd_toolkit_test PRIVATE GTK_DND_CLIENT="${CMAKE_CURRENT_SOURCE_DIR}/dnd/gtk_client.py")
set_tests_properties(dnd_toolkit_test PROPERTIES TIMEOUT 70)

set_tests_properties(private_shell_protocol_test PROPERTIES TIMEOUT 60)

dot_add_test(viewporter_test dot-compositor-core)
dot_add_test(viewporter_protocol_test dot-compositor-core PkgConfig::WaylandClient)
set_tests_properties(viewporter_protocol_test PROPERTIES TIMEOUT 30)
dot_add_test(viewporter_pixel_test dot-compositor-core dot-input dot-render
    PkgConfig::Gbm PkgConfig::Libdrm)
set_tests_properties(viewporter_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")

dot_add_test(fractional_scale_protocol_test dot-compositor-core PkgConfig::WaylandClient)
set_tests_properties(fractional_scale_protocol_test PROPERTIES TIMEOUT 30)

dot_add_test(fractional_scale_pixel_test dot-compositor-core dot-render)
set_tests_properties(fractional_scale_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")

dot_add_test(output_scale_test dot-input)
dot_add_test(display_types_test dot-display)
dot_add_test(edid_test dot-display)
dot_add_test(display_preferences_test dot-display)
dot_add_test(recommended_scale_test dot-display)
dot_add_test(display_transform_test dot-display)
dot_add_test(mirror_transform_test dot-display)
dot_add_test(display_layout_test dot-display)
dot_add_test(chromeos_display_layout_test dot-display)
dot_add_test(display_configuration_validator_test dot-display)
dot_add_test(display_manager_test dot-display)
dot_add_test(native_display_delegate_test dot-display)
target_sources(native_display_delegate_test PRIVATE
    fake_native_display_delegate.cpp fake_native_display_delegate.h)
dot_add_test(display_configuration_controller_test dot-display)
target_sources(display_configuration_controller_test PRIVATE
    fake_native_display_delegate.cpp fake_native_display_delegate.h)
dot_add_test(night_light_test dot-display)
dot_add_test(display_config_service_test dot-display-ipc)
target_sources(display_config_service_test PRIVATE
    fake_native_display_delegate.cpp fake_native_display_delegate.h)

dot_add_test(presentation_test dot-compositor-core)
dot_add_test(presentation_protocol_test dot-compositor-core PkgConfig::WaylandClient)
add_executable(dot-presentation-client manual/presentation_client.cpp)
target_link_libraries(dot-presentation-client PRIVATE dot-protocols PkgConfig::WaylandClient)

dot_add_test(drm_output_test dot-backend dot-compositor-core PkgConfig::WaylandClient)
target_sources(drm_output_test PRIVATE fake_drm_device.cpp)
set_tests_properties(drm_output_test PROPERTIES TIMEOUT 60 ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")

dot_add_test(window_visual_test dot-decoration)
dot_add_test(window_visual_pixel_test dot-decoration dot-render)
set_tests_properties(window_visual_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
add_executable(toolkit-resize-client visuals/toolkit_client.cpp)
target_link_libraries(toolkit-resize-client PRIVATE Dot::Toolkit)
# The GTK clients activate portal and gvfs services on the session bus.
dot_add_test(window_visual_toolkit_test dot-wayland-input dot-wayland-shell
    dot-decoration dot-render PkgConfig::WaylandClient)
target_compile_definitions(window_visual_toolkit_test PRIVATE
    TOOLKIT_RESIZE_CLIENT="$<TARGET_FILE:toolkit-resize-client>"
    ELECTRON_VISUAL_CLIENT="${CMAKE_CURRENT_SOURCE_DIR}/visuals/electron_client.js")
add_dependencies(window_visual_toolkit_test toolkit-resize-client)
set_tests_properties(window_visual_toolkit_test PROPERTIES TIMEOUT 70
    ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")

if(DOT_ENABLE_XWAYLAND)
    dot_add_test(xwayland_test dot-xwayland dot-wayland-shell dot-wayland-input dot-render dot-decoration PkgConfig::WaylandClient)
    add_executable(xwayland-startup-fault manual/xwayland_startup_fault.cpp)
    target_compile_definitions(xwayland_test PRIVATE XWAYLAND_FAULT_PATH="$<TARGET_FILE:xwayland-startup-fault>")
    add_executable(x11-test-client xwayland/x11_client.cpp)
    target_link_libraries(x11-test-client PRIVATE PkgConfig::Xcb)
    target_compile_definitions(xwayland_test PRIVATE X11_TEST_CLIENT="$<TARGET_FILE:x11-test-client>"
        GTK_DND_CLIENT="${CMAKE_CURRENT_SOURCE_DIR}/dnd/gtk_client.py")
    add_dependencies(xwayland_test xwayland-startup-fault x11-test-client)
    set_tests_properties(xwayland_test PROPERTIES TIMEOUT 90 ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
endif()

dot_add_test(display_runtime_test dot-display-runtime dot-session)

dot_add_test(capture_pixel_test dot-render)
dot_add_test(render_internals_test dot-render PkgConfig::Gbm PkgConfig::Libdrm)
set_tests_properties(render_internals_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
set_tests_properties(capture_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
dot_add_test(desk_switch_pixel_test dot-scene dot-render)
set_tests_properties(desk_switch_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
dot_add_test(overview_pixel_test dot-scene dot-render)
set_tests_properties(overview_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
dot_add_test(wallpaper_pixel_test dot-scene dot-render)
set_tests_properties(wallpaper_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
set_tests_properties(image_capture_test PROPERTIES TIMEOUT 15)


dot_add_test(damage_test dot-compositor-core)
dot_add_test(damage_pixel_test dot-scene dot-render)
set_tests_properties(damage_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
dot_add_test(damage_gbm_test dot-scene dot-render PkgConfig::Gbm)
dot_add_test(dmabuf_format_gbm_test dot-render PkgConfig::Gbm)
dot_add_test(capture_dmabuf_gbm_test dot-render PkgConfig::Gbm PkgConfig::Libdrm)

dot_add_test(idle_notify_protocol_test dot-wayland-input PkgConfig::WaylandClient)

dot_add_test(auth_controller_test dot-auth)
dot_add_test(switcher_view_test dot-switcher)
dot_add_test(shell_test dot-shell dot-computer-control dot-session
    dot-wayland-input)
target_sources(shell_test PRIVATE ${PROJECT_SOURCE_DIR}/src/core/computer_control_environment.cpp)
dot_add_test(shell_gpu_pixel_test dot-shell dot-render)
set_tests_properties(shell_gpu_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
add_executable(dot-shell-memory-bench manual/shell_memory_bench.cpp)
target_include_directories(dot-shell-memory-bench PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(dot-shell-memory-bench PRIVATE dot-shell-osd dot-shell-dock-view
    dot-shell-wallpaper dot-shell-launchpad-view dot-shell-notification-view dot-shell-notification
    dot-shell-screenshot
    dot-decoration dot-render dot-test-loop)
dot_add_test(panel_gpu_pixel_test dot-auth dot-render)
target_include_directories(panel_gpu_pixel_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
set_tests_properties(panel_gpu_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
dot_add_test(switcher_gpu_pixel_test dot-switcher dot-render)
set_tests_properties(switcher_gpu_pixel_test PROPERTIES ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;EGL_PLATFORM=surfaceless")
dot_add_test(auth_ui_test dot-auth)
target_compile_definitions(auth_ui_test PRIVATE DOT_PO_DIR="${PROJECT_SOURCE_DIR}/po")
dot_add_test(greetd_backend_test dot-auth)
dot_add_test(screen_saver_service_test dot-session)
dot_add_test(applications_service_test dot-session)

dot_add_test(window_debug_service_test dot-session)

dot_add_test(sleep_lock_test dot-session)

dot_add_test(power_button_test dot-session)

dot_add_test(input_method_protocol_test dot-wayland-input PkgConfig::WaylandClient)
set_tests_properties(input_method_protocol_test PROPERTIES TIMEOUT 45)

add_executable(input_method_settings_test input_method_settings_test.cpp)
target_include_directories(input_method_settings_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(input_method_settings_test PRIVATE dot-input-method-settings
    GTest::gtest_main)
add_test(NAME input_method_settings_test COMMAND input_method_settings_test)

add_executable(input_method_launched_client input_method/launched_client.cpp)
target_link_libraries(input_method_launched_client PRIVATE PkgConfig::WaylandClient)
dot_add_test(input_method_launcher_test dot-wayland-input
    dot-wayland-private-shell PkgConfig::WaylandClient)
target_compile_definitions(input_method_launcher_test PRIVATE
    DOT_LAUNCHED_CLIENT="$<TARGET_FILE:input_method_launched_client>")
add_dependencies(input_method_launcher_test input_method_launched_client)
set_tests_properties(input_method_launcher_test PROPERTIES TIMEOUT 60)

# Sanitizer builds need a scale of about 5.
set(DOT_TEST_TIMEOUT_SCALE 1 CACHE STRING "Multiplier for every test's TIMEOUT")
if(NOT DOT_TEST_TIMEOUT_SCALE EQUAL 1)
    get_directory_property(dot_all_tests TESTS)
    foreach(test ${dot_all_tests})
        get_test_property(${test} TIMEOUT timeout)
        if(timeout AND NOT timeout STREQUAL "NOTFOUND")
            math(EXPR scaled "${timeout} * ${DOT_TEST_TIMEOUT_SCALE}")
            set_tests_properties(${test} PROPERTIES TIMEOUT ${scaled})
        endif()
    endforeach()
endif()

add_subdirectory(shell)

# The last test fails when a test left a process behind or ran outside the
# launcher; ctest runs it after every other test, also when only some are
# chosen.
add_test(NAME isolation-start COMMAND ${DOT_PYTHON} ${CMAKE_CURRENT_SOURCE_DIR}/isolate.py
    --start ${DOT_TEST_RECORD})
add_test(NAME isolation-check
    COMMAND ${DOT_PYTHON} ${CMAKE_CURRENT_SOURCE_DIR}/isolate.py --check ${DOT_TEST_RECORD}/writes.log
        --since ${DOT_TEST_RECORD}/since --ctest ${CMAKE_CTEST_COMMAND} ${CMAKE_BINARY_DIR})
set_tests_properties(isolation-start PROPERTIES FIXTURES_SETUP isolation)
set_tests_properties(isolation-check PROPERTIES FIXTURES_CLEANUP isolation)
foreach(directory ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/shell)
    get_property(tests DIRECTORY ${directory} PROPERTY TESTS)
    list(REMOVE_ITEM tests isolation-start isolation-check)
    set_property(TEST ${tests} DIRECTORY ${directory} APPEND PROPERTY FIXTURES_REQUIRED isolation)
endforeach()
