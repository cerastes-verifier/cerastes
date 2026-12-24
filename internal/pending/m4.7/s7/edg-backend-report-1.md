# edg-backend report 1, M4.7 session 7: Table S2 (question 824) and Table S3 (question 828) (2026-12-24)

**Outcome: both tables made; no source file edited. Question 824 is wider than `owns_block(r)` but narrower than the expected rule: every block site that brought `&s` back is rooted at the result. Question 828: every leak form the encoder accepts verified a false `check`.** Two decisions below.

Probes: `$S/edg-backend/{s2,s3,side}/<name>/` (`this.c`, `other.c`, `out.txt`, `native.txt`); generators `gen_s2*.py`, `gen_s3.py`; runner `run.sh` (frozen base, memrun, 6 at a time), `native.sh` (gcc-16, clang-21). `build/` is not kept: copy to `internal/pending/m4.7/s7/` before record 0076 cites them. A few `this.c` were hand-made or hand-edited after generation (s2/p19b, p12c, p44c; s3/vlibc_strcpy_[a-d], vlibc_mem_[e-h], owning_static_addr_leaks): re-running a generator overwrites p19b.
Marks: [R] run or read this session; [I] inferred.

"Hole" = accepted, VERIFIED with a false `check`, both native binaries show it false, and the other file breaks only the block claim (S2) or nothing it was told (S3).

## Table S2: block sites in the `ensures` of a function without a body (also a function type's) [R]

All block sites are `OwnsBlock` atoms, so in `contract_block_atoms`; none is in `output_sites`. A hole gives the caller the block and the cells of the object, disjoint from `s` in the model.

| # | Block site | Today | `&s` comes back | Probe (s2/) |
|---|---|---|---|---|
| 1 | `owns_block(r)` | verified false (`s = 5`, check says 3) | **hole** | p01_result |
| 2 | `r == NULL \|\| owns_block(r)` | verified false | **hole** | p02_result_guard |
| 3 | `owning` result | verified false | **hole** | p03_owning |
| 4 | `ref_to_uninit` result with its block | verified false | **hole** | p42_ref_to_uninit |
| 5 | `owns_vlibc_block(r)` | verified false | **hole** | p48_vlibc_block_result |
| 6 | a function type's result block (`fnptr_ext`; dispatcher [I]) | verified false | **hole** | p44_fn_type_result |
| 7 | member of a by-value result, `owns_block(r.p)` | verified false | **hole** | p16_byvalue_member_result |
| 8 | behind the result under `reads(*r)`: `reads(*r) && *r != NULL && owns_block(*r)` | verified false (`s == NULL` check) | **hole; rule (B) misses it (it looks at `owns` outputs only)** | p19b_reads_and_block_behind_result |
| 9 | behind the result under `owns(*r)` | refused by (B) | no | p19c |
| 10 | behind a new block, `owns_block(r) && owns_block(r->p)` | error "may be the same block" | not verified | p19 |
| 11 | an `owning` field below a new block | refused (0055 item 3) | no | p18 |
| 12 | by-value result with an `owning` member, no `owns_block` written | no contract: refused; with `ensures(1 == 1)`: the caller gets no block (errors) | no | p17, p17b |
| 13 | out-parameter or global, block in the `ensures` only | refused (no `requires` partner); function type too | no | p10, p44c |
| 14 | `owns_block(*out)` both lists, nullable or not, no tie | error "write `*out == old(*out)`" | no | p11, p11c |
| 15 | the same with the tie | verified | no: `other.c` must break the tie too | p11b |
| 16 | member through a parameter (`o->p`), `owning` or not | without tie: error; with: verified | no, as 15 | p12, p12b, p12c, p20, p20b, p44b |
| 17 | `owning` global, global pointer, `owning` member of a global | without tie: error; with: verified | no, as 15 | p15, p21, p21b, p55 |
| 18 | two loads, `(*pp)->q` | each tie asked; the tie over two loads is itself refused by the encoder | no | p60, p61, p61b |
| 19 | a tie under a guard the callee can change | error | no | p62 |
| 20 | `reads(*pp) && owns_block(*pp)` both lists, no tie | verified | no [I]: the read permission keeps the value | p57 |
| 21 | parameter itself, both lists | verified; passing `&s` is refused at the call | no | p30, p30b, p56 |
| 22 | parameter, `ensures` guard wider than the `requires` (also a guard on memory the callee writes) | error "on a path where its `requires` did not take it" | no | p31, p31c, p31e, p31e2 |
| 23 | parameter, same guard | verified; `free(q)` after `get(q, 0)` is refused | no | p31b, p31f |
| 24 | by-value struct parameter's member, `owns_block(w.p)` both | verified | no: the value cannot change | p32 |
| 25 | string block: `owns_string` on the result | refused; on a parameter verified | no | p41, p41b |
| 26 | list or tree leaf (`owns(*l)` or `owns_block(l)` over a holder) | refused (0071 item 4) | no | p13, p14, p13b |
| 27 | instance of a user predicate | refused | no | p40 |
| 28 | another `static` local (`owning`), implicit atom, never handed out or leaked | verified, no tie asked | no: only verified bodies write it | p43 |
| 29 | the same, handed out | refused by (A) | no | p43b |
| 30 | the same, address leaked without a permission | **verified false** | **hole, through 828** | s3/owning_static_addr_leaks |

