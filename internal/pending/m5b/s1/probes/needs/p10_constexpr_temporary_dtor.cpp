// LOOK (--il_display, --cerastes_walk, pin vs merged): cec8742746: a braced temporary of a class with a constexpr constructor and a non-trivial destructor was a constant (destructor lost) and is now a dynamic init with a destructor: verify must refuse (or see) it at both ends.
int g_count;
struct A { constexpr A() : i(1) {} ~A() { ++g_count; } int i; };
void take(A);
void f() { take({}); }
