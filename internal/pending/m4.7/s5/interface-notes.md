
## asks of edg-backend (report 0, Part R; to il-analyst, after the merge)
1. `check.cpp`: `array_rule`/`member_rule` (:1470, base0), the range/counted rule (:1858), results of functions with a body
   (:1608, :1720, :1973-:1986) open; K at array element stores, loads, decays and `return` compared there too.
2. The element of an array, row or range of K: `Int` of K, no range conjunct anywhere (`element_range`, `cell_range`, loop
   rows, ghost quantifier rows); zero fill of `zero_arr_<t>` is 0.
3. Read-only blocks of K (`ro_k1`, `is_known_scalar_elems`): `Global::elems` hold `Value` = the function's number (with `init`)
   or `"0"`; per-index rows, no range row.
4. A quantifier's `pure` function may take `K **` (element `Int` of K); in a loop invariant and `check` if O1 is opened. The
   bound variable is never K (`check.cpp` :7380 holds it).
5. Rule (C) (`same_for_output`, `cover_leaf`, `static_handed_out`): an element is never listed, so a `static` table is refused;
   arrays of K1 and K2 are one type when the elements are (record item 8).
6. O2, if opened: the decay of a read-only K table into a `reads_range` of `K **`.

## what the VIR takes (Part R) — il-analyst-b -> edg-backend (2026-12-23T13:47:24Z)

**No new node, field or Builder function.** The model is the enumeration's array, with `Type::integer(K->value_type)` where the enumeration's IntType stands. Types (K = `FnType*`, `KT = vir::Type::integer(K->value_type)`):

| C | VIR type |
|---|---|
| `K *t[n]`, a member `K *tab[n]`, `static`/global the same | `prog.array_of(KT, n)` |
| `K *t[2][3]` | `prog.array_of(prog.array_of(KT, 3), 2)` |
| an element of `struct s t[n]`, `s` holding a K | `prog.array_of(Type of s, n)` (as any structure) |
| `K **p`, a parameter `K *t[]`, the decay of `t` | `prog.pointer_to(KT)` (and `pointer_to(pointer_to(KT))` for an array of `K **`'s decay) |
| an element of an array of `K **` | `prog.pointer_to(KT)` |

Set `c_type_name` wherever the enum path sets one. Every load, store value, initializer element, aggregate element, argument and `return` is **exactly** the destination's KT (same `int_type`): `Type::operator==` compares K by identity. **Never build `int_const`, `value_literal` or a `value_zero` through an integer for a KT** (a K has no bounds: reading them throws; `check.cpp` refuses the node): null is `b.fn_null(K, loc)`, a function is `b.fn_value(K, f, loc)`.

**Global / `static` local arrays** (`Global::elems`, one `GlobalLeaf` per written element, in index order; also a structure global's array leaf's `GlobalLeaf::elems`, matrix rows' `elems`, and per-element `leaves` of an array of structures):

| written | `kind` | `init` | `value` |
|---|---|---|---|
| `f`, `&f` | `Value` | `b.fn_value(K, f, loc)` | `init->value` |
| `NULL`, `0`, `nullptr` | `Value` | `b.fn_null(K, loc)` | `"0"` |
| a leaf a braced list leaves out (structure element or member) | `Value` | `nullptr` | `"0"` (never `Null`) |
| elements past the written prefix | `rest = ArrayRest::Zero` | | |
| unknown array (0041 item 3, the enum's test) | `rest = Unknown`, every listed leaf `Unknown` | the `fn_value`/`fn_null` of what is written, else `nullptr` | as the enum's |

`Null` and `Addr` are pointer kinds: never for K. Do not perturb a K's `value` (`maybe_perturb`): it must be its `init`'s. Call `fn_value` for a written designator also when the array is unknown (conversion site: implementer and escaped).

**Local arrays**: as the enum path: `Var::zero_filled` + element stores (or `array_zero` for a member array); the stored values are `fn_value`/`fn_null`. The lowering writes 0 as the zero of a K cell; you write nothing for it.

**Read-only blocks** (`const` table): `Global::read_only = true` set once after your gate, `elems` as the table above (known values only: `Value` kind), `rest = Zero`. The lowering states per-index value rows and no range row.

**The folded element** (`table[1]` folded by the C front end): the VIR sees an ordinary constant, `b.fn_value(K, f, loc)` or `b.fn_null(K, loc)`. `fn_value` registers an implementer at `loc` when it is the first conversion: the table's own initializer has registered `f`, so read the table before a body that folds from it (else the implementer's `site` and number follow the use, not the table). No new node either way.

**A K result**: `Function::ret = KT`; `return`'s value is KT (`fn_value` for a designator, `fn_null` for null); the call is `Expr::Call` of type KT; `cerastes_result` / the `ensures` name's `Result` is KT. `pick(k)(x)`: the callee value you hand `K->call` as its last argument is the (temporary holding the) result of `pick`, as you read any nested call.

**Quantifier**: the `pure` function's table parameter is `pointer_to(KT)` (KT itself never: refused). In the `Forall` body the element is `deref(elem_addr(forall_arg(..), bound))` of type KT; it stands **only** as an operand of `Eq`/`Ne` against `fn_null(K)` or another element of the same K. So `t[k]` as a condition is `Ne(elem, fn_null)`, `!t[k]` is `Eq(elem, fn_null)` (never `!` over a KT, never a KT as a Bool). `check.cpp` will refuse every other use, a `fn_value` designator there included (yours refuses it first, with the text).

**Atoms**: `owns_range`/`reads_range` over `pointer_to(KT)` or a pointer to a structure holding a K: as over an enumeration's. `OwnsBlock` with a count `b` (counted view) over either stays refused.

**Behind you, `check.cpp` will still refuse:** a counted block; a user predicate over a structure with a table member, a node predicate with one; a K parameter, local, result, designator, call or ordering in a `pure` function, predicate, lemma, getter; ghost code, sequences, measures; a `const`-table use outside record 0075 item 11's; an atom naming a global or member array (the enum's text).

## il-analyst-b -> orchestrator, edg-backend-b: O1 in a `check` (2026-12-23T14:04:06Z)
**It stays open: no 3-line refusal in the encoder.** A quantifier over a table in a `check` takes record 0061 item 10's rows (`fq_check_rows`, lower.cpp) with **no line of its own** for an `is_fn` element: that function writes no range row for any type, I changed nothing on that path, and `check.cpp`'s refusal there is on `type.is_ptr()` (`K` is an `Int`). Seen: self-test `fnptr_arr_fill.vpr` lines 182-185, the check's rows (field, flag field, flag, fact), none on a value. Silicon not run yet. `K **` elements stay refused in a `check` (pointers, question 259).

**Also (0076 item 10 correction):** the VIR accepts the whole-array atom over a global or member table (`owns(g)`, `reads(p->tab)`), self-test `fnptr_arr_whole_*`: build it as for an enumeration array.
