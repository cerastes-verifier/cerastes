void take(int &);
void take_c(const int &);
void take_r(int &&);
void take2(int, int &);
void use(int *);
enum E { E0 };
E &operator++(E &);
void ref(void) { static int s_ref; int &r = s_ref; r = 1; }
void cref(void) { static int s_cref; const int &r = s_cref; (void)r; }
void xref(void) { static int s_xref; int &&r = static_cast<int &&>(s_xref); r = 1; }
void fwd(void) { static int s_fwd; auto &&r = s_fwd; r = 1; }
void braced(void) { static int s_braced; const int &r{s_braced}; (void)r; }
int &ret_ref() { static int s_retref; return s_retref; }
const int &ret_cref() { static int s_retcref; return s_retcref; }
decltype(auto) ret_auto() { static int s_retauto; return (s_retauto); }
void p_ref() { static int s_pref; take(s_pref); }
void p_cref() { static int s_pcref; take_c(s_pcref); }
void p_rref() { static int s_prref; take_r(static_cast<int &&>(s_prref)); }
int *addressof_() { static int s_addressof; return __builtin_addressof(s_addressof); }
int *lam_body() { static int s_lam_body; auto l = [] { return &s_lam_body; }; return l(); }
void lam_retref() { static int s_lam_ret; auto l = []() -> int & { return s_lam_ret; }; l() = 1; }
void lam_init_ref() { static int s_lam_iref; auto l = [&r = s_lam_iref] { r = 1; }; l(); }
void lam_init_ptr() { static int s_lam_iptr; auto l = [p = &s_lam_iptr] { *p = 1; }; l(); }
void lam_init_val() { static int s_lam_ival; auto l = [v = s_lam_ival] { return v; }; l(); }
void lam_default_ref() { static int s_lam_dref; auto l = [&] { s_lam_dref = 1; }; l(); }
void lam_nested() { static int s_lam_nest; auto l = [] { auto m = [] { return &s_lam_nest; }; return m(); }; l(); }
void gen_lam() { static int s_gen; auto l = [](auto) { return &s_gen; }; l(1); }
void gen_lam_unused() { static int s_gen_unused; auto l = [](auto) { return &s_gen_unused; }; (void)l; }
void gen_lam_dep() { static int s_gen_dep; auto l = [](auto v) { take2(v, s_gen_dep); }; l(1); }
int *local_class() { static int s_lclass; struct L { static int *g() { return &s_lclass; } }; return L::g(); }
void member_ref() { static int s_mref; struct R { int &r; }; R x{s_mref}; x.r = 1; }
void ctor_ref() { static int s_ctor; struct R { int &r; R() : r(s_ctor) {} }; R x; x.r = 1; }
void dmi() { static int s_dmi; struct R { int &r = s_dmi; }; R x; x.r = 1; }
template <int &R> void tref() { R = 1; }
template <int *P> void tptr() { *P = 1; }
void targ_ref() { static int s_targ_ref; tref<s_targ_ref>(); }
void targ_ptr() { static int s_targ_ptr; tptr<&s_targ_ptr>(); }
template <class T> int *tfn() { static T s_tfn; return &s_tfn; }
int *use_tfn() { return tfn<int>(); }
template <class T> void tdep(T v) { static int s_tdep; take2(v, s_tdep); }
void use_tdep() { tdep(1); }
template <class T> int *tif() { static int s_tif; if constexpr (sizeof(T) > 1) { return &s_tif; } return nullptr; }
int *use_tif() { return tif<int>(); }
void take_t(int &);
void take_t(long);
template <class T> void tover(T) { static T s_tover; take_t(s_tover); }
void use_tover() { tover(1); }
void constexpr_ptr() { static int s_cxp; constexpr int *p = &s_cxp; *p = 1; }
void constinit_ptr() { static int s_cip; static constinit int *q = &s_cip; *q = 1; }
void static_ref() { static int s_sref; static int &r = s_sref; r = 1; }
void sassert() { static int s_sassert; static_assert(&s_sassert != nullptr); }
void dtype() { static int s_dtype; decltype(&s_dtype) p = nullptr; bool b = noexcept(&s_dtype); (void)p; (void)b; }
void cstyle_ref() { static int s_cstyle; int &r = (int &)s_cstyle; r = 1; }
void scast_amp() { static int s_scast; int *p = &static_cast<int &>(s_scast); *p = 1; }
void reinterp() { static int s_reinterp; reinterpret_cast<char &>(s_reinterp) = 0; }
void reinterp_amp() { static int s_reinterp_a; char *p = &reinterpret_cast<char &>(s_reinterp_a); *p = 0; }
void comma_ref() { static int s_comma_ref; int &r = (0, s_comma_ref); r = 1; }
void comma_amp() { static int s_comma_amp; use(&(0, s_comma_amp)); }
void cond_ref(bool c) { static int s_cra; static int s_crb; int &r = c ? s_cra : s_crb; r = 1; }
void cond_amp(bool c) { static int s_caa; static int s_cab; use(&(c ? s_caa : s_cab)); }
void assign_ref() { static int s_asg_ref; int &r = (s_asg_ref = 1); r = 2; }
void assign_amp() { static int s_asg_amp; use(&(s_asg_amp = 1)); }
void comp_amp() { static int s_comp_amp; use(&(s_comp_amp += 1)); }
void preinc_amp() { static int s_preinc; use(&++s_preinc); }
void preinc_ref() { static int s_preinc_r; int &r = ++s_preinc_r; r = 1; }
void enum_over() { static E s_enum; ++s_enum; }
void newarg() { static int s_newarg; int **p = new int *(&s_newarg); delete p; }
struct W { int *p; };
void agg() { static int s_agg; W w{&s_agg}; use(w.p); }
int req() { static int s_req; return requires { &s_req; }; }
void paren_amp() { static int s_paren; use(&((s_paren))); }
void ext_amp() { static int s_ext; use(__extension__ &(__extension__ s_ext)); }
