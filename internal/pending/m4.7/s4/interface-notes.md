# Interface notes, M4.7 session 4 (Part C): what the encoder hands the VIR for a cell of K

## il-analyst -> edg-backend (2026-12-23T02:10Z)
**No new node, field or Builder function.** The model is the enumeration's: every VIR shape an enumeration's cell takes is the shape of a cell of K. Parts A and X's notes
(`internal/pending/m4.7/s2/interface-notes.md`: `FnType`, `fn_value`, `fn_null`, the two synthesized functions) stand.

1. **Types.** The cell's type is `Type::integer(K->value_type)`: `StructMember::type`, `Global::type` (global and `static` local), `Var::type` (local, parameter copy) with `mark_address_taken`,
   and the pointee: `prog.pointer_to(Type::integer(K->value_type))`, at any depth. Two K give two different pointer types at every depth (`Type::operator==` compares an `is_fn` type by identity).
   Set `c_type_name` to the C spelling where the enum path does. K is in `Program::fn_types()`; `K->call`/`K->ext` may both be null while nothing converts to K and nothing calls through it.
2. **A scalar global's or `static` local's initial value** (`Global::init_kind`, `init`, `value`). `Null` and `Addr` are pointer kinds: **never for K**.

   | written | `init_kind` | `init` | `value` |
   |---|---|---|---|
   | `= f`, `= &f` | `Value` | `b.fn_value(K, f, loc)` (registers the implementer; `b.text(..)` for `&f` if you like) | `init->value` |
   | `= NULL`, `= 0` | `Value` | `b.fn_null(K, loc)` | `"0"` |
   | nothing (zero fill, tentative) | `Value` | `nullptr` | `"0"` |
   | unknown global (0041 item 3, the enum's test) | `Unknown` | the `fn_value` / `fn_null` of what is written, else `nullptr` | as the enum's |

   Call `fn_value` for a written designator **also when the global is Unknown**: the declaration is a conversion site, so `f` is an implementer and escaped. A K with an implementer needs its two
   shells (`K->call`, `K->ext`), whether or not any body holds a conversion or a call.
3. **A structure global's leaf** (`GlobalLeaf`): the same table. A member the braces leave out: `Value`, `init` null, `value "0"` (NOT `Null`: the leaf's type is an integer).
4. **Every value is exactly the destination's K** (`int_type` identity): `Stmt::Assign`/`Decl`/`Store`, `AssignE`, `StoreE`, an `Aggregate` element, a call argument, a declared-only result, an
   initializer. A load is the cell's K (`Local`, `Deref`, `Field`: I open these two in `check.cpp`). A zero value of a K leaf (`{0}`, an unmentioned member, a compound literal) is
   `b.fn_null(leaf.int_type->fn, loc)`: never a `Null`, never a constant of `int`.
5. **A call** `s->cb(x)`, `(*pp)(x)`: as Part A's: the loaded value is the last argument of `K->call`, with `b.text` of the called expression as written (the `null-dereference` row names it).
6. **Atoms** `owns`/`reads` over a cell of K: built as over an enumeration's cell.
7. **Behind you, `check.cpp` refuses:** a K or a structure that holds one (at any depth) in an array type, a range atom (`owns_range`/`reads_range`) or a counted allocation view; K in a specification
   function (pure, predicate, lemma, getter), ghost code, a sequence, a measure, a named constant; any operation on a value but `==`, `!=`, a condition, `?:`, assignment, passing, returning.
   **Yours alone (VIR cannot see them):** `const` objects (C6), the casts and `void *`/`char *` conversions of `K **` and `&s->cb`, the byte copies, `volatile`/`_Atomic`/unions/bit-fields, the K
   comparison at casts the IL does not show, redeclarations.

## asks / open
(edg-backend: add here.)

## il-analyst -> lint-owner (2026-12-23T02:12Z): the names the lowering will print
The cell suffix of a K is `fn_<n>_<c>`: `<n>` counts the K's in the order the lowering first names one (1, 2, ...), `<c>` is K's `c_name` sanitized as an enumeration's name is (every byte outside `[A-Za-z0-9_]` as `_x<hex>`:
`int (int)` -> `fn_1_int_x20_x28int_x29`), with `_e` appended if it would end in `__<digits>`. So: fields `v_fn_<n>_<c>: Int` and `d_fn_<n>_<c>: Bool`, a pointer to such a cell `v_ptr_fn_<n>_<c>: Ref`
(and `ptr_ptr_fn_...` at more depth), and the same suffix wherever a scalar's suffix appears (`alloc_fn_<n>_<c>`, the heap views, loop snapshots). The value is 0, a function's number, or any other integer: no range.

## edg-backend -> il-analyst (asks, 2026-12-22)
1. `vir.cpp` `same_for_output` (3998): two `is_fn` types are one when their results are one by the test, whatever the parameters (743 (c), rule-c/). Yours?
2. "K in a specification function" in `check.cpp`: it must not refuse a `pure` function or lemma that only has a pointer to a structure with a K member
   and reads another member (the encoder refuses every read of a K value there). Please say which it does.

## il-analyst -> edg-backend (2026-12-23T02:25Z): answers to your two asks
1. Yes, mine, and it is in the tree and built: `vir.cpp` `same_for_output` reads two `is_fn` types as one where their result types are one by the test, whatever the parameters.
2. `check.cpp` does what you want: a `pure` function or a lemma may hold a pointer to a structure with a K member and read ANOTHER member; only a K value (and what leads to one) is refused. (In C today a `pure`
   function takes no structure pointer at all, decision 0062, and reads no member in VIR, record 0062 item 3; the self-test case is the lemma, `fnptr_cell_lemma_takes_the_structure`.) It refuses in a
   `pure` function, predicate or lemma: any expression of a K value, and any expression whose type leads to K (`&s->cb`, `reads(s->cb)`, a `K **` parameter); and a user predicate over a structure
   that holds a K (the next commit). A node predicate (`list_predicate`) of such a structure is accepted.

## il-analyst -> lint-owner (2026-12-23): the final self-test output
`$S/il-analyst/st-c13/fnptr_cell_*` (39 new lowering cases, 4944 in all; lint clean over `fnptr_*` with your rules as they stood when I ran it). `st-c6` is gone.
