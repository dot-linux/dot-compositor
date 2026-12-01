// Copyright 2026 Reion Wong <reionwong@gmail.com>
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef DOT_WAYLAND_PROTOCOLS_DOT_SHELL_H_
#define DOT_WAYLAND_PROTOCOLS_DOT_SHELL_H_

#include <wayland-server-core.h>

#include <cstdint>

namespace dot::wm {
class WindowManager;
}

namespace dot::wayland {

class PrivilegedClients;

constexpr uint32_t kDotShellVersion = 1;

class WaylandDotShell
{
public:
    WaylandDotShell(wm::WindowManager* windowManager, PrivilegedClients* privileged);
    WaylandDotShell(const WaylandDotShell&) = delete;
    WaylandDotShell& operator=(const WaylandDotShell&) = delete;

    wm::WindowManager* windowManager() const { return m_windowManager; }
    PrivilegedClients* privileged() const { return m_privileged; }

private:
    wm::WindowManager* m_windowManager = nullptr;
    PrivilegedClients* m_privileged = nullptr;
};

// `shell` must outlive the global; registering it with the privileged registry hides it from ordinary clients.
wl_global* createDotShellGlobal(wl_display* display, WaylandDotShell* shell);

} // namespace dot::wayland

#endif // DOT_WAYLAND_PROTOCOLS_DOT_SHELL_H_
