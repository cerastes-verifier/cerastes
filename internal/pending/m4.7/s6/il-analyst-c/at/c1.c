#include <stddef.h>
#define ADDR(x) (&(x))
struct P { int *p; };
void use(int *);
void usev(void *);
int plain(void) { static int s_plain; s_plain = 1; s_plain++; s_plain += 2; --s_plain; return s_plain; }
int *amp(void) { static int s_amp; return &s_amp; }
int star_amp(void) { static int s_star_amp; return *&s_star_amp; }
int **ptr_amp(void) { static int *s_ptr_amp; return &s_ptr_amp; }
int *ptr_deref(void) { static int *s_ptr_deref; return &*s_ptr_deref; }
int *amp_star_amp(void) { static int s_amp_star_amp; return &*&s_amp_star_amp; }
unsigned long size_of(void) { static int s_sizeof; return sizeof(&s_sizeof) + sizeof &s_sizeof; }
void type_of(void) { static int s_typeof; typeof(&s_typeof) p = 0; (void)p; }
int *macro(void) { static int s_macro; return ADDR(s_macro); }
int *static_init(void) { static int s_static_init; static int *s_static_holder = &s_static_init; return s_static_holder; }
int cmp_null(void) { static int s_cmp_null; if (&s_cmp_null == NULL) { return 1; } return 0; }
int cmp_self(void) { static int s_cmp_self; return &s_cmp_self == &s_cmp_self; }
long pdiff(void) { static int s_pdiff; return &s_pdiff - &s_pdiff; }
int truth(void) { static int s_truth; if (&s_truth) { return 1; } return 0; }
int not_addr(void) { static int s_not; return !&s_not; }
int *cond(int c) { static int s_cond_a; static int s_cond_b; return c ? &s_cond_a : &s_cond_b; }
int *dead(void) { static int s_dead; int *p = 0; if (0) { p = &s_dead; } return p; }
int short_circuit(void) { static int s_and; return 0 && (use(&s_and), 1); }
int *generic_(void) { static int s_generic; return &_Generic(0, int: s_generic, default: s_generic); }
int *choose(void) { static int s_choose; return &__builtin_choose_expr(1, s_choose, s_choose); }
int *complit(void) { static int s_complit; return ((int *[]){&s_complit})[0]; }
void mem_cpy(void) { static int s_memcpy; int v = 1; __builtin_memcpy(&s_memcpy, &v, sizeof v); }
void mem_set(void) { static int s_memset; __builtin_memset(&s_memset, 0, sizeof s_memset); }
unsigned long obj_size(void) { static int s_objsize; return __builtin_object_size(&s_objsize, 0); }
int const_p(void) { static int s_constp; return __builtin_constant_p(&s_constp); }
char *cast_char(void) { static int s_cast_char; return (char *)&s_cast_char; }
long cast_int(void) { static int s_cast_int; return (long)&s_cast_int; }
void arg(void) { static int s_arg; use(&s_arg); }
int *comma(void) { static int s_comma; return (0, &s_comma); }
void designated(void) { static int s_designated; struct P v = { .p = &s_designated }; use(v.p); }
int stmt_expr(void) { static int s_stmt_value; return ({ s_stmt_value; }); }
int *stmt_expr_addr(void) { static int s_stmt_addr; return ({ &s_stmt_addr; }); }
void vla_type(void) { static int s_vlatype; int a[sizeof(&s_vlatype)]; (void)a; }
void init_auto_list(void) { static int s_list; int *a[2] = {&s_list, 0}; use(a[0]); }
void switchit(int c) { static int s_switch; switch (c) { case 0: use(&s_switch); break; default: s_switch = c; } }
