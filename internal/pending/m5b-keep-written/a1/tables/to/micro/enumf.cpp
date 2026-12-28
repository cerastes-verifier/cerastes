constexpr int kk = 3;
enum E {
  A = 1,
  B = A,
  C = (B),
  D = 'x',
  F = kk,
  G = -1,
  H,
  I = 1U,
  J = (7),
  K
};
int f() { return A + B + C + D + F + G + H + I + J + K; }
enum class X : char { P = 'y', Q };
