#include "runtime_paths.h"

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>

#if defined(_WIN32)
  #include <direct.h>
  #include <windows.h>
#else
  #include <limits.h>
  #include <unistd.h>
#endif

namespace nsRuntimePaths {

static void die(const char* context) {
  std::cerr << "fatal: " << context << ": " << std::strerror(errno) << "\n";
  std::exit(1);
}

std::filesystem::path executableDirOrDie() {
#if defined(_WIN32)
  char buf[MAX_PATH];
  DWORD len = GetModuleFileNameA(nullptr, buf, static_cast<DWORD>(sizeof(buf)));
  if (len == 0 || len == sizeof(buf)) {
    std::cerr << "fatal: GetModuleFileNameA failed\n";
    std::exit(1);
  }
  return std::filesystem::path(buf).parent_path();
#else
  char buf[PATH_MAX];
  ssize_t len = ::readlink("/proc/self/exe", buf, sizeof(buf) - 1);
  if (len < 0) {
    die("readlink(/proc/self/exe)");
  }
  buf[len] = '\0';
  return std::filesystem::path(buf).parent_path();
#endif
}

void setCwdToExecutableDirOrDie() {
  const auto dir = executableDirOrDie();

#if defined(_WIN32)
  if (_chdir(dir.string().c_str()) != 0) {
    die("_chdir(executableDir)");
  }
#else
  if (::chdir(dir.c_str()) != 0) {
    die("chdir(executableDir)");
  }
#endif
}

}  // namespace nsRuntimePaths
