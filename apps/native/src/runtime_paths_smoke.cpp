#include "runtime_paths.h"

#include <filesystem>
#include <iostream>

int main() {
  const auto expected = nsRuntimePaths::executableDirOrDie();
  nsRuntimePaths::setCwdToExecutableDirOrDie();

  const auto cwd = std::filesystem::current_path();

  std::error_code ec;
  if (std::filesystem::equivalent(cwd, expected, ec)) {
    return 0;
  }

  std::cerr << "expected cwd == " << expected << " but got " << cwd
            << (ec ? (" (equivalent error: " + ec.message() + ")") : "")
            << "\n";
  return 1;
}
