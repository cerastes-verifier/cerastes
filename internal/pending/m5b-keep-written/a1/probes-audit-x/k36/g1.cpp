template <int...> struct V;
V<__builtin_memcmp("ab\xff", "ab\x01", 3), __builtin_memcmp("ab\x01", "ab\xff", 3), __builtin_memcmp("abcdefgh\xff", "abcdefgh\x01", 9),
  __builtin_strcmp("ab\xff", "ab\x01"), __builtin_strcmp("ab", "ab\xff"), __builtin_strncmp("ab\xff", "ab\x01", 3), __builtin_strncmp("ab\xff", "ab\x01", 9),
  __builtin_strncmp("z", "a", 1), __builtin_strncmp("az", "aa", 2), __builtin_strcmp("z", "a"), __builtin_strcmp("z", "")> v;
