#include <stdlib.h>
static_assert(__MAC_OS_X_VERSION_MIN_REQUIRED == 140000, "min");
static_assert(__MAC_OS_X_VERSION_MAX_ALLOWED == 270200, "max");
static_assert(__ENVIRONMENT_OS_VERSION_MIN_REQUIRED__ == 140000, "env");
static_assert(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__ == 140000, "envmac");
int main(void) { return 0; }
