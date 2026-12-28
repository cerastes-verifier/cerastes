int f() { static constexpr int s = 3; enum { L = s * 8 }; int a[L + 1]; return (int)sizeof(a); }
