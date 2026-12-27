# S15 session 2: the VIR of the read-only scalar and structure (il-analyst-V; Parts G1 and G2 share this text)

Line numbers: `s15` at 9e83b3fe0d, before any edit of this session. [R] = read in code; [I] = inferred, nothing built or run.

## 0. The answer
**No new VIR kind, no new field, no new walker.** A read-only scalar or structure is a `Global` (`vir.h:1069`) with `read_only = true` (`:1116`), named by `GlobalAddr`. [R]

## 1. The fields edg-backend sets (both kinds)
`id`, `c_name`, `loc`, `c_type_name`, `owner` (null: global; the function: `static` local), `read_only = true` (set once, by the encoder), `owning = false`, `ref_to_uninit = false`.

### 1a. Scalar (Part G1): `type` is Bool, Int (enumerations, characters included) or a function pointer (an Int type with `is_fn`)
| Field | Value |
|---|---|
| `init_kind` | `GlobalInit::Value` only. **Never `Unknown`**, whatever the linkage (the escape and linkage passes, `make_unknown`, must not reach it) |
| `value` | the decimal value; "0"/"1" for bool; for a function pointer the text `FnRules::fn_initial` accepts |
| `init` | the initializer as written (closed, call-free, exactly `type`; for a function pointer a `Const` of that type). **It may be null only when `value` is "0"** (`global_value`, `fn_initial` refuse null with another value [R]) |
| `target`, `leaves`, `elems`, `rest` | null, empty, empty, `Zero` |

A **data pointer** `const` object (`int *const p`) is NOT a read-only scalar here (Part P): K1 refuses it.
The named constant stays (`add_named_const`, record 0017): folded uses are unchanged; the `Global` exists only where the address is taken. A `static const` scalar local: the function's local named constant, plus, when the address is taken, a `Global` with `owner`. [I] `NamedConst::init` and `Global::init` would both be checked by the prologue (same position, possibly twice): edg-backend and il-analyst-L look at the Viper.

### 1b. Structure (Part G2): `type` is a Struct
`init == nullptr`, `target == nullptr`, `elems` empty; `init_kind` and `value` unused (default). `leaves`: one `GlobalLeaf` per leaf of `struct_object_leaves(*type.struct_type)`, in that order (nested structures flattened, an array member ONE leaf):
| Leaf type | `kind` | Fields |
|---|---|---|
| bool, integer, enumeration, function pointer | `Value` | `value`, `init` (same null rule as 1a) |
| data pointer, null | `Null` | |
| data pointer, a global's address | `Addr` | `target`: a Global that is NOT read-only (a read-only target is K12's refusal, Part P) |
| array of integers or characters | `Value` (mirrors the rest) | `elems`: the listed prefix, each `Value`; `rest = Zero` |
**`Unknown` anywhere, `rest = Unknown`, a matrix, an array member of structures / bool / enumeration / pointers, an owning member: refused by K1.** (A leaf the braced list leaves out is a known zero or null.)

## 2. Every VIR expression that may name the block (everything else stays refused)
`K` = `GlobalAddr` of a read-only scalar; `S` = of a read-only structure; `M(S)` = a chain of one or more `MemberAddr` over `GlobalAddr(S)` and nothing else (no load, no element step below a member). `ReportAt` is transparent everywhere.

| # | VIR | Where | Part |
|---|---|---|---|
| 1 | `Deref(K)` | any expression ro_use_ok allows (code, `check`, invariant, measure, contract) | G1 |
| 2 | bare `K` as `Call::args[j]` | K5: the callee owns nothing of parameter j | G1 |
| 3 | bare `K` as the value of `Decl`/`Assign` of a pointer local that is no cell and no ghost | | G1 |
| 4 | `Binary(Eq or Ne, K, Null)`, either order | the null test; not in a `requires`/`ensures` | G1 |
| 5 | `Deref(M(S))`, the member a scalar leaf (bool, integer, enumeration, pointer, function pointer) | as 1 | G2 |
| 6 | `Deref(ElemAddr(M(S) of an array member, e))`, `Subscript` or `Add` form | `g.a[i]` | G2 |
| 7 | bare `S`, `M(S)`, or row 6's `ElemAddr` (the decay `g.a` is `ElemAddr(M(S), 0)` [R encode.cpp:3424-3458]) as a call argument or a pointer local's value | as 2, 3 | G2 |
| 8 | `Binary(Eq or Ne, S or M(S), Null)` | as 4 | G2 |
| 9 | `M(S)` as `ArrayCopy`'s SOURCE (`Stmt::expr`) | a whole-structure copy [R encode.cpp:44541-44546] | G2 |

