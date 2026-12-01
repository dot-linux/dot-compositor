// Copyright 2026 Reion Wong <reionwong@gmail.com>
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef DOT_WAYLAND_MAIN_MENU_H
#define DOT_WAYLAND_MAIN_MENU_H

#include <wayland-server-core.h>

namespace dot::wayland {

struct WaylandSeat;

// A choice counts as input on the seat.
wl_global *createMainMenuGlobal(wl_display *display, WaylandSeat *seat);

} // namespace dot::wayland

#endif
