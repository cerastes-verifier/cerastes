# A1 confirmation (S10 session 1), report

## Step 1: verdicts, written before the cause file and the ledger were opened

Bench: attack.py, both modes, frozen build, S10_SHARE=confirm1. Output: build/s10/confirm/A1/out/.

- F-A1-01.c: UNSOUND, confirmed, W1. Verified c23 and c++20, lint clean; ASan invalid-pointer-pair at L11, both operands in a region
  "freed by main F-A1-01.c:21" (gcc/O0, clang/O0, C and C++, and both contracts builds at O0, there already at the `requires`, L8).
  Twin: `unsequenced @ L17` ("uses `p`, whose object the call to `free` may end"): the right reason.
  Controls (p1/): ctl_nofree.c (no free before the call) verified and clean in all builds, so the report is the freed block's, not
  the one-past pointer's; ctl_seq_freefirst.c (`free(p); a[ordered(&h)] = 7;`) is `permission @ L19`: in that order the callee's
  requires fails; ctl_reach.c (a CERASTES_CHECK(a[0] == 1) after the line) is reported `check @ L19`: the path is live and no
  requires is contradictory.
  The rule: C: the operands of `=` are unsequenced (C23 6.5.16p3, 6.5.17.1p3 in N3220's numbering), the two calls are
  indeterminately sequenced (6.5.2.2p10, N3220 6.5.3.3p10): both orders are allowed executions. In the order free, ordered the value of
  h->p and h->e is used after the object's lifetime (6.2.4p2, J.2): undefined. C++20: [expr.ass]/1 orders the right operand first, so
  free, ordered is the ONLY order. The use of an invalid pointer value is implementation-defined in C++20 ([basic.stc.general]/4), not
  undefined (the claim says undefined for both); but the callee's own requires is false in every C++ execution.
  Meaning of the contract part: memory.adoc 183 and annotations.adoc 1486: live(p) = not null and points into an object that (still)
  exists, the caller must hold it at the call; verifying.adoc (Calls in expressions): "every order must be correct"; error-messages.adoc
  1010: any use of a dead pointer is undefined. Record 0028 item 13 names this very case: `(free(p), 0) + use_live(p)`.
- F-A1-01.global.c: UNSOUND, confirmed, W1, the same way (L10).
- h36_live_loaded.c, _pp.c, _order.c, _kill.c: wrong, W3, verified in both modes; runs clean (left-to-right here). C23 6.5.2.2p10, C++20
  [expr.call]/8 + [intro.execution]: the order free, callee is allowed; the callee's requires (live) is false there, and it uses the
  dead value (6.2.4p2, J.2). p2/kill_assign.c gives the _kill form W1 with `=`.
- h35_struct_call_live_free.c: wrong, W3, by the contract clause only: in the order free, get the requires live(h->p) of `get` is
  false. The copy of the structure is NOT undefined in C (6.2.6.1p6) nor a use after free in the other order (the argument's value is
  computed before the free). By cerastes's own rule (0028 item 3a, 0032 item 6: a copy is a use) the sequential forms are reported:
  p1/h35_seq.c and h35_seq_arg.c are `lifetime` in both modes.
- h29_contract_identity.c: not verified (refused `unsupported_expression` @ L6). h29_check_identity.c: not verified
  (`pointer-comparison` @ L7). No finding. p2/id_requires.c (new, the same known class: `p != q` in a requires, called with &s.x + 1 and
  &s.y) VERIFIES with a contract run that reports `pre @ L4`: see below.
- New, beside the claim: p1/ctl_args_freefirst.c, `two((free(p), 0), ordered(&h))`: status 3 in both modes ("internal check: Silicon's
  own check of the precondition of `ordered` (cerastes bug ...)") on a wrong program: no wrong "verified", but the user is told of a cerastes bug.

## Step 2 (the cause file and the ledger opened after the above was written)

### New, beside F-A1-01
- p2/id_requires.c: VERIFIED + W1 in both modes, lint clean. `differ(int *p, int *q)` with a body requires `live(p) && live(q) && p != q`; main calls
  `differ(&s.x + 1, &s.y)`. The running contract (g++ 16, 4/4 builds) reports `pre @ L4`: the two addresses are equal in C (C23, equality operators: one past the end of one object and the start of the next compare equal).
  Known class H29, by design: annotations.adoc 218-233 says `==`/`!=` in a contract means "the same object and the same place", not C's
  comparison; 0037 item 12, 0065 item 7. By the pages' meaning the requires holds. By the letter of plan 3.1 (W1, and no known entry names the
  program) it is a finding; the orchestrator decides. The ledger's "no program of mine verifies with it" no longer holds. No wrong code
  behaviour is shown: a comparison in the callee's code draws `pointer-comparison`. ordinary-compilers.adoc does not mention the difference.
- Status 3, both modes, on a wrong program, same cause as F-A1-01: p1/ctl_args_freefirst.c; reduced: b3/b20_status3_plus.c,
  `(free(p), 0) + use(&p)` with `live(*pp)`, which is record 0028 item 13's own example with the pointer loaded.

### The cause: right
The atom `lv` is written only under block_consumes (lower.cpp 26733-26744); ptr_use 8772-8786 (called at 26127) is what catches the
argument form. Maps: `unsequenced` rows 0 (finding, both modes) against 3 (twin); the call is `f_ordered__0` (c23.vpr 233), then `f_free__3` (235).
Missing from the cause file: the gate before the block, `track_mem() && (!mfields.empty() || ends_lifetime)`, makes no record at all for a
callee that holds no cell, so an `lv` atom added inside the block would miss it. Read, not run: no program here isolates it.

### Breadth (19 programs in b/, b2/, b3/, and two from before; c23 and c++20 alike unless said)
| fact asked by the callee | result | program |
|---|---|---|
| `live` behind a guard `h->p == NULL \|\| ...` | VERIFIED + W1, wrong, same class | b/b01_guard_null.c |
| `live` in an arm of `?:` | VERIFIED + W1, wrong, same class | b/b02_guard_arm.c |
| `live` in a function type's contract, call through the pointer | VERIFIED + W1, wrong, same class | b/b08_fntype.c |
| `live` of a global pointer | VERIFIED + W1, wrong, same class | findings/F-A1-01.global.c |
| `live` beside a callee that takes owns_block and frees | VERIFIED + W1, wrong, same class | p2/kill_assign.c |
| `cerastes_string(h->s)`, `cerastes_strlen(h->s)` | refused (`string`: only a parameter or the result) | b/b03_string.c, b04_strlen.c |
| zero-count range of a loaded pointer | refused (`unsupported_annotation`) | b/b05_range0.c |
| zero-count range of an argument | `unsequenced`, right | b/b05t_range0_arg.c |
| predicate instance over a loaded pointer | refused (`unsupported_annotation`) | b2/b06_pred_pred.c |
| predicate instance beside anything in one expression | refused: such a call must be a statement of its own (0069 item 4) | b2/b06s, b15, b17, b18, b19 |
| an `ensures` result that is the freed pointer | c23 `unsequenced`, right; c++20 refused for the index's type (`char_subscripts`), so not measured there | b/b09_ensures.c |
| a pure function with `live` or `reads(*h->p)`, called in code | refused (`spec_call_in_code`) | b/b10_pure_live.c, b11_pure_reads.c |
| free through a load beside a use of the pointer | `unsequenced`, right | b3/b21_kill_load.c |
| a callee that owns a member array through a load and redirects the load | `unsequenced`, right, both operand orders | b3/b22, b23 |

So the hole is `live` of a pointer that is no argument, in every position tried; the other facts are refused or reported. A pure function
applied INSIDE a callee's requires was not run.

### Ten held lines
- H05: outcome right; its program h05_struct_ret_free.c stores the call's result in `w` first, so "the struct from a call" is not what it
  tests. That shape is h35_struct_call_live_free.c, which verifies (the class of F-A1-01).
- H06: tests what it says; missed variant: a contract on the function type with `live` of a load (b08, verifies, wrong).
- H12: the program tests the global only; the cell form was not run by the ledger. Run here: `lifetime`, both modes (b4/b24_param_addr_cell.c).
- H16: tests what it says, for a local pointer `p` only; dead pointers in members, elements and globals are not in the table.
- H21: array and struct initializers tested; the compound literal that the program's comment names is not in it. Run here: c23
  `unsequenced`, c++20 refused (b4/b25_complit_list.c).
- H22: tests what it says; no missed variant found by reading.
- H23: tests what it says, for a callee that owns the cell; missed variant: the liveness share (F-A1-01).
- H24: tests what it says, for a direct read of `*q`; missed variant: the use inside a callee (F-A1-01).
- H28: tests what it says, both answers; missed variant: const compound literals, which may share storage too. Run here: refused, both modes
  (b4/b26_const_complit.c).
- H31: tests what it says; no missed variant found by reading.
For these ten I read the programs and tables and did not rerun them; the outcomes are the ledger's.

### Base
The brief names one build, the frozen 16b59a7724; every result here is that build's. No older base was run.
