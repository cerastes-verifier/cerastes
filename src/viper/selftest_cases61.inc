// (included by selftest.cpp) M4.5f3 Part A1 (record 0074 item 11): the plumbing of sequences, built before anything produces one.  `Type::Kind::Seq` (`operator==` compares elements, `str`), `LType::SeqInt`, the eight
// `Expr` kinds and their Builder functions.  check_program refuses each kind (Part A3 builds its rules), lowering reports an internal error at each.  Cases `seq_a1_*`; additions only: no existing case's output changes.
namespace {

const Expr* seq_a1_empty(Kit& k, Type elem)
{
    return k.b.seq_empty(k.prog.seq_of(elem), "cerastes_seq_empty(T)", k.at());
}
const Expr* seq_a1_one(Kit& k, const char* v)
{
    return k.b.seq_one(k.num(k.i32, v), "cerastes_seq_of(int, v)", k.at());
}

// One function `void f(void) { <e>; }` for each node kind, `e` built by `make`.
void seq_a1_node_case(const char* name, std::function<const Expr*(Kit&)> make)
{
    rc(std::string("seq_a1_rej_") + name, "a sequence expression, whose rules are not built yet",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(make(k))});
           k.done(f);
       });
    ru(std::string("seq_a1_raw_") + name, "a sequence expression reached lowering before Part A3",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(make(k))});
           k.done(f);
       });
}

void define_seq_plumbing_cases()
{
    seq_a1_node_case("empty",
                     [](Kit& k)
                     {
                         return seq_a1_empty(k, k.i32);
                     });
    seq_a1_node_case("one",
                     [](Kit& k)
                     {
                         return seq_a1_one(k, "1");
                     });
    seq_a1_node_case("len",
                     [](Kit& k)
                     {
                         return k.b.seq_len(seq_a1_empty(k, k.i32), k.u64, "cerastes_seq_len(s)", k.at());
                     });
    seq_a1_node_case("at",
                     [](Kit& k)
                     {
                         return k.b.seq_at(seq_a1_one(k, "1"), k.num(k.i32, "0"), "cerastes_seq_at(s, 0)", k.at());
                     });
    seq_a1_node_case("cat",
                     [](Kit& k)
                     {
                         return k.b.seq_concat(seq_a1_one(k, "1"), seq_a1_one(k, "2"), "cerastes_seq_concat(s, t)",
                                               k.at());
                     });
    seq_a1_node_case("take",
                     [](Kit& k)
                     {
                         return k.b.seq_take(seq_a1_one(k, "1"), k.num(k.i32, "1"), "cerastes_seq_take(s, 1)", k.at());
                     });
    seq_a1_node_case("drop",
                     [](Kit& k)
                     {
                         return k.b.seq_drop(seq_a1_one(k, "1"), k.num(k.i32, "1"), "cerastes_seq_drop(s, 1)", k.at());
                     });
    seq_a1_node_case("eq",
                     [](Kit& k)
                     {
                         return k.b.seq_eq(seq_a1_empty(k, k.i32), seq_a1_one(k, "1"), "s == t", k.at());
                     });

    // a node inside a `check` and inside a `?:` is reached too (the arm is the backstop, not the statement's kind)
    rc("seq_a1_rej_eq_in_check", "a sequence expression, whose rules are not built yet",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.chk(k.b.seq_eq(seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i32), "s == t", k.at()))});
           k.done(f);
       });
    // T1: two sequences of different element types are different types (the `?:` arms), spelled `cerastes_seq(T)`
    rc("seq_a1_rej_cond_arms_of_two_element_types",
       "the branches of `?:` have different types cerastes_seq(int) and cerastes_seq(long)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"c", k.i32}})};
           f->body = k.blk({k.es(k.cond(k.tb(k.pv(f, 0)), seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i64)))});
           k.done(f);
       });
    // `==` of two sequences is never the integer `Eq` (the one kind is SeqEq)
    rc("seq_a1_rej_integer_eq_of_sequences", "equality operands have types cerastes_seq(int) and cerastes_seq(int)",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd)};
           f->body = k.blk({k.es(k.eq(seq_a1_empty(k, k.i32), seq_a1_empty(k, k.i32)))});
           k.done(f);
       });
    // a sequence is no parameter, result or local until Part A3 (value_type refuses it; the gate is unchanged)
    rc("seq_a1_rej_parameter", "parameter 1 of 'f' is not a bool, an integer type or a pointer to one",
       [=](Kit& k)
       {
           Function* f {k.fn("f", k.vd, {{"s", k.prog.seq_of(k.i32)}})};
           f->body = k.blk({});
           k.done(f);
       });
}

