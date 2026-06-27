#include "ab/app.hpp"
#include "ab/backend.hpp"

#include <iostream>
#include <string>
#include <string_view>

namespace {

void print_usage(const char* argv0) {
  std::cout << "Usage: " << argv0 << " [--backend=cpu|cuda|metal]\n";
}

std::string_view extract_backend_arg(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    std::string_view arg{argv[i]};
    constexpr std::string_view kPrefix = "--backend=";
    if (arg.rfind(kPrefix, 0) == 0) {
      return arg.substr(kPrefix.size());
    }
  }
  return {};
}

}  // namespace

int main(int argc, char** argv) {
  if (argc > 1 && std::string_view{argv[1]} == "--help") {
    print_usage(argv[0]);
    return 0;
  }

  const auto requested_backend = extract_backend_arg(argc, argv);
  bool parse_ok = true;
  const auto selected_backend = requested_backend.empty()
      ? ab::default_backend()
      : ab::parse_backend(requested_backend, parse_ok);

  if (!parse_ok) {
    std::cerr << "Unknown backend: " << requested_backend << '\n';
    print_usage(argv[0]);
    return 1;
  }

  if (!ab::backend_available(selected_backend)) {
    std::cerr << "Backend not available in this build: "
              << ab::backend_name(selected_backend) << '\n';
    return 1;
  }

  std::cout << ab::build_report() << '\n';
  std::cout << "selected backend: " << ab::backend_name(selected_backend) << '\n';

  return 0;
}
