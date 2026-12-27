// Record 0078 item 7 (S15 Part A): `const` arrays of `bool`, enumerations, pointers, structures and rows, and `const` structures with such members, as read-only blocks (`check_program`'s cases are
// il-analyst-v's, the lowering's il-analyst-l's).  Included by selftest.cpp.

// ---- check_program: record 0078 item 7 (il-analyst-v) ----
namespace {

struct RosaKit
{
    StructType* In {nullptr};
    StructType* S {nullptr};
    StructType* G {nullptr};
    Global* h {nullptr};
    Global* T {nullptr}; // const struct S T[2], struct S { int x; struct In in; int a[2]; }
    Global* M {nullptr}; // const int M[2][3]
    Global* P {nullptr}; // int *const P[2] = {&h, 0}
    Global* B {nullptr}; // const bool B[2]
    Global* g {nullptr}; // const struct G { bool b[2]; struct In v[2]; int m[2][3]; int *p[2]; } g
    Global* C {nullptr}; // const char C[3]
};

GlobalLeaf rosa_value(Kit& k, Type t, const char* v)
{
    GlobalLeaf l;
    l.kind = GlobalInit::Value;
    l.value = v;
    l.init = k.num(t, v);
    l.loc = l.init->loc;
    return l;
}

GlobalLeaf rosa_list(std::vector<GlobalLeaf> elems)
{
    GlobalLeaf l;
    l.elems = std::move(elems);
    return l;
}

GlobalLeaf rosa_struct(std::vector<GlobalLeaf> leaves)
{
    GlobalLeaf l;
    l.leaves = std::move(leaves);
    return l;
}

GlobalLeaf rosa_address(const Global* target)
{
    GlobalLeaf l;
    l.kind = GlobalInit::Addr;
    l.target = target;
    return l;
}

GlobalLeaf rosa_null()
{
    GlobalLeaf l;
    l.kind = GlobalInit::Null;
    return l;
}

RosaKit rosa(Kit& k)
{
    RosaKit r;
    r.h = k.prog.add_global("h", k.i32, k.at(), nullptr);
    r.h->init_kind = GlobalInit::Value;
    r.h->value = "3";
    r.h->init = k.num(k.i32, "3");
    r.In = k.strukt("In", {{"y", k.i32}});
    r.S = k.strukt("S", {{"x", k.i32}, {"in", k.st(r.In)}, {"a", k.prog.array_of(k.i32, 2U)}});
    r.G = k.strukt("G", {{"b", k.prog.array_of(k.bl, 2U)},
                         {"v", k.prog.array_of(k.st(r.In), 2U)},
                         {"m", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U)},
                         {"p", k.prog.array_of(k.ptr(k.i32), 2U)}});
    r.T = k.prog.add_global("T", k.prog.array_of(k.st(r.S), 2U), k.at(), nullptr);
    r.T->elems.push_back(rosa_struct({rosa_value(k, k.i32, "1"), rosa_value(k, k.i32, "2"),
                                      rosa_list({rosa_value(k, k.i32, "3"), rosa_value(k, k.i32, "4")})}));
    r.T->read_only = true;
    r.M = k.prog.add_global("M", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U), k.at(), nullptr);
    r.M->elems.push_back(rosa_list({rosa_value(k, k.i32, "1"), rosa_value(k, k.i32, "2")}));
    r.M->read_only = true;
    r.P = k.prog.add_global("P", k.prog.array_of(k.ptr(k.i32), 2U), k.at(), nullptr);
    r.P->elems.push_back(rosa_address(r.h));
    r.P->elems.push_back(rosa_null());
    r.P->read_only = true;
    r.B = k.prog.add_global("B", k.prog.array_of(k.bl, 2U), k.at(), nullptr);
    {
        GlobalLeaf one;
        one.value = "1";
        one.init = k.yes();
        r.B->elems.push_back(one);
    }
    r.B->read_only = true;
    r.g = k.prog.add_global("g", k.st(r.G), k.at(), nullptr);
    {
        GlobalLeaf one;
        one.value = "1";
        one.init = k.yes();
        r.g->leaves.push_back(rosa_list({one}));
        r.g->leaves.push_back(
            rosa_list({rosa_struct({rosa_value(k, k.i32, "5")}), rosa_struct({rosa_value(k, k.i32, "6")})}));
        r.g->leaves.push_back(rosa_list({rosa_list({rosa_value(k, k.i32, "7")}), rosa_list({})}));
        r.g->leaves.push_back(rosa_list({rosa_address(r.h), rosa_null()}));
    }
    r.g->read_only = true;
    r.C = k.prog.add_global("C", k.prog.array_of(k.i8, 3U), k.at(), nullptr);
    r.C->elems.push_back(rosa_value(k, k.i8, "97"));
    r.C->read_only = true;
    return r;
}

const Expr* rosa_at(Kit& k, const Global* g)
{
    return k.b.global_addr(g, k.at());
}
const Expr* rosa_ix(Kit& k, const Expr* base, const char* i, ElemForm form = ElemForm::Subscript)
{
    return k.b.elem_addr(base, k.num(k.i32, i), k.at(), form);
}
// the decay of an array place (`A` -> `&A[0]`) and then the index, as the mutable reader writes it
const Expr* rosa_decay_ix(Kit& k, const Expr* array, const char* i)
{
    return rosa_ix(k, rosa_ix(k, array, "0"), i);
}

// `void f() { <stmts> }` over the kit
std::function<void(Kit&)>
rosa_in_f(const std::function<std::vector<const Stmt*>(Kit&, Function*, const RosaKit&)>& build)
{
    return [=](Kit& k)
    {
        const RosaKit r {rosa(k)};
        Function* f {k.fn("f", k.vd)};
        f->body = k.blkc(build(k, f, r));
        k.done(f);
    };
}

