// SPDX-License-Identifier: MIT
/* filedialog.h -- modal macOS file panels. Main thread. Return a POSIX path or "". */

#pragma once

#include <string>

namespace jc {

std::string save_dialog(const std::string &default_name, const std::string &ext); /* restricted to .ext */
std::string open_dialog();                                 /* any file */

} // namespace jc
