// Question 841 (record 0076 item 8): which namespace-scope variables g++ 16 and clang 21 keep per file (nm: b) and which are one object (nm: B).
// Written again at the close of M4.7 session 8: the agent's first probes (edg-backend-d/nm, r1, r2) were deleted with the scratch. Run: nm.sh
struct { int x; } v_unnamed_struct;
enum { e0 } v_unnamed_enum;
namespace { struct N { int x; }; enum NE { ne0 }; }
N v_nsclass;
NE v_nsenum;
N* v_ptr_nsclass;
N v_arr_nsclass[2];
int N::* v_memptr_nsclass;
template <class T> struct Box { int x; };
Box<N> v_tmpl_nsclass;
struct { struct In { int x; } in; } v_outer_unnamed;
decltype(v_outer_unnamed.in) v_nested_in_unnamed;
auto v_closure = [] { return 1; };
// a member or a base of such a type does not make a named class local
struct HasMember { N n; }; HasMember v_member;
struct HasBase : N { }; HasBase v_base;
extern "C" { N v_extern_c; }
// the names that a typedef, an alias or a typeof gives an unnamed class or enumeration
typedef struct { int x; } T_typedef; T_typedef v_typedef;
using T_alias = struct { int x; }; T_alias v_alias;
static struct { int y; } s_obj; typedef __typeof__(s_obj) T_typeof; T_typeof v_typeof;
static enum { h0 } s_enum; typedef __typeof__(s_enum) E_typeof; E_typeof v_enum_typeof;
typedef enum { f0 } E_typedef; E_typedef v_enum_typedef;
using E_alias = enum { g0 }; E_alias v_enum_alias;
using T_alias_of_typedef = T_typedef; T_alias_of_typedef v_alias_of_typedef;
T_alias* v_ptr_alias;
inline namespace IN { struct I { int x; }; } I v_inline_ns;
// each is used once: clang writes no unused variable of internal linkage
void use(const void*);
void uses()
{
    use(&v_unnamed_struct);
    use(&v_unnamed_enum);
    use(&v_nsclass);
    use(&v_nsenum);
    use(&v_ptr_nsclass);
    use(&v_arr_nsclass);
    use(&v_memptr_nsclass);
    use(&v_tmpl_nsclass);
    use(&v_outer_unnamed);
    use(&v_nested_in_unnamed);
    use(&v_closure);
    use(&v_member);
    use(&v_base);
    use(&v_extern_c);
    use(&v_typedef);
    use(&v_alias);
    use(&v_typeof);
    use(&v_enum_typeof);
    use(&v_enum_typedef);
    use(&v_enum_alias);
    use(&v_alias_of_typedef);
    use(&v_ptr_alias);
    use(&v_inline_ns);
}
