#include "ab/backend_hooks.hpp"

#include "ab/config.hpp"

namespace ab {

BackendInfo cuda_backend_info() {
#if defined(AB_ENABLE_CUDA) && AB_ENABLE_CUDA
  return {BackendKind::Cuda, backend_name(BackendKind::Cuda), true};
#else
  return {BackendKind::Cuda, backend_name(BackendKind::Cuda), false};
#endif
}

}  // namespace ab