void define_rosa_accepted()
{
    lc("rosa_read_struct_elem", "the members of an element of a read-only array of structures",
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               const Expr* e {rosa_ix(k, rosa_at(k, r.T), "0")};
               return {k.chk(k.eq(k.deref(k.mem(e, 0)), k.num(k.i32, "1"))),
                       k.chk(k.eq(k.deref(k.mem(k.mem(e, 1), 0)), k.num(k.i32, "2"))),
                       k.chk(k.eq(k.deref(rosa_decay_ix(k, k.mem(e, 2), "1")), k.num(k.i32, "4")))};
           }));
    lc("rosa_read_matrix", "the cells of a read-only matrix, both ElemAddr forms",
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               const Expr* row {rosa_ix(k, rosa_at(k, r.M), "0")};
               return {k.chk(k.eq(k.deref(rosa_decay_ix(k, row, "1")), k.num(k.i32, "2"))),
                       k.chk(k.eq(k.deref(rosa_ix(k, row, "2")), k.num(k.i32, "0")))};
           }));
    lc("rosa_read_bool_pointer", "the elements of read-only arrays of bool and of pointers",
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               return {k.chk(k.deref(rosa_ix(k, rosa_at(k, r.B), "0"))),
                       k.chk(k.eq(k.deref(rosa_ix(k, rosa_at(k, r.P), "1")), k.nul(k.ptr(k.i32))))};
           }));
    lc("rosa_read_members",
       "the members of a read-only structure that are arrays of bool, of structures, of rows and of pointers",
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               const Expr* v {k.mem(rosa_at(k, r.g), 1)};
               const Expr* m {k.mem(rosa_at(k, r.g), 2)};
               return {k.chk(k.deref(rosa_decay_ix(k, k.mem(rosa_at(k, r.g), 0), "0"))),
                       k.chk(k.eq(k.deref(k.mem(rosa_decay_ix(k, v, "1"), 0)), k.num(k.i32, "6"))),
                       k.chk(k.eq(k.deref(rosa_ix(k, rosa_ix(k, m, "0"), "0")), k.num(k.i32, "7"))),
                       k.chk(k.ne(k.deref(rosa_decay_ix(k, k.mem(rosa_at(k, r.g), 3), "0")), k.nul(k.ptr(k.i32))))};
           }));
    lc("rosa_addresses", "addresses in a read-only block as pointer locals",
       rosa_in_f(
           [](Kit& k, Function* f, const RosaKit& r) -> std::vector<const Stmt*>
           {
               Var* a {k.local(f, "a", k.ptr(k.st(r.S)))};
               Var* b {k.local(f, "b", k.ptr(k.i32))};
               Var* c {k.local(f, "c", k.ptr(k.i32))};
               return {k.decl(a, rosa_ix(k, rosa_at(k, r.T), "1", ElemForm::Add)),
                       k.decl(b, k.mem(rosa_ix(k, rosa_at(k, r.T), "0"), 0)),
                       k.decl(c, rosa_decay_ix(k, rosa_ix(k, rosa_at(k, r.M), "1"), "0"))};
           }));
    lc("rosa_copy_member_array", "a copy from an array member of an element and of a read-only structure",
       rosa_in_f(
           [](Kit& k, Function* f, const RosaKit& r) -> std::vector<const Stmt*>
           {
               // the destination is a member of a structure local, as in the copy of a structure
               Var* c {k.scell(f, "c", r.S)};
               Var* d {k.scell(f, "d", r.G)};
               return {k.decl(c, nullptr),
                       k.b.array_copy(k.mem(k.addr(c), 2), k.mem(rosa_ix(k, rosa_at(k, r.T), "1"), 2), k.at()),
                       k.decl(d, nullptr), k.b.array_copy(k.mem(k.addr(d), 0), k.mem(rosa_at(k, r.g), 0), k.at())};
           }));
}

