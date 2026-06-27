#include "ab/backend_hooks.hpp"

#include "ab/config.hpp"

namespace ab {

BackendInfo metal_backend_info() {
#if defined(AB_ENABLE_METAL) && AB_ENABLE_METAL
  return {BackendKind::Metal, backend_name(BackendKind::Metal), true};
#else
  return {BackendKind::Metal, backend_name(BackendKind::Metal), false};
#endif
}

}  // namespace ab
