#ifdef KEEP
#define ANN(e) [[zz::q(e)]]
#else
#define ANN(e)
#endif
#define ID(x) x
#define F(p) _Pragma("pack(1)") F(p)
ID(void F ANN(1) (int x);)
struct S { char c; int i; };
_Static_assert(sizeof(struct S) == EXPECT, "size");