void define_rosa_refused()
{
    const char* const pos {"the address of a read-only block outside"};
    // one refused case per silent trap of the interface notes' section 6
    rc("rosa_rej_deref_structure", pos,
       rosa_in_f(
           [](Kit& k, Function* f, const RosaKit& r) -> std::vector<const Stmt*>
           {
               Var* c {k.scell(f, "c", r.S)};
               return {k.decl(c, k.deref(rosa_ix(k, rosa_at(k, r.T), "0")))};
           }));
    rc("rosa_rej_deref_row", pos,
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               return {k.es(k.deref(rosa_ix(k, rosa_at(k, r.M), "0")))};
           }));
    for (const bool matrix : {false, true})
    {
        rc(matrix ? "rosa_rej_string_root_matrix" : "rosa_rej_string_root_bool", pos,
           [=](Kit& k)
           {
               const RosaKit r {rosa(k)};
               Function* c {k.fn("c", k.vd, {{"s", k.ptr(k.i8)}})};
               k.req(c, k.b.string_atom(AtomKind::ReadsRange, k.b.text(k.F(c, 0), "s"), k.u64, 0, k.at()));
               c->body = k.blk({});
               k.done(c);
               Function* f {k.fn("f", k.vd)};
               const Expr* root {rosa_at(k, matrix ? r.M : r.B)};
               f->body = k.blk(
                   {k.es(k.b.call(c, {rosa_ix(k, rosa_at(k, r.C), "0")}, k.at(), {StrArg {0, StrRoot::Array, root}}))});
               k.done(f);
           });
    }
    rc("rosa_rej_copy_from_matrix_member", pos,
       rosa_in_f(
           [](Kit& k, Function* f, const RosaKit& r) -> std::vector<const Stmt*>
           {
               Var* c {k.cell(f, "c", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U))};
               return {k.decl(c, nullptr), k.b.array_copy(k.addr(c), k.mem(rosa_at(k, r.g), 2), k.at())};
           }));
    rc("rosa_rej_copy_from_structure_array_member", pos,
       rosa_in_f(
           [](Kit& k, Function* f, const RosaKit& r) -> std::vector<const Stmt*>
           {
               Var* c {k.cell(f, "c", k.prog.array_of(k.st(r.In), 2U))};
               return {k.decl(c, nullptr), k.b.array_copy(k.addr(c), k.mem(rosa_at(k, r.g), 1), k.at())};
           }));
    // further positions
    rc("rosa_rej_null_test_of_element", pos,
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               return {k.chk(k.ne(rosa_ix(k, rosa_at(k, r.T), "0"), k.nul(k.ptr(k.st(r.S)))))};
           }));
    rc("rosa_rej_arithmetic_on_element", pos,
       rosa_in_f(
           [](Kit& k, Function* f, const RosaKit& r) -> std::vector<const Stmt*>
           {
               Var* a {k.local(f, "a", k.ptr(k.st(r.S)))};
               return {k.decl(a, rosa_ix(k, rosa_ix(k, rosa_at(k, r.T), "1", ElemForm::Add), "1", ElemForm::Add))};
           }));
    rc("rosa_rej_sub_form_of_row", pos,
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               return {k.es(
                   k.deref(rosa_ix(k, rosa_decay_ix(k, rosa_ix(k, rosa_at(k, r.M), "0"), "1"), "1", ElemForm::Sub)))};
           }));
    rc("rosa_rej_store_member_of_element", "a write to a read-only block",
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               return {k.store(k.mem(rosa_ix(k, rosa_at(k, r.T), "0"), 0), k.num(k.i32, "1"))};
           }));
    rc("rosa_rej_store_cell_of_row", "a write to a read-only block",
       rosa_in_f(
           [](Kit& k, Function*, const RosaKit& r) -> std::vector<const Stmt*>
           {
               return {k.store(rosa_decay_ix(k, rosa_ix(k, rosa_at(k, r.M), "0"), "0"), k.num(k.i32, "1"))};
           }));
    rc("rosa_rej_return_element_address", pos,
       [](Kit& k)
       {
           const RosaKit r {rosa(k)};
           Function* f {k.fn("f", k.ptr(k.i32))};
           f->body = k.blk({k.ret(k.mem(rosa_ix(k, rosa_at(k, r.T), "0"), 0))});
           k.done(f);
       });
    rc("rosa_rej_atom_on_element_member", "a permission atom on a read-only block",
       [](Kit& k)
       {
           const RosaKit r {rosa(k)};
           Function* f {k.fn("f", k.vd)};
           k.req(f, k.b.atom(AtomKind::Reads, k.mem(rosa_ix(k, rosa_at(k, r.T), "0"), 0), 0, k.at()));
           f->body = k.blk({});
           k.done(f);
       });
    // K5: the callee owns what it is passed, through a member of an element
    rc("rosa_rej_k5_member_of_element", "which owns what it is passed",
       [](Kit& k)
       {
           const RosaKit r {rosa(k)};
           Function* c {k.fn("c", k.vd, {{"p", k.ptr(k.st(r.S))}})};
           k.req(c, k.b.atom(AtomKind::Owns, k.mem(k.F(c, 0), 0), 0, k.at()));
           k.ens(c, k.b.atom(AtomKind::Owns, k.mem(k.F(c, 0), 0), 0, k.at()));
           c->body = k.blk({});
           k.done(c);
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.call(c, {rosa_ix(k, rosa_at(k, r.T), "0")}))});
           k.done(f);
       });
    // ---- K1: types (an array of zeros lists no element) ----
    const auto zero_array = [](const char* name, const char* must, const std::function<Type(Kit&)>& type)
    {
        rc(name, must,
           [=](Kit& k)
           {
               Global* g {k.prog.add_global("K", type(k), k.at(), nullptr)};
               g->read_only = true;
           });
    };
    zero_array("rosa_rej_k1_cube", "is an array of three or more dimensions",
               [](Kit& k)
               {
                   return k.prog.array_of(k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), 2U);
               });
    zero_array("rosa_rej_k1_element_matrix", "is a matrix inside an element structure",
               [](Kit& k)
               {
                   return k.prog.array_of(k.st(k.strukt("E", {{"m", k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U)}})),
                                          2U);
               });
    zero_array("rosa_rej_k1_element_struct_array", "is an array of structures inside an element structure",
               [](Kit& k)
               {
                   StructType* I {k.strukt("I", {{"y", k.i32}})};
                   return k.prog.array_of(k.st(k.strukt("E", {{"v", k.prog.array_of(k.st(I), 2U)}})), 2U);
               });
    const auto zero_member = [](const char* name, const char* must, const std::function<Type(Kit&)>& type)
    {
        rc(name, must,
           [=](Kit& k)
           {
               StructType* S {k.strukt("W", {{"m", type(k)}})};
               Global* g {k.prog.add_global("K", k.st(S), k.at(), nullptr)};
               g->leaves.push_back(GlobalLeaf {});
               g->read_only = true;
           });
    };
    zero_member("rosa_rej_k1_member_cube", "is an array of three or more dimensions",
                [](Kit& k)
                {
                    return k.prog.array_of(k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), 2U);
                });
    // function pointers in an array member of an element structure or of a read-only structure (a matrix member included)
    const auto fn_type =
        [](const char* name, const char* must, bool frozen, const std::function<Type(Kit&, const ArrKit&)>& type)
    {
        rc(name, must,
           [=](Kit& k)
           {
               const ArrKit a {arr_kit(k)};
               const Type t {type(k, a)};
               if (frozen)
               {
                   Function* f {k.fn("f", k.vd)};
                   Var* v {k.cell(f, "v", t)};
                   f->mark_frozen(v);
                   f->body = k.blkc({k.b.with_freezes(k.decl(v, nullptr), v)});
                   k.done(f);
               }
               else
               {
                   Global* g {k.prog.add_global("K", t, k.at(), nullptr)};
                   if (t.is_struct())
                   {
                       g->leaves.push_back(GlobalLeaf {});
                   }
                   g->read_only = true;
               }
               arr_end(k, a);
           });
    };
    const auto element_fn_array = [](Kit& k, const ArrKit& a)
    {
        return k.prog.array_of(k.st(k.strukt("E", {{"f", arr_of(k, a, 2U)}})), 2U);
    };
    const auto member_fn_matrix = [](Kit& k, const ArrKit& a)
    {
        return k.st(k.strukt("W", {{"m", k.prog.array_of(arr_of(k, a, 2U), 2U)}}));
    };
    fn_type("rosa_rej_k1_element_fn_array", "is an array of pointers to functions", false, element_fn_array);
    fn_type("rosa_rej_k1_member_fn_matrix", "is an array of pointers to functions", false, member_fn_matrix);
    fn_type("rosaf_rej_element_fn_array", "has a type whose const share is not given up", true, element_fn_array);
    fn_type("rosaf_rej_member_fn_matrix", "has a type whose const share is not given up", true, member_fn_matrix);
    // the second look at the inner level: `rest` unknown in a row, in an element's array member and in a member's row
    rc("rosa_rej_k1_row_rest_unknown", "has no known value",
       [](Kit& k)
       {
           const RosaKit r {rosa(k)};
           r.M->elems[0].rest = ArrayRest::Unknown;
       });
    rc("rosa_rej_k1_element_leaf_rest_unknown", "has no known value",
       [](Kit& k)
       {
           const RosaKit r {rosa(k)};
           r.T->elems[0].leaves[2].rest = ArrayRest::Unknown;
       });
    rc("rosa_rej_k1_member_row_rest_unknown", "has no known value",
       [](Kit& k)
       {
           const RosaKit r {rosa(k)};
           r.g->leaves[2].elems[0].rest = ArrayRest::Unknown;
       });
    // ---- K12: a pointer cell that holds a read-only block's address, in a row, an element leaf and a member array ----
    rc("rosa_rej_k12_row_target", "is initialized with the address of the read-only block",
       [](Kit& k)
       {
           Global* K {k.prog.add_global("K", k.prog.array_of(k.prog.array_of(k.ptr(k.i32), 1U), 1U), k.at(), nullptr)};
           Global* c {k.prog.add_global("c", k.i32, k.at(), nullptr)};
           c->read_only = true;
           K->elems.push_back(rosa_list({rosa_address(c)}));
           K->read_only = true;
       });
    rc("rosa_rej_k12_element_target", "is initialized with the address of the read-only block",
       [](Kit& k)
       {
           StructType* E {k.strukt("E", {{"p", k.ptr(k.i32)}})};
           Global* c {k.prog.add_global("c", k.i32, k.at(), nullptr)};
           c->read_only = true;
           Global* K {k.prog.add_global("K", k.prog.array_of(k.st(E), 1U), k.at(), nullptr)};
           K->elems.push_back(rosa_struct({rosa_address(c)}));
           K->read_only = true;
       });
    rc("rosa_rej_k12_member_array_target", "is initialized with the address of the read-only block",
       [](Kit& k)
       {
           const RosaKit r {rosa(k)};
           r.g->leaves[3].elems[1] = rosa_address(r.B);
       });
}

// the frozen locals (record 0078 item 2 beside item 7): `v` declared without an initializer and frozen there
void rosaf_case(const char* name, const char* must, const std::function<Type(Kit&)>& type)
{
    rc(name, must,
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           Var* v {k.cell(f, "v", type(k))};
           f->mark_frozen(v);
           f->body = k.blkc({k.b.with_freezes(k.decl(v, nullptr), v)});
           k.done(f);
       });
}

