#include "ab/backend_hooks.hpp"

namespace ab {

BackendInfo cpu_backend_info() {
  return {BackendKind::Cpu, backend_name(BackendKind::Cpu), true};
}

}  // namespace ab