Not writable for a user function: `owns_block(r, n)`, with or without `zeroed` (p04, p45; `zeroed` alone not probed), a `void *` allocator (p04b), `owns_array` (p04c), a block on a result compared with a parameter (p46), `&r->b` in a contract (p47), C++ reference results or parameters and member functions (c01-c04). `owning` on a function typedef: my spelling was rejected (p59); not pursued. Counted forms: none found that a user function can have.

**The expected rule** ("harmless only where the pointer is a parameter itself, no load, with the same parameter's block in the `requires`").
- *Harmless direction: I could not break it.* Rows 21-23: every path mismatch is caught by the lowering's own "did not take it" check.
- *It refuses programs where nothing comes back:* rows 15-18, 20, 24. Rows 16-17 are the common ones: **every accepted bodiless function that borrows an owning structure or global must already write the tie** (`void refill(struct box *o)` with `o->p == old(o->p)`, p12c), and the expected rule would refuse all of them beside a handed-out local.
- **Proposed instead:** refuse where the `ensures` of the method holds a block site **rooted at the result** (`atom_place(site).root` is not a parameter's or a global's key: the result itself, a by-value member of it, a place behind it, the inserted site of an `owning` result). Harmless, positively: root is a parameter or a global, which by older rules needs a `requires` partner (p10, p44c), a path check (rows 22-23) and, through a load, the tie or a read permission (rows 14-20). Blocks rooted at a `static` local rest on 828's rule (rows 28-30).
- **Cost:** beside a handed-out local, any declared-only (or function-type) function that returns a fresh block refuses, e.g. a user's `struct node *make(void)` or a `grow(p)` whose `ensures` gives `owns_block(r)`. vlibc's allocators carry no atom [I, from advisor report 2]. Which committed tests change: **not surveyed**.

## Table S3: the address of a `static` local leaves without a permission

Each program is d04's shape: `get()` gives `owns(*r)`, the check is false natively (`s = 5`, check says 3, gcc-16 and clang-21) for every "V" below. S/I/A = structure / scalar / array local; V = verified false.
VIR node [I from the encoder; array decay R, `encode.cpp:3357`]: G = `GlobalAddr(s)`; D = `ElemAddr(G, 0)`; M = `MemberAddr(G, k)`; E = `ElemAddr` over D.

| Way out | S | I | A | Node, used as a value | Probe (s3/<name>__<kind>) |
|---|---|---|---|---|---|
| `return &s;` / `return buf;`, under `r != NULL` | V | V | V | G, G, D | ret_clause |
| the same, no clause at all | V | V | V | G, G, D | ret_noclause |
| `return &s.a;` / `&s[1]` | V | - | V | M, E | ret_member_or_element |
| `return s + 1;`, `&s[0] + 1` | - | - | V | E | array_plus_one, array_elem0_plus_one |
| member of a returned structure (assigned, or compound literal) | V | V | V | G/D in an aggregate | ret_in_struct, ret_compound_literal |
| stored through an out-parameter (also `&s.a`, `&s[1]`) | V | V | V | G/D/M/E as a store's value | out_param, member_out_param |
| stored in a global | V | V | V | same | global |
| stored in a member of an object the caller sees | V | V | V | same | object_member |
| another `static` local, its value returned / its address returned | V | V | V | same | other_static_assigned, other_static_addr |
| another `static` local's initializer | refused (0041 item 2) | | | - | other_static_init |
| argument of a function without a body with no atom for it (also `&s.a`, `&s[1]`) | V | V | V | G/D/M/E as a call argument | bodiless_arg, member_bodiless_arg |
| argument of a call through a function pointer | V | V | V | same | fnptr_arg |
| member of a by-value structure argument; address of a structure that holds it | V | V | V | aggregate; store | byvalue_struct_arg, struct_addr_arg |
| a function with a body hands it on, returns it, or stores it | V | V | V | call argument | body_hands_on, helper_returns_it, helper_stores_it |
| through a local pointer, then returned or passed | V | V | V | G/D as an initializer | local_then_return, local_then_arg |
| `c ? &s : NULL` | V | V | V | G/D in `?:` | conditional |
| through `void *` (cast chain, `void *` result) | refused | refused | refused | - | cast_chain_return, void_return |
| returned by a `pure` function | refused | refused | refused | - | pure_returns_it |
| C++ `return &s;` | | V | | G | cpp_ret_addr |
| C++ reference bound, result, parameter, reference to pointer; lambda (body, capture, argument); template argument | | refused | | - | cpp_reference_*, cpp_lambda_*, cpp_template_argument |
| `strcpy(s, "a")`'s result, the call **before** `get()` | | | V (char) | D as argument | vlibc_strcpy_b |
| the same, the call **after** `get()` | | | exit 3, internal check (below) | - | vlibc_strcpy_a, _c |
| `memset(p, 0, 2)`'s result through `char *p = s;` | | | V (char) | D as initializer | vlibc_mem_g |
| `memcpy`/`memset` directly on the static array or scalar | | refused (`byte_range`) | refused | - | vlibc_mem_e, _f, vlibc_memset__* |
| `strchr`, `memmove` | | | no contract: refused | - | vlibc_strchr__array, vlibc_mem_h |
| `&t` of an `owning` static local returned with no permission | | V (`v = 3`, check says 5) | | G | owning_static_addr_leaks |

