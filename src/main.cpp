#include "Application.hpp"

#include <cstdlib>

int main() {
  Application application;

  if (!application.initialize()) {
    return EXIT_FAILURE;
  }

  application.run();
  return EXIT_SUCCESS;
}

