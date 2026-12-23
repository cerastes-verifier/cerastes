template<class T> struct S { [[edg::r_pre([] { enum class E : T; return sizeof(E) == sizeof(T); }())]] void a(), b(); };
int u() { S<int> s; s.b(); return 0; }
