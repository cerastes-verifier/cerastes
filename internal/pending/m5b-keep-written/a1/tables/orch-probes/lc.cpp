int g() { constexpr int k = 3; enum { L = [k] { return k * 2; }() }; return L; }
