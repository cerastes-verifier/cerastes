#define P(a,b) a##b
#define STR(x) #x
#define SPL 6\
1
#define CAT(a) a
int a = __INT_MAX__;
int b = CMD;
int c = P(3,4);
const char *d = STR(hello);
const char *e = __FILE__;
int f = SPL;
int g = __COUNTER__;
const char *h = R"x(a
b)x";
const char *i = u8"q" ;
int j = CAT(CAT(CAT(62)));
template<int N = 63> struct T { static const int v = N; };
struct S { friend int fr(S) { return 64; } int mf() { return 65; } };
void u() { auto l = [] { return 66; }; int k = sizeof(int[67]); static_assert(68 == 68); }
struct U { U(int); }; void v() { U (x)(69); int(y)(70); }
