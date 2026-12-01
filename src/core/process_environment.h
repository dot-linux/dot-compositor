// Copyright 2026 Reion Wong <reionwong@gmail.com>
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef DOT_CORE_PROCESS_ENVIRONMENT_H_
#define DOT_CORE_PROCESS_ENVIRONMENT_H_

#include <string>
#include <vector>

namespace dot {

std::vector<std::string> childEnvironment();

} // namespace dot

#endif // DOT_CORE_PROCESS_ENVIRONMENT_H_
