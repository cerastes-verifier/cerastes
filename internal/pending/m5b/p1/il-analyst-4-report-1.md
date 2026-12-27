# il-analyst-4, report 1: T-F (a contract before the structure is completed, against the same contract after it)

**Answer: yes.** For every contract the flag newly admits that I tried, the Viper is byte-identical and the walker listing is equal to
those of the same contract written after the structure; no difference in the encoder or the reader was found, so there is no file:line to
name. No wrong program verified. [R] unless marked.

## How
Build: the lane's probe build, `m5b-lane/build/override/{cerastes,cerastes-fe.sh}` (tip `9a224d16f2`, sources `6be6ba957d` + probe patch),
flag on = `CERASTES_PROBE=T` (the flag on `requires`, `ensures`, `decreases`), flag off = unset. Not Commit 2's build (it does not exist yet).
Everything under `$S/il-analyst-4/` (generators `gen.py` .. `gen4.py`, `run.sh`, `show.sh`, `cmp.py`, `wl.py`; outputs `runs*/`).
Pairs: one template, the one-line definition of the structure either before or after the contract, so every other line keeps its number.

- 53 pairs (`pairs/`), 6 more (`pairs2/`), 7 more (`pairs3/`): wherever both orders are accepted, `.vpr` is byte-equal and the walker listing
  equal (`cmp.txt`; file names apart). Every "before" file that names `*p` in a contract is rejected with the flag off (#70).
- Every "after" file of `pairs/` gives the same output with the flag on and off.
- `--il_display` of 14 verified pairs, compared as graphs (`wl.py`: entries hashed through their references; positions, sequence numbers,
  list links left out): 13 have no unpartnered entry; the 14th (`nested_later`) differs only in the `__TIME__` macro. What does differ
  textually is the position of the definition and the ORDER of the file's type list. [I] no cerastes check reads an incomplete type:
  `register_attributes.cpp` registers signatures only, and all checks run in `back_end()` (`back_end.cpp:45-65`), after the unit.

## Forms (same = same outcome in both orders)
| form, contract before completion | flag on, before | same as after? |
|---|---|---|
| `owns(*p)`, `reads(*p)`: ordinary function, function type (called through parameter and member), struct holding the fn-type pointer | verified | yes, Viper equal |
| union | refused, "a union (effective types: M8)" | yes |
| `const struct w *p`; const member; typedef names `W`, `const W`; `_Atomic struct w *`; `volatile struct w *` | verified / refused (const member, atomic, volatile read) | `const *p`: yes (verified pair); const member: yes (pair); typedef names, atomic, volatile: after form not run |
| array member, char array, enum member, nested struct member, array of structs, fn-pointer member, self-referential, two structures naming each other, nested structure completed later still, completed inside another struct's member list | verified | yes, Viper equal |
| member kinds volatile, _Atomic, bit-field, flexible, anonymous union, union member, float/_Bool, _Complex, packed, aligned, restrict, empty, may_alias | refused at the definition | yes (same diagnostic, at the definition's line) |
| owning member | refused, "returns the block of p->q without saying ..." (see note 2) | yes |
| `**pp`; `*g` (global pointer); `*r` of `ensures(r, ...)`; `p == NULL \|\| owns(*p)`; `old(p)`, `old(count)` beside; `decreases(k)` beside | verified | yes, Viper equal |
| `*&*p`, `*(struct w *)p`, `*(__typeof__(*p) *)p` | verified | yes |
| `p[0]`, `*(p + 0)` | refused, EDG #852 | no: after = verified (fail-closed; no `*p`) |
| `(0, *p)` | refused, EDG #70 | no: after = cerastes "place other than `*P`" (both refused) |
| `*(1 ? p : p)`, `*(struct w *)q` with `q` another struct's pointer, `void *q` | refused | `*(1 ? p : p)`: yes; the two casts: after form not run |
| `live(*p)`, `owns_block(*p)`, `owns_vlibc_block(*p)` | refused, "a whole struct value in a contract" | yes |
| `zeroed(*p)`, `owns_range(*p,1)`, `reads_range(*p,1)`, `string(*p)`, `owns_string(*p)`, `strlen(*p)`, `owns(*p,*p)`, `forall(all, *p)` | refused, cerastes's own | yes |
| `owns(old(*p))`, `reads(old(*p))` in a comma | refused (struct conversion; comma) | yes |
| `old_value(*p)`, `whole(*p)`, `unfolding(*p, 1)` | refused, EDG #70 | both refused; after = #41 / #41 / #167 |
| `live(p)`, `owns_block(p)` (pointer forms) | verified, also with the flag off | yes |
| `sizeof(cerastes_owns(*p))` in a contract; `__builtin_types_compatible_p` | refused | both refused, after with cerastes's text |
| user's own variadic function with `*p` in a contract | refused (pure_function / no body) | after not run |

## Must stay errors (all do)
| program | flag on | flag off |
|---|---|---|
| never completed (function, function type, unused declaration, caller too) | #70 | #70 |
| `self->n > 0` before completion, with `owns(*self)` | #833 | #70, #833 |
| `self->n > 0` alone; `(*self).n` | #833; #70 | same |
| `sizeof(*p)`, `owns(sizeof(*p))`, `_Alignof(__typeof__(*p))` | #70; #70; #1273 | same |
| `*p == *q`, `1 ? *p : *q`, `*p = *q`, `_Generic`, `__builtin_choose_expr`, `__builtin_constant_p(*p)`, statement expression | #70 (stmt expr: #411) | same |
| `check`, `invariant`, `keeps` (flag not set on them), a call `cerastes_owns(*p);` in a body, a `predicate`'s body | #70 | #70 |
| `extern struct w g;` `owns(g)` (a named object, not `*p`) | #70 | #70 |
| **body completes it** (`void f(struct w *p) requires(owns(*p)) { struct w {int n;}; }`) | **#70** at the contract | #70 |
| **C++**, `cerastes::owns(*p)` / `reads(*p)`, completed later | accepted today and verified; identical output on and off | |
| C++, `cerastes_owns(*p)` | #70 | #70 (identical) |
| C++, member before; never completed; body completes | #833; cerastes unsupported_type; unsupported_type + "struct defined in a block" | identical |

## Attempts to verify a wrong program (none succeeded; `a/`, `b/`)
1. Completed only in another function's block: #70.
2. Tag first declared in the parameter list, same name completed later at file scope: #70 and #167.
3. Block-scope tag shadowing a complete outer one, or completed in the same / an inner block: a contract on a block-scope typedef or
   declaration is #1835 "does not apply here" in any case (`a3`, `a4_*`, `b1`-`b4`).
4. Completed as a union (#469); twice with different members (#3599); twice the same (cerastes refuses C23 redefinition); a block definition
   of the name before the file one (cerastes "a struct defined in a block").
5. Caller claims the old value after `owns`: check fails. Callee writes under `reads`: permission error. No `ensures`: permission error.
   `two(&v, &v)` with two `owns`: permission error. Empty body, caller claims the value: check fails.
6. A function type written before completion and a function that asks more, or needs `owns` for `reads`: function-type error.
7. A name declared only after the contract (enum constant; a global with a member's name): #20 undefined; nothing is read late.
8. Result place `ensures(r, owns(*r) && r == g)` with a callee that writes: the caller's check fails (`b5_result_fail`; the honest twin verifies).

## 745's program (`p/w745a.c`)
`struct widget; typedef void widget_fn(struct widget *self)` requires/ensures `owns(*self)`; `struct widget { widget_fn *on_click; int n; };`
a `reset`, a `click` calling `w->on_click(w)`, a `main`: **verified (3 functions)**; flag off: #70 at lines 5, 6. Wrong twin that works:
`p/w745c_fail.c` (the callee writes `self->on_click = NULL`, `main` calls twice): `null-dereference ... may be null` at line 18.

## For you (decisions)
1. **The plan's flip of `tests/annotations/negative/fn_type_contract_owns_incomplete.c` is not "verified" as the file stands.** It has no
   function body: with the flag it gives `cerastes: error: ...: nothing to verify` (exit 2). And its `mode: c23, c++20`: in C++ it stays
   #70 `@ L12` with the flag. So the flipped test needs a body (745's program) and `mode: c23`, and the C++ refusal stays pinned by a
   second file (or the old one kept for c++20). Which is the approved flip is yours.
2. Limit to say on the page or in notes, fail-closed: before completion no member can be named, so a structure with an **owning member**
   cannot satisfy the required `ensures` `p->q == old(p->q)` (#833), and no value fact can be stated (`ensures(self->n == 0)`). The contract
   carries permissions only. I did not look for a spelling that reaches the owning member's fact through `old(*p)`: `old(*p)` is refused.

Not run: two separate translation units (one header + source case run and verified, `h/main.c`); the walker's and lint's suites;
il_display of the rejected pairs. counsel calls: 0. Nothing of mine is left running; no repository file touched.