- **A structure value read whole** has no node of its own: the encoder expands it (copy: `Decl tmp = Deref(M(S))` per cell leaf, then row 9 per array member [R 44503-44546]; by-value argument, return: `Aggregate` of rows 5 and 6 with constant indices [R 33087-33128]). `Deref(S)` of struct type stays refused.
- **A pointer local holding the address** is an ordinary `Local`; reads through it name no `GlobalAddr`. Unchanged.
- **Refused and staying refused** (not exhaustive: the rule is the table): `ElemAddr(K, e)` and `ElemAddr(S, e)` (no arithmetic on a scalar's or structure's address by name); `K == p`, `K == K`; a `?:` arm; `Store`/`StoreE`/`ArrayZero`/`ArrayCopy` destination; `Return` of the address; storing it; an `Atom` (any kind); `Old`, a quantifier, an `Apply` argument, `decreases`; a `pure` function, predicate, lemma; `main`'s or a bodiless function's contract; a global's initial value (`target`); a string root (`StrArg::root`: arrays only).

## 3. Holders (both kinds; no change in `vir.cpp`)
`read_only_holders(p)`: every function with a body, not `pure`/predicate/lemma, whose body (invariants, measures, keeps conditions included), `requires_` or `ensures_` holds `GlobalAddr(g)` with `g.read_only`, plus the closure over `Call` callees; the entry holds every read-only global. It walks `a`, `b`, `c`, `args`, `str_args`, so `MemberAddr` and `Aggregate` chains are found. [R vir.cpp:5741-5900] One group per block is held by exactly these.
**For edg-backend:** a use the encoder folds to a constant names no block and makes no holder.

## 4. What check_program will say (mine)
K1: `ro_k1` accepts 1a (G1) and 1b (G2) beside the two array shapes; its message names the shapes. K2: `ro_walk` as table 2. K3, K4, K6 to K10, K12 unchanged in code and text ("the address of a read-only block outside a read, a call argument or a pointer local's value" gains ", or a null test"; a self-test that matches K2's text by the old substring still matches its first words).
K5 gains: the owning atom's subject is read through `MemberAddr` and `ElemAddr` down to the formal (`owns(p->x)`, today only `owns(*p)` matches: needed for S).
Why the same rules hold for a scalar as for an array: the block is one cell at `write / 2` held by every namer, so (K5) no callee can be given `write` of it; (K12) a pointer stored in static storage would be read back where no holder is derived (Part P relaxes it); (K3) no store has `write`, and the refusal is the earlier, named one.

## 5. Silent traps: places in `check.cpp` / `vir.cpp` that assume a read-only global is an array
| Place | What | For a scalar |
|---|---|---|
| `check.cpp:13015-13068` `ro_k1` | the only site that tests `read_only` with `type.is_array()` and dereferences `type.element` | refuses (loud); to be extended |
| `check.cpp:13153-13166` `ro_walk`, `ElemAddr` | accepts `ElemAddr` over ANY read-only global under Read/Arg | **silent**: would accept `ElemAddr(K, e)`; needs `is_array()` |
| `check.cpp:13146-13152` `ro_walk`, `GlobalAddr` | `Root` accepts any read-only global | **silent**: needs `is_array()` |
| `check.cpp:13170` `Deref` -> `Read` | `GlobalAddr` under `Read` is refused today | loud; row 1 |
| `check.cpp:13102-13132` `ro_owns_param` | matches a bare `Formal` subject only | **silent** for structures: `owns(p->x)` is not seen (the lowering's `write` row still fails: fail closed) |
| `check.cpp:13294-13320` `ro_stmt`, `ArrayCopy` | the source is walked with `No` | loud; row 9 |
| `vir.cpp:5291` | a read-only `static` local is exempt from escape atoms | holds for a scalar: it has no atom either [I] |
Every other `read_only` test (`check.cpp:2496, 12992, 13339, 13364, 14474`; `vir.cpp:5747, 5865`; `vir.h:1516`) is type-blind and right for all kinds. [R] No other site in `vir.cpp` dereferences the element type of a global on a path that only a read-only one takes [R grep of `read_only`]. `lower.cpp`'s sites (`HeldGroup`'s `*g.type.element`, `program_start`'s branch order) are il-analyst-L's: `internal/pending/s15/planning/survey-lowering.md` section 2.

## 6. Open, not mine (stated so nobody assumes them)
- T-A (`address_taken` on a named constant; whether `g.x` is folded): IL evidence, edg-backend / il-analyst.
- A write through `*(int *)&K` written directly is the encoder's refusal before lowering (record 0078 item 13); through a pointer local it is `permission` from the lowering.
