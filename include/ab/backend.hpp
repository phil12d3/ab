#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace ab {

enum class BackendKind {
  Cpu,
  Cuda,
  Metal,
};

struct BackendInfo {
  BackendKind kind;
  std::string_view name;
  bool available;
};

std::string_view backend_name(BackendKind kind);
bool backend_available(BackendKind kind);
std::vector<BackendInfo> backend_inventory();
BackendKind default_backend();
BackendKind parse_backend(std::string_view value, bool& ok);

}  // namespace ab
