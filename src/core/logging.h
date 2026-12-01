// Copyright 2026 Reion Wong <reionwong@gmail.com>
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef DOT_CORE_LOGGING_H_
#define DOT_CORE_LOGGING_H_

#include <string_view>

#include "base/logging.h"

namespace dot::core {

using LogCategory = base::LogCategory;

// Applies `rules` (base::logging::setRules syntax) to every category.
void setLoggingRules(std::string_view rules);

} // namespace dot::core

extern const dot::core::LogCategory cfWayland;
extern const dot::core::LogCategory cfSession;
extern const dot::core::LogCategory cfDrm;
extern const dot::core::LogCategory cfRender;
extern const dot::core::LogCategory cfScene;
extern const dot::core::LogCategory cfCompositor;
extern const dot::core::LogCategory cfInput;
extern const dot::core::LogCategory cfInputTransitions;
extern const dot::core::LogCategory cfCursorTransitions;

#endif // DOT_CORE_LOGGING_H_
