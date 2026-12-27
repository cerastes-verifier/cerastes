# What the lowering can write inside a user quantifier today (il-analyst-L, base 104d615009; reading + a scan of S/base/vpr)

L = src/vir/lower.cpp. Nothing was run but a read-only text scan of the baseline Viper (receivers of `.v_*`/`.d_*` under `forall q<j>` that name no binder).
T = a cell type suffix (int, uchar, bool, ptr_int, ptr_struct_..., enum_<n>_<name>, fn_<n>_<name>).

## What a body can read at all
check.cpp 10148-10156: every Deref in a quantifier function is `*a` or `a[e]` of a pointer ARGUMENT (no member, global, local, loaded pointer, call).
check.cpp 8506: no trailing argument reads memory, holds `old`, or names an address-taken local. So an argument never contributes a read.
So the only body reads naming no binder are `*a` and `a[e]` with e free of the bound variable (e may itself read: `a[b[0]]`, `a[*m]`), and `old` of them.
`check`: none (check.cpp ~8226-8231, encode.cpp 29068-29110; lowering internal error L16601).

## 1. Heap reads naming no binder
Corpus: three shapes only. `loc(block_of(p_a__N), offset_of(p_a__N) + res).v_int` (tests/memory/forall_unindexed_read.c c23 :55);
`loc(block_of(v_a__N), offset_of(v_a__N) + v_j__N).v_int` and `.d_int` (tests/memory/forall_max_index.c c++20 :84-85).

| # | mode | shape as printed | written at | corpus |
|---|---|---|---|---|
| R1 | method contract, `pf_` precondition lines (both CMode::Method: L38067), call rows, return | `loc(block_of(X), offset_of(X) + E).v_T` (`a[E]`), inside `ite(D, .., dummy)` chains, maybe under `old(..)` | contract_read L16866-16880 (elem_slot), L17245-17320 | only forall_unindexed_read (first shape) |
| R2 | same modes | `X.v_T` (`*a`: the pointer itself is the receiver) | L16906-16914 (`place_of(env,k)`) | none |
| R3 | loop invariant (value, flag row, framing assert) | `X.v_T`, `X.d_T` with X the pointer variable `v_a__N` / param copy (`*a`), or `loc(block_of(X), offset_of(X) + E).v_T/.d_T`; value `ite(places, read, dummy)`, flag `ite(places, X.d_T, false)` | fq_loop_read L16598-16613 -> inv_deref L7330 / inv_elem L6975 -> inv_read_at L7508 | `a[E]` none here; `*a` none |
| R4 | loop, named local or global array at a non-binder index | `loc(block_of(v_a__N or ga_..), offset_of(..) + E).v_T` under `ite(!(offset < 0 || len(block_of(..)) <= offset), .., dummy)`; flag row `ite(in, X.d_T, false)` | inv_elem L6975+ (named path, its last block) | forall_max_index |
| R5 | `f__wf` | NONE: reads are ghost variables `hv_..` / `hvq_..` | L17196-17260 | none |
| R6 | `check` | NONE (refused; args pure) | | none |

X at a CALL (R1/R2): only formals the bound variable subscripts are bound to locals (fq_base_formals L15921, L21704-21745). A pointer
argument read only as `*m` / `m[0]` keeps the actual's lowered term, the "temporary root": a variable (p_/v_/t__), `loc(GB_g(), 0)`,
`loc(member(..), k)` terms, `loc(block_of(Y), offset_of(Y) + K)` (actual `p + 1`), then `.v_T`. A field read as actual (`Y.v_ptr_T`) is NOT CONFIRMED.

Reads that are not body reads but also name no binder (contract modes), inside the framing chain's conditions of ANY read, class reads too:
| R7 | a cell site reached through a load: `Y.v_ptr_T == <read place>` (site's `c.recv`) | L16999-17028 | none |
| R8 | a heap-reading atom guard: the guard's own reads, themselves `ite(.., Y.v_T, dummy)` chains, under `old(..)` in an `ensures`/return | site_guard L13383-13440; refused in a loop (L13394) | none |
Loop framing conditions read no field: their terms are block_of/offset_of/len/parent_of/loc(member) and Perm locals. Note that an UNINDEXED read
(fq_class -1) is NOT excluded from agg/leaf places (L7683, L7694), so its disjuncts may hold `parent_of(..)` and `loc(member(..))` terms.

## 2. Boolean literals in an antecedent
| # | text | written at | corpus |
|---|---|---|---|
| A1 | `(D && false) ==> false`: flag row of an unindexed (L16612) or class (L16662) read in a loop invariant with no place | frame_flag_line L16462-16469; framing `false` at L7715 | forall_invariant_unframed_read (c++20 :45) |
| A2 | `(D && false) ==> old(false)`: flag row of `cerastes_old(a[k])` with no entry place. `old_` does not fold (lowered.cpp 131) | inv_entry_read L16575-16578 | none |
| A3 | `(.. && false) ==> loc(block_of(B), q<n>).d_T`: an application's flag row in a loop invariant when nothing frames its atom. These are the lowering's rows with binder `q<n>` (L39012), not the user's forall | apply_inv L38966, L39038 | none |
| A4 | literal `true` inside the framing condition: `wg && (q == recv && true)`, `wg && true` or bare `true` for an owner's place (no amount) | inv_amount_positive L6925-6929, inv_place_disjunct L7566-7574, then L16468 | none |
| A5 | a literal from the SOURCE as a path condition (`false && a[i]`, `true ? a[i] : x`): guards are the lowered path conditions | binary()/ite lowering | none; whether the front end folds them is NOT CONFIRMED |

Flag line's consequent: from frame_flag_line it is `false` exactly when the added conjunct is `false` (inv_read_at's flag chain L7530-7548 and
inv_framing_any filter the same places), so A1 has no other consequent. With places the condition is an OR of hits and the consequent the
`ite` chain. Another consequent beside `&& false` exists: A2 and A3. `false` also stands as a CONSEQUENT in framing rows with no disjunct
(f__wf L17219/L17241: `(D) ==> false`).
The antecedent is not a closed grammar: range && path conditions (any lowered boolean of the body, class reads included) && (in a loop flag row)
the OR of place hits. A lint that names antecedent conjuncts positively must admit the body's own expressions.

## Not confirmed by reading
A5's folding; a field read as a call actual; R7/R8 under a quantifier by any program (no corpus instance, not run); whether a callee's
quantified clause with `a[r]` applied in a `check` is refused before lowering (L16601 would be an internal error); A2/A3/A4 printed by a run.
