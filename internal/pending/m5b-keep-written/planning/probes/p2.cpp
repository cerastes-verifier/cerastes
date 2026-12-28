struct P { int x; int y; };
enum E { A = 1, B, C = B + 1 };
#define SIXTEEN (16)
#define ONE 1
int g(P p);
int f(int n)
{
  int z {};
  int z2 = int();
  int z3 = {};
  P p = {7};
  P q {};
  constexpr P r {};
  constexpr int ca[3] = {4};
  long l = 3;
  char c = 65;
  int neg = -1;
  int par = (5);
  int plus = +6;
  int cast = (int)8;
  unsigned u = 9u;
  bool t = true;
  int sel = n > 0 ? 11 : 12;
  constexpr int cs = true ? 13 : 14;
  int m[SIXTEEN];
  int k = ONE;
  int e = B;
  char s[] = "ab";
  int *np = nullptr;
  double d = 1;
  return z + z2 + z3 + p.y + q.x + r.x + ca[1] + (int)l + c + neg + par + plus + cast + (int)u + t + sel + cs + (int)sizeof(m) + k + e + s[0] + (np == nullptr) + (int)d + g(P{21, 22}) + g({});
}
int main() { }