Notes [R]: a declared-only callee needs some contract or the call is refused (`call_without_contract`); passing the pointer on from a body needs `cerastes_live(p)` in both lists, which is writable.

**In place (no way out), both languages** (C++ adds no form: references and member functions are refused). An address chain rooted at G, through `MemberAddr` / `ElemAddr` (D included), whose consumer is: the operand of a `Deref`, a `Store`'s address, a `StoreE`'s target, an atom's operand, or an operand of a pointer comparison. That is `vir.h`'s PLACE-versus-VALUE convention at `MemberAddr` and `ElemAddr`. Every other consumer is a use as a value. Verified today and in place: `ctl_struct_in_place` (`s.a`, `(&s)->b`, `*&s`, `&s != g`), `ctl_scalar_in_place` (`++`, `+=`), `ctl_array_in_place` (`s[i]`, `*(s+1)`, `1[s]`), `ctl_array_loop_own_fn`, `ctl_charbase`. Ordering and difference of static addresses are refused today anyway (`ctl_array_diff`).

**The expected rule** (handed out where the address, a part's or an element's, is used as a value anywhere) covers every "V" row [I: each is a G/D/M/E value use]. It is not built, so what follows is prediction [I]:
- a listed output (`int *get(void)` beside a scalar) is **not refused**: the local becomes handed out, the cover applies in bodies, and the false `check` then errors. A structure with two members, or an array, is refused by (C).
- **Cost 1, refusals:** ordinary programs that use the address without leaking it, beside an unlisted output or (with 824) a result block: `fill(buf)` to a helper of this unit (`ctl_array_arg_to_body_fn`), `bump(&counter)` (`ctl_arg_to_body_fn`), `int *p = buf;` (`ctl_local_pointer_in_place`), any vlibc call on a static buffer. All verified today.
- **Cost 2, new errors and changed Viper even where nothing is refused:** making a local handed out turns the cover on. `ctl_arg_to_body_fn` (`check(s == 4)` after `bump(&s); *g = 5;`, true natively) would likely report `check`, since `g` may then be `s`. A differential over the corpus is needed; **not surveyed**.

## Side finding (pre-existing, fails closed, not part of either rule) [R]

`static char s[4]; tick(); strcpy(s, "a");` with `tick` declared only: exit 3, `internal check: Silicon's own check of the precondition of 'tick' ... insufficient permission to access lvloc(GB_where__s__0())`, at the `tick()` line. Without `tick()` it verifies. Probes `side/strcpy_static_after_bodiless{,_nostatic_atom}`. I suggest: a line for handoff/§5, not this session.

## Decisions for the orchestrator
- **A (824).** Refuse on a result-rooted block site (proposed above), or the expected parameter-only rule. I recommend result-rooted: the expected rule also refuses every tied owning borrow (rows 16-17) and I found no hole that it closes and result-rooted leaves open. It leans on the older tie and path checks, so an auditor should try rows 15-23 again.
- **B (828).** The value-use rule closes every V row, but has two costs (refusals, and new verification errors through the cover). Both need a differential (a build) before the owner's list of changing tests. If you want the cover's cost kept out, the alternative is to refuse (not cover) on the value-use path; that is wider in refusals and keeps accepted programs' Viper unchanged.

Commands: `python3 gen_s2.py` (and b, c, d), `python3 gen_s3.py`; `run.sh <dirs>`; `native.sh <dirs>`. No build, no `run_tests.py`, no lint. No process left running.
