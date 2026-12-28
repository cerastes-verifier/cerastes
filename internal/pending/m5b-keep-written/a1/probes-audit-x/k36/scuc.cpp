constexpr signed char s3[] = {-1, 2}; constexpr unsigned char u3[] = {1, 2};
template <int N> struct V;
constexpr int value = __builtin_memcmp(s3, u3, 2);
V<value> show;
