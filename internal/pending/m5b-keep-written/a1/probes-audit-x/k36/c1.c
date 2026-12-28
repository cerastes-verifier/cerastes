_Static_assert(__builtin_memcmp("a", "z", 1) == -1, "lt");
_Static_assert(__builtin_memcmp("\x80", "\x01", 1) == 1, "hi");
_Static_assert(__builtin_memcmp("abc", "abd", 2) == 0, "pre");
enum { E = __builtin_memcmp("z", "a", 1) }; _Static_assert(E == 1, "enum");
_Static_assert(__builtin_strncmp("ab\xff", "ab\x01", 3) == 1, "strncmp hi");
int a[__builtin_memcmp("z", "a", 1)]; _Static_assert(sizeof a == 4, "bound");
