// Copyright 2026 Reion Wong <reionwong@gmail.com>
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef DOT_DECORATION_OVERVIEW_WINDOW_FRAME_H_
#define DOT_DECORATION_OVERVIEW_WINDOW_FRAME_H_

#include "scene/overview_node.h"

namespace dot::decoration {

class Theme;

scene::OverviewWindowFrame overviewWindowFrame(const Theme *theme);

} // namespace dot::decoration

#endif // DOT_DECORATION_OVERVIEW_WINDOW_FRAME_H_