void define_rosaf_refused()
{
    rosaf_case("rosaf_rej_cube", "is an array of three or more dimensions",
               [](Kit& k)
               {
                   return k.prog.array_of(k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U), 2U);
               });
    rosaf_case("rosaf_rej_element_matrix", "is an array of structures with a matrix member",
               [](Kit& k)
               {
                   return k.prog.array_of(k.st(k.strukt("E", {{"m", k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U)}})),
                                          2U);
               });
}

// the accepted shapes of a frozen local (il-analyst-v's), lowered: each verifies
void define_rosaf_accepted()
{
    const auto acc = [](const std::function<Type(Kit&)>& type)
    {
        return [=](Kit& k)
        {
            Function* f {k.fn("f", k.vd)};
            Var* v {k.cell(f, "v", type(k))};
            f->mark_frozen(v);
            f->body = k.blkc({k.b.with_freezes(k.decl(v, nullptr), v)});
            k.done(f);
        };
    };
    lc("rosaf_matrix", "a frozen matrix is accepted and lowered",
       acc(
           [](Kit& k)
           {
               return k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U);
           }));
    lc("rosaf_array_of_structures", "a frozen array of structures with a nested structure and an array member",
       acc(
           [](Kit& k)
           {
               StructType* I {k.strukt("I", {{"y", k.i32}})};
               return k.prog.array_of(k.st(k.strukt("E", {{"in", k.st(I)}, {"a", k.prog.array_of(k.bl, 2U)}})), 2U);
           }));
    lc("rosaf_structure_with_arrays", "a frozen structure with each new member",
       acc(
           [](Kit& k)
           {
               StructType* I {k.strukt("I", {{"y", k.i32}})};
               return k.st(k.strukt("W", {{"b", k.prog.array_of(k.bl, 2U)},
                                          {"v", k.prog.array_of(k.st(I), 2U)},
                                          {"m", k.prog.array_of(k.prog.array_of(k.i32, 3U), 2U)},
                                          {"p", k.prog.array_of(k.ptr(k.i32), 2U)}}));
           }));
}

// ---- the lowering: record 0078 item 7 (il-analyst-l) ----

// one read-only block of each shape of item 7 (`n` of them in one program)
enum class Ro7Shape
{
    Bool,   // const bool B[2] = {true}
    Enum,   // enum E { E0, E1 }; const enum E e[2] = {E1}
    Ptr,    // int *const P[2] = {&h, 0}
    Struct, // const struct El { int x; int a[2]; } T[2] = {{1, {3, 4}}}
    Matrix, // const int M[2][2] = {{1, 2}, {3}}
    Members // const struct W { bool b[2]; struct In v[2]; int m[2][2]; } s = {{true}, {{5}}, {{7}}}
};

struct Ro7
{
    Ro7Shape shape {Ro7Shape::Bool};
    Type E;
    StructType* In {nullptr};
    StructType* El {nullptr};
    StructType* W {nullptr};
    Global* h {nullptr};
    std::vector<Global*> blocks;
};

GlobalLeaf ro7_flag(Kit& k)
{
    GlobalLeaf one;
    one.value = "1";
    one.init = k.yes();
    one.loc = one.init->loc;
    return one;
}

Ro7 ro7(Kit& k, Ro7Shape shape, int n, bool zeros = false)
{
    Ro7 r;
    r.shape = shape;
    r.h = k.prog.add_global("h", k.i32, k.at(), nullptr);
    r.h->init_kind = GlobalInit::Value;
    r.h->value = "3";
    r.h->init = k.num(k.i32, "3");
    r.E = k.en("E", 32, false, "0", "1");
    r.In = k.strukt("In", {{"y", k.i32}});
    r.El = k.strukt("El", {{"x", k.i32}, {"a", k.prog.array_of(k.i32, 2U)}});
    r.W = k.strukt("W", {{"b", k.prog.array_of(k.bl, 2U)},
                         {"v", k.prog.array_of(k.st(r.In), 2U)},
                         {"m", k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U)}});
    for (int i {0}; i < n; ++i)
    {
        const std::string name {"K" + std::to_string(i)};
        const Type type {shape == Ro7Shape::Bool     ? k.prog.array_of(k.bl, 2U)
                         : shape == Ro7Shape::Enum   ? k.prog.array_of(r.E, 2U)
                         : shape == Ro7Shape::Ptr    ? k.prog.array_of(k.ptr(k.i32), 2U)
                         : shape == Ro7Shape::Struct ? k.prog.array_of(k.st(r.El), 2U)
                         : shape == Ro7Shape::Matrix ? k.prog.array_of(k.prog.array_of(k.i32, 2U), 2U)
                                                     : k.st(r.W)};
        Global* g {k.prog.add_global(name, type, k.at(), nullptr)};
        g->read_only = true;
        r.blocks.push_back(g);
        if (zeros)
        {
            if (shape == Ro7Shape::Members)
            {
                g->leaves = {rosa_list({}), rosa_list({}), rosa_list({})};
            }
            continue;
        }
        switch (shape)
        {
            case Ro7Shape::Bool:
                g->elems.push_back(ro7_flag(k));
                break;
            case Ro7Shape::Enum:
                g->elems.push_back(rosa_value(k, r.E, "1"));
                break;
            case Ro7Shape::Ptr:
                g->elems = {rosa_address(r.h), rosa_null()};
                break;
            case Ro7Shape::Struct:
                g->elems.push_back(rosa_struct(
                    {rosa_value(k, k.i32, "1"), rosa_list({rosa_value(k, k.i32, "3"), rosa_value(k, k.i32, "4")})}));
                break;
            case Ro7Shape::Matrix:
                g->elems = {rosa_list({rosa_value(k, k.i32, "1"), rosa_value(k, k.i32, "2")}),
                            rosa_list({rosa_value(k, k.i32, "3")})};
                break;
            case Ro7Shape::Members:
                g->leaves = {rosa_list({ro7_flag(k)}), rosa_list({rosa_struct({rosa_value(k, k.i32, "5")})}),
                             rosa_list({rosa_list({rosa_value(k, k.i32, "7")})})};
                break;
        }
    }
    return r;
}

// the address of cell `c` of block `g`: element `i`, then (of a matrix and a member) `j`; `decay`: the form of code (`&A[0]` and then the index), else the form of a contract
const Expr* ro7_elem(Kit& k, const Expr* array, const Expr* i, bool decay)
{
    return decay ? k.b.elem_addr(rosa_ix(k, array, "0"), i, k.at()) : k.b.elem_addr(array, i, k.at());
}
const Expr* ro7_top(Kit& k, const Ro7& r, const Global* g, const Expr* i)
{
    (void)r;
    return k.b.elem_addr(rosa_at(k, g), i, k.at());
}

