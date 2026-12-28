constexpr int dy() { int r = 0; const char* p[] = {"\x80", "a", "b"}; for (auto x : p) for (auto y : p) r = r * 3 + __builtin_memcmp(x, y, 1) + 1; return r; }
template <int N> struct V;
constexpr int value = dy();
V<value> show;
