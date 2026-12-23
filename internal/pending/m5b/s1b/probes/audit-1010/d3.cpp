#include <cerastes.h>
struct pt { int x; };
int g;
int touch_i(pt *p);
template<class T> int tw(T *p) { return touch_i(p); }
int f1() { pt a{1}; int r = tw(&a); CERASTES_CHECK(a.x == 1); return r; }
int f2() { pt a{1}; auto l = [&a]() { return touch_i(&a); }; return 0; }
int f3() { pt a{1}; int r = (0, touch_i)(&a); CERASTES_CHECK(a.x == 1); return r; }
int f4() { pt a{1}; int (*fp)(pt *) = touch_i; int r = fp(&a); CERASTES_CHECK(a.x == 1); return r; }
int f5() { pt a{1}; int &&r = touch_i(&a); CERASTES_CHECK(a.x == 1); return r; }
inline int f6(pt *p = nullptr, int v = touch_i(nullptr)) { return v; }
int f7() { return f6(); }
int f8() { pt a{1}; int r = noexcept(touch_i(&a)) ? 1 : touch_i(&a); CERASTES_CHECK(a.x == 1); return r; }
