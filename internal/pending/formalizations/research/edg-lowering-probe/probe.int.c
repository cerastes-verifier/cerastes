/* Translated by the Edison Design Group C++/C front end (version 7.0) */
/* Sun Dec 27 15:54:11 2026 */
extern int __EDGCPFE__7_0;
void *memcpy(void *,const void *,unsigned long);
void *memset(void *,int,unsigned long);

# 1 "/tmp/claude-1000/s/447095848154/scratchpad/lower/probe.cpp"
struct __C1; struct __C2; struct __C3; struct __EDG_type_info; struct __class_type_info; struct __si_class_type_info; struct __C5; struct __C6; union __C7; struct __C8; struct Shape;



struct Sq;




struct Box; struct __C1 { unsigned short handle; unsigned long elem_size; long elem_count;}; struct __C2 { void (*dtor)(); unsigned short handle; unsigned short next; unsigned char flags;char __dummy[3];}; struct __C3 { struct __C2 *regions; void **obj_table; struct __C1 *array_table; unsigned short
# 10
 saved_region_number;char __dummy[6];}; struct __EDG_type_info { const long *__vptr; const char *__name;}; struct __class_type_info { struct __EDG_type_info base;}; struct __si_class_type_info { struct __class_type_info base; const struct __class_type_info *base_type;}; struct __C6 { long 
# 10
setjmp_buffer[25]; struct __C5 *catch_entries; void *rtinfo; unsigned short region_number;char __dummy[6];}; union __C7 { struct __C6 try_block; struct __C3 function; struct __C5 *throw_spec;}; struct __C8 { struct __C8 *next; unsigned char kind; union __C7 variant;};
# 1
struct Shape { const long *__vptr;};



struct Sq { struct Shape __b_5Shape;
int s;char __dummy[4];};



struct Box {
int v;}; extern void *_Znwm(unsigned long); extern __attribute__((__nothrow__)) void _ZdlPvm(void *, unsigned long);



static const int *_ZN26_INTERNAL_9_probe_cpp_main4pickERK3Box(const struct Box *b);
extern int main(void); extern void __cxa_pure_virtual(void);
# 3
extern  __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeD1Ev */ void _ZN5ShapeD1Ev(struct Shape *const); extern  __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeD0Ev */ void _ZN5ShapeD0Ev(struct Shape *const); extern  __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeD2Ev */ void 
# 3
_ZN5ShapeD2Ev(struct Shape *const);
# 1
extern  __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeC1Ev */ __attribute__((__nothrow__)) void _ZN5ShapeC1Ev(struct Shape *const); extern  __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeC2Ev */ void _ZN5ShapeC2Ev(struct Shape *const);
# 7
extern  __attribute__((__weak__)) /* COMDAT group: _ZN2SqC1Ei */ void _ZN2SqC1Ei(struct Sq *const, int s_); extern  __attribute__((__weak__)) /* COMDAT group: _ZN2SqC2Ei */ void _ZN2SqC2Ei(struct Sq *const, int);
extern  __attribute__((__weak__)) /* COMDAT group: _ZNK2Sq4areaEv */ int _ZNK2Sq4areaEv(const struct Sq *const);
# 5
extern  __attribute__((__weak__)) /* COMDAT group: _ZN2SqD1Ev */ __attribute__((__nothrow__)) void _ZN2SqD1Ev(struct Sq *const); extern  __attribute__((__weak__)) /* COMDAT group: _ZN2SqD0Ev */ void _ZN2SqD0Ev(struct Sq *const); extern  __attribute__((__weak__)) /* COMDAT group: _ZN2SqD2Ev */ void 
# 5
_ZN2SqD2Ev(struct Sq *const);
# 13
extern  __attribute__((__weak__)) /* COMDAT group: _ZN3BoxD1Ev */ void _ZN3BoxD1Ev(struct Box *const); extern  __attribute__((__weak__)) /* COMDAT group: _ZN3BoxD2Ev */ void _ZN3BoxD2Ev(struct Box *const); extern  __attribute__((__weak__)) /* COMDAT group: _ZTV5Shape */ const long _ZTV5Shape[5]; 
# 13
extern struct __C8 *__curr_eh_stack_entry; extern  __attribute__((__weak__)) /* COMDAT group: _ZTV2Sq */ const long _ZTV2Sq[5]; extern unsigned short __eh_curr_region; extern  __attribute__((__weak__)) /* COMDAT group: _ZTI5Shape */ const struct __class_type_info _ZTI5Shape; extern 
# 13
 __attribute__((__weak__)) /* COMDAT group: _ZTI2Sq */ const struct __si_class_type_info _ZTI2Sq; extern const long _ZTVN10__cxxabiv117__class_type_infoE[]; extern  __attribute__((__weak__)) /* COMDAT group: _ZTS5Shape */ const char _ZTS5Shape[7]; extern const long 
