#include <TargetConditionals.h>
#if !TARGET_OS_MAC || !TARGET_OS_OSX || TARGET_OS_IPHONE || TARGET_OS_SIMULATOR || TARGET_OS_LINUX || TARGET_OS_WINDOWS
#error differs
#endif
#if !TARGET_CPU_ARM64 || TARGET_CPU_X86_64 || !TARGET_RT_LITTLE_ENDIAN || !TARGET_RT_64_BIT || !TARGET_RT_MAC_MACHO
#error differs2
#endif
int main(void) { return 0; }
