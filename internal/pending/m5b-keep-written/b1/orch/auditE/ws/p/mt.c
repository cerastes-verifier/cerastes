#define S_( x ) # x
#define  XS( x )   S_( x  )
#define V(a, ...)  a, ##__VA_ARGS__
#define G(args...) #args
#define OBJ   "a"   "b"
#define M(x) /* c */ S_( /* d */ x ) \
   
#define D(x) %: x
void f(void) { const char* p = XS(1) OBJ; const char* q = M(2); const char* r = D(3); const char* s = G(4); (void)V(1, 2); }