// The conditions that hold of block `g`: each a `bool` expression over reads of it.  `code`: the reads as code writes them (decays), else as a contract or loop annotation does
std::vector<const Expr*> ro7_conds(Kit& k, const Ro7& r, const Global* g, bool code, bool zeros = false)
{
    const auto n = [&](const char* v)
    {
        return k.num(k.i32, v);
    };
    switch (r.shape)
    {
        case Ro7Shape::Bool:
        {
            const Expr* a {k.deref(ro7_top(k, r, g, n("0")))};
            const Expr* b {k.lnot(k.deref(ro7_top(k, r, g, n("1"))))};
            return {zeros ? k.lnot(a) : a, b};
        }
        case Ro7Shape::Enum:
            return {k.eq(k.deref(ro7_top(k, r, g, n("0"))), k.num(r.E, zeros ? "0" : "1")),
                    k.eq(k.deref(ro7_top(k, r, g, n("1"))), k.num(r.E, "0"))};
        case Ro7Shape::Ptr:
            return {zeros ? k.eq(k.deref(ro7_top(k, r, g, n("0"))), k.nul(k.ptr(k.i32)))
                          : k.eq(k.deref(ro7_top(k, r, g, n("0"))), k.b.global_addr(r.h, k.at())),
                    k.eq(k.deref(ro7_top(k, r, g, n("1"))), k.nul(k.ptr(k.i32)))};
        case Ro7Shape::Struct:
            return {k.eq(k.deref(k.mem(ro7_top(k, r, g, n("0")), 0)), n(zeros ? "0" : "1")),
                    k.eq(k.deref(ro7_elem(k, k.mem(ro7_top(k, r, g, n("0")), 1), n("1"), code)), n(zeros ? "0" : "4")),
                    k.eq(k.deref(k.mem(ro7_top(k, r, g, n("1")), 0)), n("0")),
                    k.eq(k.deref(ro7_elem(k, k.mem(ro7_top(k, r, g, n("1")), 1), n("0"), code)), n("0"))};
        case Ro7Shape::Matrix:
            return {k.eq(k.deref(ro7_elem(k, ro7_top(k, r, g, n("0")), n("1"), code)), n(zeros ? "0" : "2")),
                    k.eq(k.deref(ro7_elem(k, ro7_top(k, r, g, n("1")), n("0"), code)), n(zeros ? "0" : "3")),
                    k.eq(k.deref(ro7_elem(k, ro7_top(k, r, g, n("1")), n("1"), code)), n("0"))};
        case Ro7Shape::Members:
        {
            const auto s = [&]
            {
                return rosa_at(k, g);
            };
            const Expr* b0 {k.deref(ro7_elem(k, k.mem(s(), 0), n("0"), code))};
            const Expr* v0 {k.deref(k.mem(ro7_elem(k, k.mem(s(), 1), n("0"), code), 0))};
            const Expr* v1 {k.deref(k.mem(ro7_elem(k, k.mem(s(), 1), n("1"), code), 0))};
            const Expr* m0 {k.deref(ro7_elem(k, k.b.elem_addr(k.mem(s(), 2), n("0"), k.at()), n("0"), code))};
            const Expr* m1 {k.deref(ro7_elem(k, k.b.elem_addr(k.mem(s(), 2), n("1"), k.at()), n("1"), code))};
            return {zeros ? k.lnot(b0) : b0, k.eq(v0, n(zeros ? "0" : "5")), k.eq(v1, n("0")),
                    k.eq(m0, n(zeros ? "0" : "7")), k.eq(m1, n("0"))};
        }
    }
    return {};
}

// the address of the first cell of block `g`, and its pointer type: what a callee that keeps a share is lent
const Expr* ro7_first(Kit& k, const Ro7& r, const Global* g)
{
    const Expr* zero {k.num(k.i32, "0")};
    switch (r.shape)
    {
        case Ro7Shape::Bool:
        case Ro7Shape::Enum:
        case Ro7Shape::Ptr:
            return ro7_top(k, r, g, zero);
        case Ro7Shape::Struct:
            return k.mem(ro7_top(k, r, g, zero), 0);
        case Ro7Shape::Matrix:
            return ro7_elem(k, ro7_top(k, r, g, zero), zero, true);
        case Ro7Shape::Members:
            return ro7_elem(k, k.b.elem_addr(k.mem(rosa_at(k, g), 2), k.num(k.i32, "0"), k.at()), zero, true);
    }
    return zero;
}
Type ro7_first_type(Kit& k, const Ro7& r)
{
    return r.shape == Ro7Shape::Bool   ? k.ptr(k.bl)
           : r.shape == Ro7Shape::Enum ? k.ptr(r.E)
           : r.shape == Ro7Shape::Ptr  ? k.ptr(k.ptr(k.i32))
                                       : k.ptr(k.i32);
}

// The checks of a block's group at a return and before a call: two for each leaf, then the liveness cell's; the first one of the leaf that `ro7_first` lends (of the members: `m`, the third)
size_t ro7_group_checks(Ro7Shape shape)
{
    return shape == Ro7Shape::Struct ? 5U : shape == Ro7Shape::Members ? 7U : 3U;
}
size_t ro7_group_first(Ro7Shape shape)
{
    return shape == Ro7Shape::Members ? 4U : 0U;
}

