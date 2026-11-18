#include "GameHooks.hpp"

#if defined(__GNUC__) || defined(__clang__)
#define RUINS_WEAK __attribute__((weak))
#else
#define RUINS_WEAK
#endif

RUINS_WEAK void onGameStarted(Scene &) {}
RUINS_WEAK void onGameUpdated(Scene &, float) {}
