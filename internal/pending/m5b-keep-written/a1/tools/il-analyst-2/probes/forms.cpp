const int N = 0;
constexpr int CN = 0;
enum { E0 = 0, E1 };
enum En { A = 0 };
constexpr int f0() { return 0; }
constexpr int fid(int p) { return p; }
constexpr int fasg() { int x = 1; return (x = 0); }
constexpr int fcomp() { int x = 1; x -= 1; return x; }
constexpr int arr[2] = {0, 0};
struct S { int m; };
constexpr S cs{0};
struct D { int m = 0; };
void def(int p = 0);
template<int V> int tp() { int r = V; return r; }
template<class... T> int fold1(T... a) { int r1 = (... + a); int r2 = (a + ...); int r3 = (a && ...); int r4 = (... , a); return r1+r2+r3+r4; }
void t() {
  int v_name = N;
  int v_cname = CN;
  int v_enum = E0;
  int v_enumimpl = E1;
  En v_enumfull = A;
  int v_paren = (0);
  int v_cast = (int)0;
  int v_fcast = int(0);
  int v_bcast = int{0};
  int v_tcomp = (int){0};
  int v_static = static_cast<int>(0);
  int v_bit = __builtin_bit_cast(int, 0u);
  int v_plus = +0;
  int v_minus = -0;
  int v_compl = ~0;
  int v_not = !0;
  int v_real = __real 0;
  int v_imag = __imag 0;
  int v_ext = __extension__ 0;
  int v_comma = (1, 0);
  int v_and = 0 && 0;
  int v_or = 0 || 0;
  int v_q = 1 ? 0 : 1;
  int v_qf = 0 ? 1 : 0;
  int v_elvis = 0 ?: 0;
  int v_qc = N ? 1 : 0;
  int v_stmt = ({ 0; });
  int v_expect = __builtin_expect(0, 0);
  int v_abs = __builtin_abs(0);
  int v_labs = __builtin_labs(0);
  double v_fabs = __builtin_fabs(0.0);
  double v_ceil = __builtin_ceil(0.0);
  double v_copysign = __builtin_copysign(0.0, 1.0);
  int v_strlen = __builtin_strlen("");
  int v_cp = __builtin_constant_p(0);
  int v_f0 = f0();
  int v_fid = fid(0);
  int v_fasg = fasg();
  int v_fcomp = fcomp();
  int v_arr = arr[0];
  char v_str = "\0"[0];
  int v_mem = cs.m;
  int v_memtmp = S{0}.m;
  int v_size = sizeof(int);
  int v_noexc = noexcept(0);
  int v_align = alignof(int);
  int v_requires = requires { 0; };
  int v_offset = __builtin_offsetof(S, m);
  D d;
  def();
  tp<0>();
  fold1(0);
  int v_lambdacap = [x = 0]{ return x; }();
  int* v_addr = &*&v_name;
}