// What a program of one shape does (`mode`):
//   0 verifies: `f` checks every condition in code and in a loop's invariant and states the first of each block in `ensures`; `main` calls it and checks them again
//   1 `f` checks a condition's negation: its `check` fails
//   2 the loop's invariant states a negation: it fails on entry
//   3 `ensures` states a negation: `f`'s postcondition fails
//   4 check(false) at the end of `f` and of `main` (vacuity)
//   5 `f` lends the first cell to a callee that keeps a share: its return does not give the group back
//   6 `main` lends it to that callee before calling `f`: the group's rows at the call fail
void ro7_program(Kit& k, Ro7Shape shape, int blocks, int mode, bool zeros = false)
{
    const Ro7 r {ro7(k, shape, blocks, zeros)};
    Function* keep {nullptr};
    if (mode == 5 || mode == 6)
    {
        keep = k.fn("keep", k.vd, {{"q", ro7_first_type(k, r)}});
        k.req(keep, k.b.atom(AtomKind::Reads, k.F(keep, 0), 0, k.at()));
        keep->body = k.blk({});
        k.done(keep);
    }
    Function* f {k.fn("f", k.i32)};
    for (const Global* g : r.blocks)
    {
        k.req(f, ro7_conds(k, r, g, false, zeros).front());
    }
    std::vector<Clause> ens;
    for (const Global* g : r.blocks)
    {
        const std::vector<const Expr*> conds {ro7_conds(k, r, g, false, zeros)};
        for (const Expr* c : conds)
        {
            k.ens(f, c);
        }
    }
    const Expr* post {nullptr};
    if (mode == 3)
    {
        post = k.lnot(ro7_conds(k, r, r.blocks.front(), false, zeros).back());
        k.ens(f, post);
    }
    std::vector<const Stmt*> body;
    for (const Global* g : r.blocks)
    {
        for (const Expr* c : ro7_conds(k, r, g, true, zeros))
        {
            body.push_back(k.chk(c));
        }
    }
    if (mode == 1)
    {
        const Stmt* c {k.chk(k.lnot(ro7_conds(k, r, r.blocks.back(), true, zeros).back()))};
        k.fail("check", c->loc);
        body.push_back(c);
    }
    {
        Var* i {k.local(f, "i", k.i32)};
        std::vector<Clause> inv {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, "2")))};
        for (const Global* g : r.blocks)
        {
            for (const Expr* c : ro7_conds(k, r, g, false, zeros))
            {
                inv.push_back(k.cl(c));
            }
        }
        if (mode == 2)
        {
            const Clause c {k.cl(k.lnot(ro7_conds(k, r, r.blocks.back(), false, zeros).back()))};
            inv.push_back(c);
            k.fail("invariant-entry", c.loc);
        }
        std::vector<const Stmt*> b {k.chk(ro7_conds(k, r, r.blocks.front(), true, zeros).front()),
                                    k.asg(i, k.add(k.v(i), k.num(k.i32, "1")))};
        body.push_back(k.decl(i, k.num(k.i32, "0")));
        body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, "2")), std::move(inv), {k.cl(k.sub(k.num(k.i32, "2"), k.v(i)))},
                             k.blkc(std::move(b))));
    }
    if (mode == 5)
    {
        body.push_back(k.es(k.call(keep, {ro7_first(k, r, r.blocks.front())})));
    }
    if (mode == 4)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        body.push_back(c);
    }
    const Stmt* ret {k.ret(k.num(k.i32, "0"))};
    body.push_back(ret);
    if (mode == 3)
    {
        // one row for each `ensures`, the negation's the last
        const size_t rows {ro7_conds(k, r, r.blocks.front(), false, zeros).size() * r.blocks.size() + 1U};
        k.fail_only("postcondition", ret->loc, rows, rows - 1U);
    }
    if (mode == 5)
    {
        k.fail_only("permission", ret->loc, ro7_group_checks(shape), ro7_group_first(shape));
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
    Function* main {k.fn("main", k.i32)};
    std::vector<const Stmt*> mb;
    if (mode == 6)
    {
        mb.push_back(k.es(k.call(keep, {ro7_first(k, r, r.blocks.front())})));
    }
    const Expr* call {k.call(f, {})};
    mb.push_back(k.es(call));
    if (mode == 6)
    {
        k.fail_only("permission", call->loc, ro7_group_checks(shape), ro7_group_first(shape));
    }
    for (const Global* g : r.blocks)
    {
        for (const Expr* c : ro7_conds(k, r, g, true, zeros))
        {
            mb.push_back(k.chk(c));
        }
    }
    if (mode == 4)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        mb.push_back(c);
    }
    mb.push_back(k.ret(k.num(k.i32, "0")));
    main->body = k.blkc(std::move(mb));
    k.done(main);
    k.prog.set_entry(main);
}

// The bounds of an index of each shape, in a loop's invariant (`mode` 0), in code (1) and in a contract (2): the index reaches 2, one past the end.  `ok`: it stays inside
void ro7_bounds(Kit& k, Ro7Shape shape, int mode, bool ok)
{
    const Ro7 r {ro7(k, shape, 1, true)};
    const Global* g {r.blocks.front()};
    const auto read = [&](const Expr* i, bool code) -> const Expr*
    {
        switch (shape)
        {
            case Ro7Shape::Struct:
                return k.eq(k.deref(k.mem(ro7_top(k, r, g, i), 0)), k.num(k.i32, "0"));
            case Ro7Shape::Matrix:
                return k.eq(k.deref(ro7_elem(k, ro7_top(k, r, g, i), k.num(k.i32, "0"), code)), k.num(k.i32, "0"));
            case Ro7Shape::Members:
                return k.eq(k.deref(k.mem(ro7_elem(k, k.mem(rosa_at(k, g), 1), i, code), 0)), k.num(k.i32, "0"));
            default:
                break;
        }
        return k.yes();
    };
    const char* const top {ok ? "1" : "2"};
    Function* f {k.fn("f", k.vd, mode == 2 ? std::vector<Kit::P> {{"j", k.i32}} : std::vector<Kit::P> {})};
    std::vector<const Stmt*> body;
    if (mode == 2)
    {
        k.req(f, k.land(k.ge_c(k.F(f, 0), k.i32, "0"), k.le_c(k.F(f, 0), k.i32, top)));
        const Expr* e {read(k.F(f, 0), false)};
        k.req(f, e);
        if (!ok)
        {
            k.fail("out-of-bounds", e->a->loc);
        }
    }
    else
    {
        Var* i {k.local(f, "i", k.i32)};
        std::vector<Clause> inv {k.cl(k.land(k.ge_c(k.v(i), k.i32, "0"), k.le_c(k.v(i), k.i32, ok ? "2" : "3")))};
        std::vector<const Stmt*> b;
        if (mode == 0)
        {
            const Expr* e {read(k.v(i), false)};
            const Clause c {k.cl(k.lor(k.ge_c(k.v(i), k.i32, ok ? "2" : "3"), e))};
            inv.push_back(c);
            if (!ok)
            {
                // the bound of each index, on entry and after a step: the first index fails after the step that reaches 2
                k.fail_only("out-of-bounds", e->a->loc, shape == Ro7Shape::Matrix ? 4U : 2U, 1U);
            }
        }
        else
        {
            const Expr* e {read(k.v(i), true)};
            const Stmt* c {k.chk(e)};
            b.push_back(c);
            if (!ok)
            {
                // of a matrix in code the first index is the row's: the decay `&M[i][0]` forms the row and reports it
                if (shape == Ro7Shape::Matrix)
                {
                    k.fail_only("out-of-bounds", e->a->a->a->loc, 2U, 0U);
                }
                else
                {
                    k.fail("out-of-bounds", e->a->loc);
                }
            }
        }
        b.push_back(k.asg(i, k.add(k.v(i), k.num(k.i32, "1"))));
        body.push_back(k.decl(i, k.num(k.i32, "0")));
        body.push_back(k.whl(k.lt(k.v(i), k.num(k.i32, ok ? "2" : "3")), std::move(inv),
                             {k.cl(k.sub(k.num(k.i32, ok ? "2" : "3"), k.v(i)))}, k.blkc(std::move(b))));
    }
    f->body = k.blkc(std::move(body));
    k.done(f);
}

