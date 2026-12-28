struct Len { unsigned long long v; };
constexpr Len operator""_m(unsigned long long v) { return {v}; }
constexpr unsigned long long operator""_raw(const char *s) { return s[0]; }
int f()
{
    Len a = 12_m;
    auto b = 34_raw;
    return (int)a.v + (int)b;
}
