struct S { int a; }; enum E { E0, E1 };
_Static_assert(__builtin_types_compatible_p(int (), int (int *, ...)), "no");
