// Copyright 2026 Reion Wong <reionwong@gmail.com>
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "core/logging.h"

namespace dot::core {

void setLoggingRules(std::string_view rules)
{
    base::logging::setRules(rules);
}

} // namespace dot::core

const dot::core::LogCategory cfWayland("dot.wayland");
const dot::core::LogCategory cfSession("dot.session");
const dot::core::LogCategory cfDrm("dot.drm");
const dot::core::LogCategory cfRender("dot.render");
const dot::core::LogCategory cfScene("dot.scene");
const dot::core::LogCategory cfCompositor("dot.compositor");
const dot::core::LogCategory cfInput("dot.input");
const dot::core::LogCategory cfInputTransitions("dot.input.transitions");
const dot::core::LogCategory cfCursorTransitions("dot.cursor.transitions");