void define_ro7_lowering()
{
    const std::pair<const char*, Ro7Shape> shapes[] {{"bool", Ro7Shape::Bool},     {"enum", Ro7Shape::Enum},
                                                     {"ptr", Ro7Shape::Ptr},       {"struct", Ro7Shape::Struct},
                                                     {"matrix", Ro7Shape::Matrix}, {"members", Ro7Shape::Members}};
    const std::pair<const char*, const char*> modes[] {
        {"", "verifies"},
        {"_wrong_check", "a negation checked in `f` fails"},
        {"_wrong_invariant", "a negation in a loop's invariant fails on entry"},
        {"_wrong_ensures", "a negation in `ensures` fails"},
        {"_vacuity", "check(false) at the end of `f` and of `main` fails"},
        {"_keeps_at_return", "a callee that keeps a share: `f` does not give the group back"},
        {"_keeps_at_call", "a callee that keeps a share: the rows of the call of `f` fail"}};
    for (const auto& [name, shape] : shapes)
    {
        for (int mode {0}; mode < 7; ++mode)
        {
            lc("ro7_" + std::string(name) + modes[mode].first, modes[mode].second,
               [shape = shape, mode](Kit& k)
               {
                   ro7_program(k, shape, 1, mode);
               });
        }
        // two and three blocks in one holder: one liveness row for each block (two or more for one block make a method vacuous)
        for (int blocks {2}; blocks <= 3; ++blocks)
        {
            for (const int mode : {0, 4})
            {
                lc("ro7_" + std::string(name) + std::to_string(blocks) + modes[mode].first, modes[mode].second,
                   [shape = shape, blocks, mode](Kit& k)
                   {
                       ro7_program(k, shape, blocks, mode);
                   });
            }
        }
        lc("ro7_" + std::string(name) + "_zeros", "a block without a listed element: every cell is zero",
           [shape = shape](Kit& k)
           {
               ro7_program(k, shape, 1, 0, true);
           });
    }
    const std::pair<const char*, Ro7Shape> indexed[] {
        {"struct", Ro7Shape::Struct}, {"matrix", Ro7Shape::Matrix}, {"members", Ro7Shape::Members}};
    const char* const where[] {"invariant", "code", "contract"};
    for (const auto& [name, shape] : indexed)
    {
        for (int mode {0}; mode < 3; ++mode)
        {
            for (const bool ok : {true, false})
            {
                lc("ro7_" + std::string(name) + "_index_" + where[mode] + (ok ? "" : "_fail"),
                   ok ? "an index inside the array" : "an index one past the end",
                   [shape = shape, mode, ok](Kit& k)
                   {
                       ro7_bounds(k, shape, mode, ok);
                   });
            }
        }
    }
}

} // namespace

// ---- the freeze of rows and of structures (record 0078 item 2, S15 Part A, il-analyst-l) ----

// The element of a frozen array, one per clause shape of `fz_sarr_<E>`
enum class Fz7
{
    Cell,   // struct P { int x; int y; }: a scalar leaf, two families
    Nested, // struct N { struct I { int y; } in; }: a nested leaf
    Arr,    // struct A { int a[2]; }: an array member, a second binder
    Row     // int[2]: the row of a matrix
};
size_t fz7_leaves(Fz7 e)
{
    return e == Fz7::Cell ? 2U : 1U;
}
Type fz7_element(Kit& k, Fz7 e)
{
    switch (e)
    {
        case Fz7::Cell:
            return k.st(k.strukt("P", {{"x", k.i32}, {"y", k.i32}}));
        case Fz7::Nested:
            return k.st(k.strukt("N", {{"in", k.st(k.strukt("I", {{"y", k.i32}}))}}));
        case Fz7::Arr:
            return k.st(k.strukt("A", {{"a", k.prog.array_of(k.i32, 2U)}}));
        case Fz7::Row:
            break;
    }
    return k.prog.array_of(k.i32, 2U);
}
// The address of the frozen array `v` (a top array) or of its array member (`member`: `struct H { E v[2]; } h`), element `i`, cell `j` of the element
const Expr* fz7_cell(Kit& k, Fz7 e, bool member, const Var* v, int i, int j)
{
    const auto n = [&](int x)
    {
        return k.num(k.i32, std::to_string(x));
    };
    // a row of a matrix member is indexed without the array's decay, as code writes `h.v[i][j]`
    const Expr* el {!member         ? k.b.elem_addr(k.addr(v), n(i), k.at())
                    : e == Fz7::Row ? k.b.elem_addr(k.mem(k.addr(v), 0), n(i), k.at())
                                    : ro7_elem(k, k.mem(k.addr(v), 0), n(i), true)};
    switch (e)
    {
        case Fz7::Cell:
            return k.mem(el, j);
        case Fz7::Nested:
            return k.mem(k.mem(el, 0), 0);
        case Fz7::Arr:
            return ro7_elem(k, k.mem(el, 0), n(j), true);
        case Fz7::Row:
            break;
    }
    return ro7_elem(k, el, n(j), true);
}
// the cells of an element that the program stores (its initialization), in order
int fz7_width(Fz7 e)
{
    return e == Fz7::Nested ? 1 : 2;
}
std::string fz7_value(int i, int j)
{
    return std::to_string((i * 10) + j + 1);
}

// What the program does (`mode`):
//   0 verifies: every cell is read back after the freeze, in a loop, and after it
//   1 a store into the last cell after the freeze fails (`permission`)
//   2 a callee keeps a share of the first cell: the exit does not find the half (`lifetime`)
//   3 `check(false)` behind the exit fails (vacuity, the freeze and the exit)
void fz7_program(Kit& k, Fz7 e, bool member, int mode)
{
    const Function* keep {mode == 2 ? cof_callee(k, "keep", AtomKind::Reads, false) : nullptr};
    Function* f {k.fn("f", k.vd)};
    const Type element {fz7_element(k, e)};
    const Type array {k.prog.array_of(element, 2U)};
    Var* v {member ? cof_cell(k, f, "h", k.st(k.strukt("H", {{"v", array}}))) : cof_cell(k, f, "a", array)};
    std::vector<const Stmt*> s {k.decl(v, nullptr)};
    const int width {fz7_width(e)};
    for (int i {0}; i < 2; ++i)
    {
        for (int j {0}; j < width; ++j)
        {
            const Stmt* st {k.store(fz7_cell(k, e, member, v, i, j), k.num(k.i32, fz7_value(i, j)))};
            s.push_back(i == 1 && j == width - 1 ? cof_fz(k, st, v) : st);
        }
    }
    const auto check_all = [&]
    {
        for (int i {0}; i < 2; ++i)
        {
            for (int j {0}; j < width; ++j)
            {
                s.push_back(k.chk(k.eq_c(k.deref(fz7_cell(k, e, member, v, i, j)), k.i32, fz7_value(i, j))));
            }
        }
    };
    if (mode == 0)
    {
        check_all();
        Var* n {k.local(f, "n", k.i32)};
        s.push_back(k.decl(n, k.num(k.i32, "0")));
        s.push_back(k.whl(k.lt(k.v(n), k.num(k.i32, "2")), {k.cl(k.range(k.v(n), k.i32, "0", "2"))},
                          {k.cl(k.sub(k.num(k.i32, "2"), k.v(n)))},
                          k.blk({k.asg(n, k.add(k.v(n), k.num(k.i32, "1")))})));
        check_all();
    }
    const std::string msg {std::string("but `") + (member ? "h" : "a") + "` is a `const` object"};
    if (mode == 1)
    {
        const Stmt* w {k.store(fz7_cell(k, e, member, v, 1, width - 1), k.num(k.i32, "9"))};
        k.fail("permission", w->loc, 1U, "", msg);
        s.push_back(w);
    }
    if (mode == 2)
    {
        s.push_back(k.es(k.call(keep, {fz7_cell(k, e, member, v, 0, 0)})));
    }
    const SrcLoc open {k.at()};
    const SrcLoc close {k.at()};
    if (mode == 2)
    {
        // the marked rows of each leaf family (value, flags), then the liveness row; the first ends the path: the lent cell is of the first family's values
        k.fail_only("lifetime", close, (2U * fz7_leaves(e)) + 1U, 0U);
    }
    std::vector<const Stmt*> top {k.b.block(std::move(s), open, close)};
    if (mode == 3)
    {
        const Stmt* c {k.chk(k.no())};
        k.fail("check", c->loc);
        top.push_back(c);
    }
    f->body = k.blkc(std::move(top));
    k.done(f);
    cof_count(k, "\n  fz_sarr_", 1U);
    cof_count(k, "method fz_sarr_", 1U);
    // the one exit's row for each leaf family over every cell
    cof_count(k, ".v_int) == (write / 2))\n", fz7_leaves(e));
}

