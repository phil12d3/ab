#pragma once

#include "ab/backend.hpp"
#include "ab/config.hpp"

namespace ab {

BackendInfo cpu_backend_info();

#if defined(AB_ENABLE_CUDA) && AB_ENABLE_CUDA
BackendInfo cuda_backend_info();
#endif

#if defined(AB_ENABLE_METAL) && AB_ENABLE_METAL
BackendInfo metal_backend_info();
#endif

}  // namespace ab
