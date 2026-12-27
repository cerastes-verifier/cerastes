constexpr int lt = __builtin_memcmp("a", "z", 1);
constexpr int gt = __builtin_memcmp("\x80", "\x01", 1);
static_assert(lt == -1, "lt");
static_assert(gt == 1, "gt");
int f() { return lt + gt; }