int check_sequence_plumbing()
{
    int bad {0};
    auto expect = [&](bool ok, const char* what)
    {
        if (!ok)
        {
            std::fprintf(stderr, "FAIL (sequence plumbing) %s\n", what);
            ++bad;
        }
    };
    Kit k;
    const Type si32 {k.prog.seq_of(k.i32)};
    const Type si32b {k.prog.seq_of(k.i32)};
    const Type si64 {k.prog.seq_of(k.i64)};
    const Type su32 {k.prog.seq_of(k.u32)};
    expect(si32.is_seq() && !si32.is_int() && !si32.is_ptr() && !si32.is_array() && !si32.is_struct() &&
               si32.element != nullptr,
           "seq_of builds a Kind::Seq type with its element");
    expect(si32 == si32b && si32.element == si32b.element,
           "two seq_of(int) are one type and share the interned element");
    expect(si32 != si64 && si32 != su32 && !(si32 == si64),
           "T1: Seq(int) differs from Seq(long) and from Seq(unsigned int)");
    expect(si32 != k.i32 && si32 != k.bl && si32 != k.prog.pointer_to(k.i32) && si32 != Type::void_type(),
           "a sequence is no integer, bool, pointer or void");
    expect(si32.str() == "cerastes_seq(int)" && si64.str() == "cerastes_seq(long)", "Type::str spells cerastes_seq(T)");
    bool threw {false};
    try
    {
        k.prog.seq_of(k.bl);
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_of refuses a bool element");
    threw = false;
    try
    {
        k.prog.seq_of(k.prog.seq_of(k.i32));
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_of refuses a sequence element");
    threw = false;
    try
    {
        k.prog.seq_of(k.en("E", 32, true, "0", "2"));
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_of refuses an enumeration element");

    // the Builder functions and their types
    Function* f {k.fn("f", k.vd, {{"p", k.ptr(k.i32)}})};
    const Expr* e {seq_a1_empty(k, k.i32)};
    const Expr* one {seq_a1_one(k, "7")};
    const Expr* len {k.b.seq_len(one, k.u64, "len", k.at())};
    const Expr* at {k.b.seq_at(one, k.num(k.i32, "0"), "at", k.at())};
    const Expr* cat {k.b.seq_concat(e, one, "cat", k.at())};
    const Expr* take {k.b.seq_take(cat, k.num(k.i32, "1"), "take", k.at())};
    const Expr* drop {k.b.seq_drop(cat, k.num(k.i32, "1"), "drop", k.at())};
    const Expr* eqq {k.b.seq_eq(take, drop, "eq", k.at())};
    expect(e->kind == Expr::Kind::SeqEmpty && e->type == si32 && e->a == nullptr && e->b == nullptr &&
               e->c == nullptr && e->args.empty(),
           "seq_empty: kind, type, no operand");
    expect(one->kind == Expr::Kind::SeqOne && one->type == si32 && one->a != nullptr && one->b == nullptr &&
               one->c == nullptr,
           "seq_one: type is the sequence of the element's type, operand in a only");
    expect(len->kind == Expr::Kind::SeqLen && len->type == k.u64 && len->a == one && len->b == nullptr,
           "seq_len: the given size type, operand in a");
    expect(at->kind == Expr::Kind::SeqAt && at->type == k.i32 && at->a == one && at->b != nullptr && at->c == nullptr,
           "seq_at: the element type, operands in a and b");
    expect(cat->kind == Expr::Kind::SeqCat && cat->type == si32 && cat->a == e && cat->b == one,
           "seq_concat: the sequence's type, operands in a and b");
    expect(take->kind == Expr::Kind::SeqTake && take->type == si32 && drop->kind == Expr::Kind::SeqDrop &&
               drop->type == si32,
           "seq_take, seq_drop: the sequence's type");
    expect(eqq->kind == Expr::Kind::SeqEq && eqq->type.is_bool() && eqq->a == take && eqq->b == drop &&
               eqq->c == nullptr,
           "seq_eq: bool, operands in a and b");
    expect(e->c_text == "cerastes_seq_empty(T)" && len->c_text == "len",
           "the builders keep the site's spelling in c_text");

    // reads_heap: a sequence expression reads memory exactly when an operand does
    const Expr* rd {k.b.deref(k.F(f, 0), k.at())};
    const Expr* s_rd {k.b.seq_one(rd, "of(*p)", k.at())};
    expect(!reads_heap(*e) && !reads_heap(*one) && !reads_heap(*eqq) && !reads_heap(*len),
           "reads_heap: a sequence of constants reads no memory");
    expect(reads_heap(*s_rd) && reads_heap(*k.b.seq_len(s_rd, k.u64, "len", k.at())) &&
               reads_heap(*k.b.seq_eq(s_rd, e, "eq", k.at())) && reads_heap(*k.b.seq_concat(e, s_rd, "cat", k.at())) &&
               reads_heap(*k.b.seq_at(e, rd, "at", k.at())) && reads_heap(*k.b.seq_take(e, rd, "take", k.at())),
           "reads_heap: a sequence node over a Deref (in a or in b) reads memory");
    // same_pure_expr: fails closed (never equal), even to itself
    expect(!same_pure_expr(*one, *one), "same_pure_expr: a sequence node is never equal (fail closed)");

    // builders refuse an operand that is no sequence
    threw = false;
    try
    {
        k.b.seq_len(k.num(k.i32, "1"), k.u64, "len", k.at());
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    expect(threw, "seq_len refuses an operand that is no sequence");
    return bad;
}

} // namespace