// `int g(const struct H h)`, `struct H { struct P v[2]; }`: the parameter's copy is frozen right after its copy-in; with `store`, a store into it fails
void fz7_param(Kit& k, bool store)
{
    const Type element {fz7_element(k, Fz7::Cell)};
    StructType* H {k.strukt("H", {{"v", k.prog.array_of(element, 2U)}})};
    Function* g {k.fn("g", k.vd, {{"h", k.st(H)}})};
    cof_param(g, 0);
    const Var* h {g->param_var(0)};
    Var* e {k.local(g, "e", k.i32)};
    const auto leaf = [&](int i)
    {
        return k.mem(ro7_elem(k, k.mem(k.addr(h), 0), k.num(k.i32, std::to_string(i)), true), 1);
    };
    std::vector<const Stmt*> b {k.decl(e, k.deref(leaf(1))), k.chk(k.eq(k.deref(leaf(1)), k.v(e)))};
    if (store)
    {
        const Stmt* w {k.store(leaf(0), k.num(k.i32, "9"))};
        k.fail("permission", w->loc, 1U, "", "but `h` is a `const` object");
        b.push_back(w);
    }
    g->body = k.blkc(std::move(b));
    k.done(g);
    cof_count(k, "method fz_sarr_", 1U);
    cof_count(k, ".v_int) == (write / 2))\n", 2U);
}

// two exits: a `return` in a branch behind the freeze and the block's end; with `keep`, the lend in the branch: its exit does not find the half
void fz7_exits(Kit& k, bool keeps)
{
    const Function* keep {keeps ? cof_callee(k, "keep", AtomKind::Reads, false) : nullptr};
    Function* f {k.fn("f", k.vd, {{"n", k.i32}})};
    Var* a {cof_cell(k, f, "a", k.prog.array_of(fz7_element(k, Fz7::Cell), 2U))};
    a->zero_filled = true;
    std::vector<const Stmt*> branch;
    if (keeps)
    {
        branch.push_back(k.es(k.call(keep, {fz7_cell(k, Fz7::Cell, false, a, 0, 0)})));
    }
    const Stmt* ret {k.ret(nullptr)};
    if (keeps)
    {
        k.fail_only("lifetime", ret->loc, 5U, 0U);
    }
    branch.push_back(ret);
    f->body =
        k.blkc({cof_fz(k, k.decl(a, nullptr), a), k.iff(k.eq_c(k.pv(f, 0), k.i32, "0"), k.blkc(std::move(branch))),
                k.chk(k.eq_c(k.deref(fz7_cell(k, Fz7::Cell, false, a, 1, 1)), k.i32, "0"))});
    k.done(f);
    // two exits, a row for each of the two leaf families
    cof_count(k, ".v_int) == (write / 2))\n", 4U);
}

// a loop behind the freeze whose body stores into the array
void fz7_loop_store(Kit& k)
{
    Function* f {k.fn("f", k.vd)};
    Var* a {cof_cell(k, f, "a", k.prog.array_of(fz7_element(k, Fz7::Row), 2U))};
    a->zero_filled = true;
    Var* n {k.local(f, "n", k.i32)};
    const Stmt* w {k.store(fz7_cell(k, Fz7::Row, false, a, 1, 1), k.num(k.i32, "9"))};
    k.fail("permission", w->loc, 1U, "", "but `a` is a `const` object");
    f->body = k.blkc(
        {cof_fz(k, k.decl(a, nullptr), a), k.decl(n, k.num(k.i32, "0")),
         k.whl(k.lt(k.v(n), k.num(k.i32, "2")), {k.cl(k.range(k.v(n), k.i32, "0", "2"))},
               {k.cl(k.sub(k.num(k.i32, "2"), k.v(n)))}, k.blk({w, k.asg(n, k.add(k.v(n), k.num(k.i32, "1")))}))});
    k.done(f);
}

void define_fz7_cases()
{
    const auto c = [](const std::string& name, const std::string& what, Fz7 e, bool member, int mode)
    {
        lc(name, what,
           [=](Kit& k)
           {
               fz7_program(k, e, member, mode);
           });
    };
    const struct
    {
        Fz7 e;
        const char* name;
        const char* what;
    } shapes[] {{Fz7::Cell, "cell", "a structure of two cells"},
                {Fz7::Nested, "nested", "a structure with a nested structure"},
                {Fz7::Arr, "array", "a structure with an array member"},
                {Fz7::Row, "row", "a row"}};
    for (const auto& s : shapes)
    {
        for (const bool member : {false, true})
        {
            const std::string name {std::string("fz7_") + (member ? "member_" : "") + s.name};
            const std::string what {std::string(member ? "a frozen array member" : "a frozen array") + " of " + s.what};
            c(name, what + ": given up to the half, its values kept, its exit at the half", s.e, member, 0);
            c(name + "_store", what + ": a store after the freeze has no `write`", s.e, member, 1);
        }
    }
    c("fz7_cell_kept", "a share a callee keeps is not there at the exit", Fz7::Cell, false, 2);
    c("fz7_member_row_kept", "nor of a frozen structure", Fz7::Row, true, 2);
    c("fz7_cell_vacuity", "`check false` behind the exit fails", Fz7::Cell, false, 3);
    c("fz7_member_array_vacuity", "`check false` behind the exit fails", Fz7::Arr, true, 3);
    lc("fz7_param", "a `const` parameter's copy with an array of structures is frozen",
       [](Kit& k)
       {
           fz7_param(k, false);
       });
    lc("fz7_param_store", "a store into it fails",
       [](Kit& k)
       {
           fz7_param(k, true);
       });
    lc("fz7_exits", "two exits behind the freeze, each at the half",
       [](Kit& k)
       {
           fz7_exits(k, false);
       });
    lc("fz7_exits_kept", "the branch's exit does not find the half a callee kept",
       [](Kit& k)
       {
           fz7_exits(k, true);
       });
    lc("fz7_loop_store", "a loop behind the freeze holds the half: a store in its body fails",
       [](Kit& k)
       {
           fz7_loop_store(k);
       });
}

void define_ro7_cases()
{
    define_rosa_accepted();
    define_rosa_refused();
    define_rosaf_refused();
    define_ro7_lowering();
    define_rosaf_accepted();
    define_fz7_cases();
}
