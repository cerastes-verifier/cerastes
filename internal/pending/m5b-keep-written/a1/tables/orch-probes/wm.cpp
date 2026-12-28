constexpr wchar_t a[] = {-1, 0}, b[] = {1, 0};
static_assert(__builtin_wmemcmp(a, b, 1) < 0, "wmemcmp");
static_assert(__builtin_wcscmp(a, b) < 0, "wcscmp");
static_assert(__builtin_wcsncmp(a, b, 1) < 0, "wcsncmp");
