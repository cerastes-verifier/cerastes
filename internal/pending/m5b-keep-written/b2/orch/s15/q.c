#include <stdio.h>
struct item { const int id; int count; const int tag[2]; };
#define C(x) _Generic(&(x), const int *: "const", int *: "plain", default: "other")
int main(void) { struct item s = {1, 2, {3, 4}}; struct item *p = &s;
 __typeof__(s.id) a = 1; typeof(p->id) b = 1; __typeof__(s.tag[0]) c = 1; __auto_type d = s.id; __auto_type e = p->tag[0]; __typeof__(+s.id) g = 1; auto h = s.id; __typeof__((0, s.id)) i = 1; __typeof__(1 ? s.id : 0) j = 1;
 printf("typeof member %s, typeof p-> %s, typeof tag[0] %s, __auto_type %s, __auto_type tag %s, +id %s, auto %s, comma %s, ?: %s\n", C(a), C(b), C(c), C(d), C(e), C(g), C(h), C(i), C(j)); }
