#include <cerastes.h>
int a(int n) [[cerastes::requires([] { struct L { bool b = true; }; return L().b; }())]];
int b(int n) [[cerastes::requires([] { enum E : int { k }; return sizeof(E) == 4; }())]];
int c(int n) [[cerastes::requires([] { static_assert(sizeof(int) == 4); return true; }())]];
int d(int n) [[cerastes::requires([] { using T = int; return sizeof(T) == 4; }())]];
int e(int n) [[cerastes::requires([] { return true; }())]];