# 13
_ZTVN10__cxxabiv120__si_class_type_infoE[]; extern  __attribute__((__weak__)) /* COMDAT group: _ZTS2Sq */ const char _ZTS2Sq[4];  __attribute__((__weak__)) /* COMDAT group: _ZTV5Shape */ const long _ZTV5Shape[5] = {0L,((long)(&_ZTI5Shape)),((long)__cxa_pure_virtual),((long)_ZN5ShapeD1Ev),((long)
# 13
_ZN5ShapeD0Ev)};  __attribute__((__weak__)) /* COMDAT group: _ZTV2Sq */ const long _ZTV2Sq[5] = {0L,((long)(&_ZTI2Sq)),((long)_ZNK2Sq4areaEv),((long)_ZN2SqD1Ev),((long)_ZN2SqD0Ev)};  __attribute__((__weak__)) /* COMDAT group: _ZTI5Shape */ const struct __class_type_info _ZTI5Shape = {{(
# 13
_ZTVN10__cxxabiv117__class_type_infoE + 2),_ZTS5Shape}};  __attribute__((__weak__)) /* COMDAT group: _ZTI2Sq */ const struct __si_class_type_info _ZTI2Sq = {{{(_ZTVN10__cxxabiv120__si_class_type_infoE + 2),_ZTS2Sq}},(&_ZTI5Shape)};  __attribute__((__weak__)) /* COMDAT group: _ZTS5Shape */ const char
# 13
 _ZTS5Shape[7] = "5Shape";  __attribute__((__weak__)) /* COMDAT group: _ZTS2Sq */ const char _ZTS2Sq[4] = "2Sq";

