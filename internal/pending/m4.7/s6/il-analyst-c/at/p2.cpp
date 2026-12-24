void use(int *);
void take(int &);
void take_c(char &);
template <int &R> void t_amp() { use(&R); }
template <int &R> void t_pass() { take(R); }
template <auto &R> void t_auto() { R = 1; }
template <int &R> int *t_ret() { return &R; }
template <int &R> struct H { static int *get() { return &R; } };
void targ_amp() { static int s_targ_amp; t_amp<s_targ_amp>(); }
void targ_pass() { static int s_targ_pass; t_pass<s_targ_pass>(); }
void targ_auto() { static int s_targ_auto; t_auto<s_targ_auto>(); }
int *targ_ret() { static int s_targ_ret; return t_ret<s_targ_ret>(); }
int *targ_class() { static int s_targ_cls; return H<s_targ_cls>::get(); }
void reinterp_pass() { static int s_re_pass; take_c(reinterpret_cast<char &>(s_re_pass)); }
void throw_ref(bool c) { static int s_throw_ref; int &r = c ? s_throw_ref : throw 1; r = 1; }
void throw_amp(bool c) { static int s_throw_amp; use(&(c ? s_throw_amp : throw 1)); }
void paren_agg() { static int s_paggr; struct R { int &r; }; R x(s_paggr); x.r = 1; }
int &local_ret() { static int s_lret; struct L { static int &g() { return s_lret; } }; return L::g(); }
void decl_auto() { static int s_dauto; decltype(auto) x = (s_dauto); x = 1; }
void if_init() { static int s_ifinit; if (int &r = s_ifinit; true) { r = 1; } }
void launder_() { static int s_launder; use(__builtin_launder(&s_launder)); }
void const_cast_() { static const int s_ccast = 0; int &r = const_cast<int &>(s_ccast); (void)r; }
