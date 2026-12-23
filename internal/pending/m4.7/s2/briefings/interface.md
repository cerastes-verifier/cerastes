# Part A's VIR interface (il-analyst writes it in `src/vir/vir.h`, `vir.cpp` first; edg-backend builds on it)

Written by the orchestrator from record 0076 items 1 to 7 and the surveys. The il-analyst may change a name or a detail
where the code asks for it; it then says so in `$S/interface-notes.md` (the one place both agents read for changes) and
the edg-backend follows. What may not change without the orchestrator: the properties marked (P).

```cpp
struct FnType   // a function type K (record 0076 items 1, 2, 5); owned by the Program, compared by identity, never by shape
{
    int id;                    // <k>: 1, 2, ... in the order of creation; the stem `fnptr_call_<k>`, `fnptr_ext_<k>`
    std::string c_name;        // K as a message names it (`int (int)`; from Part B the typedef's name)
    SrcLoc loc;                // where the type is first spelled (Part B: the typedef's declaration)
    Type ret; std::vector<Param> params;   // K's signature, without the pointer
    const IntType* value_type; // the IntType (is_fn) of a pointer to K
    struct Implementer { const Function* f; int number; SrcLoc site; };   // site: the first conversion to K in source order
    std::vector<Implementer> implementers;
    Function* call; Function* ext;         // the dispatcher and the trusted method (null: K has no implementer and no call)
};
```
- `IntType` gains `is_fn` and `const FnType* fn`. (P) An `is_fn` type is never `is_enum`; it has no bounds; reading them
  (`dec::range_of`, `range_check`, `leaf_range`, ...) is an internal error, not a silent "no range". Type equality is
  identity of the `IntType`, as an enumeration's is.
- `Program::add_fn_type(...)` creates K (never interned: the encoder interns plain types by signature, item 1);
  `Program::fn_types()`.
- `Program::fn_convert(FnType*, const Function* f, SrcLoc site)` registers `f` as an implementer of K and returns `f`'s
  number: one positive number per function for the whole Program, whatever the types (item 2). The site kept is the first
  in source order (the encoder reads bodies in order; the earlier position wins if they arrive out of order).
- The value of a designator: a `Const` of the `is_fn` type whose `value` is the number (`Builder::fn_value(K, f, loc)`
  with `c_text` the spelling `inc`); null is the `Const` "0" (`Builder::fn_null`). (P) `check_program` refuses a `Const`
  of an `is_fn` type whose value is neither 0 nor the number of an implementer of exactly that K, wherever it stands
  (contracts, bodies, invariants).
- The dispatcher and the trusted method are ordinary `vir::Function`s of the Program with `const FnType* fn_dispatch`
  resp. `fn_ext` set. Parameters: K's, then `fp` of K's `value_type`. (P) `check_program` states and checks their whole
  shape: `ext` has no body, a trusted reason of exactly the record's text, K's clauses and nothing else; `call` has the
  same clauses plus one more `requires` entry `fp != NULL` marked as such (its own `Clause` flag: its row is category
  `null-dereference` at the call, item 6), and a body of exactly item 5's chain, one branch per implementer in the
  order of `implementers`, the last statement the call of `ext` of the same K. An implementer without a branch, or a
  branch without an implementer, is refused: this is the backstop of "the dispatcher is complete".
- A branch is a `Stmt::Kind::If` with `const Function* fn_impl` and `SrcLoc fn_site` set. While its `then_body` is
  lowered, every map entry but an `internal` one gets category `function-type`, position `fn_site`, and the message
  "`f` does not satisfy `K`: [<category>] <the row's own message>" (item 5; the note is the row's own, or the function's
  declaration where the row has none). Everything of the dispatcher outside a branch is `internal`.
- A call through a pointer is an ordinary `Expr::Kind::Call` of `K.call` with the pointer as its last argument.
- The dispatcher's body is written at the completion point (item 7), after the last body is read; calls of it may be
  built earlier (the `Function*` exists from the first call or conversion on).
- Refused in `check.cpp` as well as in the encoder: `is_fn` in every operator but `==`, `!=`, `ToBool`, `?:` with arms of
  one type; ordering; conversion to or from (`Cast`/conversion nodes); arithmetic; index, count, offset; `switch`; bound
  variable; a parameter, result or local of a `pure` function, predicate, getter or lemma; a sequence element; a ghost
  local; a measure; a marker, `owning`, `not_invalidating`; and, until its part lands, a structure member, a global, a
  `static` local, an address-taken local, a pointee, an array element, a function's result (each refusal its own
  function, so that Parts C and R open them one by one).
