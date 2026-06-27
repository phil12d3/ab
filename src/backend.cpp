#include "ab/backend.hpp"
#include "ab/backend_hooks.hpp"

#include "ab/config.hpp"

#include <array>
#include <string_view>

namespace ab {

namespace {

constexpr std::array<std::string_view, 3> kBackendNames{
    "cpu",
    "cuda",
    "metal",
};

bool is_backend_available(BackendKind kind) {
  switch (kind) {
    case BackendKind::Cpu:
      return true;
    case BackendKind::Cuda:
#if defined(AB_ENABLE_CUDA) && AB_ENABLE_CUDA
      return true;
#else
      return false;
#endif
    case BackendKind::Metal:
#if defined(AB_ENABLE_METAL) && AB_ENABLE_METAL
      return true;
#else
      return false;
#endif
  }
  return false;
}

}  // namespace

std::string_view backend_name(BackendKind kind) {
  switch (kind) {
    case BackendKind::Cpu:
      return kBackendNames[0];
    case BackendKind::Cuda:
      return kBackendNames[1];
    case BackendKind::Metal:
      return kBackendNames[2];
  }
  return "unknown";
}

bool backend_available(BackendKind kind) {
  return is_backend_available(kind);
}

std::vector<BackendInfo> backend_inventory() {
  std::vector<BackendInfo> backends;
  backends.push_back(cpu_backend_info());

#if defined(AB_ENABLE_CUDA) && AB_ENABLE_CUDA
  backends.push_back(cuda_backend_info());
#endif

#if defined(AB_ENABLE_METAL) && AB_ENABLE_METAL
  backends.push_back(metal_backend_info());
#endif

  return backends;
}

BackendKind default_backend() {
  if (is_backend_available(BackendKind::Cuda)) {
    return BackendKind::Cuda;
  }
  if (is_backend_available(BackendKind::Metal)) {
    return BackendKind::Metal;
  }
  return BackendKind::Cpu;
}

BackendKind parse_backend(std::string_view value, bool& ok) {
  ok = true;
  if (value == "cpu") {
    return BackendKind::Cpu;
  }
  if (value == "cuda") {
    return BackendKind::Cuda;
  }
  if (value == "metal") {
    return BackendKind::Metal;
  }
  ok = false;
  return default_backend();
}

}  // namespace ab
