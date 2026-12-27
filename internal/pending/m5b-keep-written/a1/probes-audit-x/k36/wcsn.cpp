constexpr wchar_t w9[] = {(wchar_t)0x80000000, 0}, wa[] = {0x7fffffff, 0};
template <int N> struct V;
constexpr int value = __builtin_wcsncmp(w9, wa, 1);
V<value> show;
