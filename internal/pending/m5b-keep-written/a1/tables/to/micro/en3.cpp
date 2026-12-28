enum F : unsigned { A = 1, B = 5U };
enum class G : unsigned char { R = 1 };
enum H : int { C = 4 };
enum class J { K = 7 };
int f() { return A + B + (int)G::R + C + (int)J::K; }
