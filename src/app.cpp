#include "ab/app.hpp"

#include "ab/backend.hpp"
#include "ab/config.hpp"

#if defined(AB_HAVE_SDL2) && AB_HAVE_SDL2
#include <SDL.h>
#endif

#include <string>

namespace ab {

std::string build_report() {
  std::string report;

#if defined(AB_PLATFORM_APPLE) && AB_PLATFORM_APPLE
  const char* platform = "apple";
#elif defined(AB_PLATFORM_WINDOWS) && AB_PLATFORM_WINDOWS
  const char* platform = "windows";
#elif defined(AB_PLATFORM_LINUX) && AB_PLATFORM_LINUX
  const char* platform = "linux";
#else
  const char* platform = "unknown";
#endif

  report += "ab_cpp_project\n";
  report += "platform: ";
  report += platform;
  report += "\nbackends:";
  for (const auto& backend : backend_inventory()) {
    report += "\n  - ";
    report += std::string{backend.name};
    report += backend.available ? " (available)" : " (disabled)";
  }

  report += "\ndefault backend: ";
  report += std::string{backend_name(default_backend())};

#if defined(AB_HAVE_SDL2) && AB_HAVE_SDL2
  SDL_version version{};
  SDL_GetVersion(&version);
  report += "\nsdl2: ";
  report += std::to_string(version.major);
  report += '.';
  report += std::to_string(version.minor);
  report += '.';
  report += std::to_string(version.patch);
#else
  report += "\nsdl2: unavailable";
#endif

#if defined(AB_HAVE_SDL2_IMAGE) && AB_HAVE_SDL2_IMAGE
  report += "\nsdl2_image: available";
#else
  report += "\nsdl2_image: unavailable";
#endif

#if defined(AB_HAVE_SDL2_TTF) && AB_HAVE_SDL2_TTF
  report += "\nsdl2_ttf: available";
#else
  report += "\nsdl2_ttf: unavailable";
#endif

#if defined(AB_HAVE_DIRECTXMATH) && AB_HAVE_DIRECTXMATH
  report += "\ndirectxmath: available";
#endif

#if defined(AB_HAVE_X11) && AB_HAVE_X11
  report += "\nx11: available";
#endif

  return report;
}

}  // namespace ab