static const int *_ZN26_INTERNAL_9_probe_cpp_main4pickERK3Box( const struct Box *__15_35_b) { return &(__15_35_b->v); }
int main(void) { static struct __C1 __T110269592261632[1] = {{((unsigned short)1U),16UL,0L}}; static struct __C2 __T110269592261312[3] = {{((void (*)())(&_ZdlPvm)),((unsigned short)0U),((unsigned short)65535U),((unsigned char)14U)},{((void (*)())0),((unsigned short)0U),((unsigned short)65535U),((
# 16
unsigned char)0U)},{((void (*)())(&_ZN3BoxD1Ev)),((unsigned short)2U),((unsigned short)65535U),((unsigned char)0U)}}; auto int __T110269591270248; auto void *__T110269591270560[3]; auto unsigned long __T110269591270872; auto struct Sq *__T110269591271184; auto struct Box __T110269591269936; auto int
# 16
 __T110269591271496; auto struct __C8 __T110269591271808;
auto struct Shape *__17_12_p;
auto int __18_9_a;

auto const int *__20_16_r;
# 16
(__T110269591271808.next) = __curr_eh_stack_entry; __curr_eh_stack_entry = (&__T110269591271808); (__T110269591271808.kind) = ((unsigned char)1U); (((__T110269591271808.variant).function).regions) = (__T110269592261312); (((__T110269591271808.variant).function).obj_table) = (__T110269591270560); (((
# 16
__T110269591271808.variant).function).array_table) = (__T110269592261632); (((__T110269591271808.variant).function).saved_region_number) = __eh_curr_region; __eh_curr_region = ((unsigned short)65535U); { __T110269591270248 = 0; ((__T110269591270560)[0UL]) = ((void *)(&__T110269591270248));
__17_12_p = (&(((struct Sq *)((__T110269591270872 = 16UL) , ((__T110269591271184 = ((struct Sq *)(_Znwm(__T110269591270872)))) , ((((((__T110269591270248 = 1) , (((__T110269591270560)[1UL]) = ((void *)__T110269591271184))) , (__eh_curr_region = ((unsigned short)0U))) , (_ZN2SqC1Ei(__T110269591271184
# 17
, 3))) , (__T110269591270248 = 0)) , __T110269591271184))))->__b_5Shape)); __eh_curr_region = ((unsigned short)65535U); }
__18_9_a = ((*((int (**)(const struct Shape *const))((((const struct Shape *)__17_12_p)->__vptr) + 0)))(((const struct Shape *)__17_12_p)));
(__17_12_p) ? ((*((void (**)(struct Shape *const))((__17_12_p->__vptr) + 2)))(__17_12_p)) : ((void)0); {
__20_16_r = (_ZN26_INTERNAL_9_probe_cpp_main4pickERK3Box((((void)((__T110269591269936.v) = 7)) , ((((__T110269591270560)[2UL]) = ((void *)(&__T110269591269936))) , ((__eh_curr_region = ((unsigned short)2U)) , (((const struct Box *)&__T110269591269936))))))); __eh_curr_region = ((unsigned short)65535U
# 20
); _ZN3BoxD1Ev((&__T110269591269936)); } {
__T110269591271496 = (__18_9_a + (*__20_16_r)); { __eh_curr_region = (((__T110269591271808.variant).function).saved_region_number); __curr_eh_stack_entry = (__T110269591271808.next); return __T110269591271496; } }
}__asm__(".align 2");
# 3
 __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeD1Ev */ void _ZN5ShapeD1Ev( struct Shape *const this) { auto struct __C8 __T110269591264136;  (__T110269591264136.next) = __curr_eh_stack_entry; __curr_eh_stack_entry = (&__T110269591264136); (__T110269591264136.kind) = ((unsigned char)6U); (this
# 3
->__vptr) = (_ZTV5Shape + 2); { __curr_eh_stack_entry = (__T110269591264136.next);  } }__asm__(".align 2");
 __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeD0Ev */ void _ZN5ShapeD0Ev( struct Shape *const this) { auto struct __C8 __T110269591264136;  (void)((((((__T110269591264136.next) = __curr_eh_stack_entry) , (__curr_eh_stack_entry = (&__T110269591264136))) , ((__T110269591264136.kind) = ((
# 4
unsigned char)6U))) , ((this->__vptr) = (_ZTV5Shape + 2))) , (__curr_eh_stack_entry = (__T110269591264136.next))); _ZdlPvm(((void *)this), 8UL);  }__asm__(".align 2");
 __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeD2Ev */ void _ZN5ShapeD2Ev( struct Shape *const this) { auto struct __C8 __T110269591264136;  (void)((((((__T110269591264136.next) = __curr_eh_stack_entry) , (__curr_eh_stack_entry = (&__T110269591264136))) , ((__T110269591264136.kind) = ((
# 5
unsigned char)6U))) , ((this->__vptr) = (_ZTV5Shape + 2))) , (__curr_eh_stack_entry = (__T110269591264136.next)));  }__asm__(".align 2");
# 1
 __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeC1Ev */ __attribute__((__nothrow__)) void _ZN5ShapeC1Ev( struct Shape *const this) { auto struct __C8 __T110269591264136;  (__T110269591264136.next) = __curr_eh_stack_entry; __curr_eh_stack_entry = (&__T110269591264136); (__T110269591264136.kind) 
# 1
= ((unsigned char)6U); (this->__vptr) = (_ZTV5Shape + 2); { __curr_eh_stack_entry = (__T110269591264136.next);  } }__asm__(".align 2");
 __attribute__((__weak__)) /* COMDAT group: _ZN5ShapeC2Ev */ void _ZN5ShapeC2Ev( struct Shape *const this) { auto struct __C8 __T110269591264136;  (void)((((((__T110269591264136.next) = __curr_eh_stack_entry) , (__curr_eh_stack_entry = (&__T110269591264136))) , ((__T110269591264136.kind) = ((
# 2
unsigned char)6U))) , ((this->__vptr) = (_ZTV5Shape + 2))) , (__curr_eh_stack_entry = (__T110269591264136.next)));  }__asm__(".align 2");




 __attribute__((__weak__)) /* COMDAT group: _ZN2SqC1Ei */ void _ZN2SqC1Ei( struct Sq *const this,  int __7_21_s_) { static struct __C2 __T110269592262592[1] = {{((void (*)())(&_ZN5ShapeD2Ev)),((unsigned short)0U),((unsigned short)65535U),((unsigned char)64U)}}; auto void *__T110269591275496[1]; auto 
# 7
struct __C8 __T110269591275808;  (__T110269591275808.next) = __curr_eh_stack_entry; __curr_eh_stack_entry = (&__T110269591275808); (__T110269591275808.kind) = ((unsigned char)1U); (((__T110269591275808.variant).function).regions) = (__T110269592262592); (((__T110269591275808.variant).function).
# 7
obj_table) = (__T110269591275496); (((__T110269591275808.variant).function).saved_region_number) = __eh_curr_region; __eh_curr_region = ((unsigned short)65535U); _ZN5ShapeC2Ev((&(this->__b_5Shape))); ((__T110269591275496)[0UL]) = ((void *)(&(this->__b_5Shape))); __eh_curr_region = ((unsigned short)0U
# 7
); ((this->__b_5Shape).__vptr) = (_ZTV2Sq + 2); (this->s) = __7_21_s_; { __eh_curr_region = (((__T110269591275808.variant).function).saved_region_number); __curr_eh_stack_entry = (__T110269591275808.next);  } }__asm__(".align 2");
 __attribute__((__weak__)) /* COMDAT group: _ZN2SqC2Ei */ void _ZN2SqC2Ei( struct Sq *const this,  int __T110269591264136) {  _ZN2SqC1Ei(this, __T110269591264136);  }__asm__(".align 2");
