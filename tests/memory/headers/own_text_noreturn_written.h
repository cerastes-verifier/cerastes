#ifndef OWN_TEXT_NORETURN_WRITTEN_H
#define OWN_TEXT_NORETURN_WRITTEN_H
#include <cerastes.h>

_Noreturn void stop_with(int code)
    CERASTES_REQUIRES(code == 1);
#endif
