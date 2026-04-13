#pragma once

#include <filesystem>

namespace nsRuntimePaths {
std::filesystem::path executableDirOrDie();
void setCwdToExecutableDirOrDie();
}  // namespace nsRuntimePaths