# 8
 __attribute__((__weak__)) /* COMDAT group: _ZNK2Sq4areaEv */ int _ZNK2Sq4areaEv( const struct Sq *const this) { return (this->s) * (this->s); }__asm__(".align 2");
# 5
 __attribute__((__weak__)) /* COMDAT group: _ZN2SqD1Ev */ __attribute__((__nothrow__)) void _ZN2SqD1Ev( struct Sq *const this) { static struct __C2 __T110269592262912[1] = {{((void (*)())(&_ZN5ShapeD2Ev)),((unsigned short)0U),((unsigned short)65535U),((unsigned char)64U)}}; auto struct __C8 
# 5
__T110269591275184; auto void *__T110269591275496[1]; auto struct __C8 __T110269591275808; auto struct __C8 __T110269591276120;  (__T110269591275808.next) = __curr_eh_stack_entry; __curr_eh_stack_entry = (&__T110269591275808); (__T110269591275808.kind) = ((unsigned char)6U); (__T110269591276120.next
# 5
) = __curr_eh_stack_entry; __curr_eh_stack_entry = (&__T110269591276120); (__T110269591276120.kind) = ((unsigned char)1U); (((__T110269591276120.variant).function).regions) = (__T110269592262912); (((__T110269591276120.variant).function).obj_table) = (__T110269591275496); (((__T110269591276120.
# 5
variant).function).saved_region_number) = __eh_curr_region; __eh_curr_region = ((unsigned short)65535U); ((this->__b_5Shape).__vptr) = (_ZTV2Sq + 2); ((__T110269591275496)[0UL]) = ((void *)(&(this->__b_5Shape))); __eh_curr_region = ((unsigned short)0U); { __eh_curr_region = ((unsigned short)65535U); 
# 5
{ (void)((((((__T110269591275184.next) = __curr_eh_stack_entry) , (__curr_eh_stack_entry = (&__T110269591275184))) , ((__T110269591275184.kind) = ((unsigned char)6U))) , (((this->__b_5Shape).__vptr) = (_ZTV5Shape + 2))) , (__curr_eh_stack_entry = (__T110269591275184.next))); } } { __eh_curr_region = 
# 5
(((__T110269591276120.variant).function).saved_region_number); __curr_eh_stack_entry = (__T110269591276120.next); __curr_eh_stack_entry = (__T110269591275808.next);  } }__asm__(".align 2");
 __attribute__((__weak__)) /* COMDAT group: _ZN2SqD0Ev */ void _ZN2SqD0Ev( struct Sq *const this) {  _ZN2SqD1Ev(this); _ZdlPvm(((void *)this), 16UL);  }__asm__(".align 2");
 __attribute__((__weak__)) /* COMDAT group: _ZN2SqD2Ev */ void _ZN2SqD2Ev( struct Sq *const this) {  _ZN2SqD1Ev(this);  }__asm__(".align 2");





 __attribute__((__weak__)) /* COMDAT group: _ZN3BoxD1Ev */ void _ZN3BoxD1Ev( struct Box *const this) { auto struct __C8 __T110269591273720;  (__T110269591273720.next) = __curr_eh_stack_entry; __curr_eh_stack_entry = (&__T110269591273720); (__T110269591273720.kind) = ((unsigned char)6U); (this->v) = 
# 13
(-1); { __curr_eh_stack_entry = (__T110269591273720.next);  } }__asm__(".align 2");
 __attribute__((__weak__)) /* COMDAT group: _ZN3BoxD2Ev */ void _ZN3BoxD2Ev( struct Box *const this) {  _ZN3BoxD1Ev(this);  }
