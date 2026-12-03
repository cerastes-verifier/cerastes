# edg-backend report 4 (Task 2: Part A's encoder half), 2026-12-02, 17:35 to 18:25 UTC

Snapshots (parent chain: refs/tmp/e2-il01 = il-analyst-2's A1, parent b1344a78 = Commit 1; each of mine = e2-il01's tree with ONLY
`src/backend/encode.cpp` replaced, made with `box_lane.sh snap <name> refs/tmp/e2-il01 -- src/backend/encode.cpp`):
- **refs/tmp/e2-edg03** (gate CLOSED): the snapshot that counts. Lane `edg`, shipped, `git status --short` empty, HEAD 4a18a940d8, built.
- refs/tmp/e2-edg01, e2-edg02: earlier states of the same half (edg02 had the two guards' tags different; e2-edg01 lacked the struct-copy form fix),
  not to be used. refs/tmp/e2-edg02o, **e2-edg03o**: the SAME tree as edg02/edg03 with the gate constant set to `true`, shipped to lane `work` for
  the checks below, never to be committed as such.
- The working tree's encode.cpp is the e2-edg03 text (gate false), formatted with the pinned clang-format over the whole file (the base
  file was already format-clean; `cmp` of the formatter's output with the file: clean). 521 changed lines (426 added, 93 removed).

## What I changed, by function (src/backend/encode.cpp only)
1. **`subscript_address` split** (record 0065 item 2; trap 4; byte-identical): `element_base(e, base, arith, &ElemBase)` is the base
   classification (global array, named local, array member, row, any pointer value, with the forall and struct-pointee checks), moved verbatim, four message texts
   take a `say(subscript, arithmetic)` so `p + i` is not reported as an element; `element_index(index, arith, loc)` is the integer operand
   (no_read, `bool` to `int`, enumeration and non-integer refused). `subscript_address` keeps the contract hand-off, the annotation refusal,
   the operand pick, the loop-clause struct rule, `char_subscripts`, the quantifier index form, the loop-clause index rule, the `&name[i]` spelling.
2. **The gate:** `static constexpr bool kPointerArithmetic {false}` (encode.cpp, in the class, "pointer arithmetic in code" block);
   `pointer_arithmetic_position()` = flag && !contract && !annotation && forall == null && !pure_body && pure_fn == null && `const_depth == 0` (the
   coordinator's ruling: every folded form keeps today's rejection; widening to `const_depth <= addr_const` for `ga + c` is one token).
   `pointer_arithmetic_refusal(k)`: today's `describe_operation` text while the flag is closed; open, a text per position (pure body / a quantifier's function: M4.5f1;
   contract, `check`, loop clause: M4.5e2 Part C; folded: decision 0065 item 2).
3. **`pointer_pointee_ok`**: `void *`, a function pointer (`unsupported_expression`, M8) and a pointer to an array (`unsupported_type`, as `&m[i]`'s tag: a row pointer's `m + i`
   is `&m[i]`) and a non-pointer/reference operand are refused; used by padd/psubtract (pointer operand), pdiff (both) and the ordering (both).
4. **`pointer_offset`** (`p + i`, `i + p`, `p - i`): operands by type (padd either order; psubtract pointer first), pointee test, `element_base`, `element_index`,
   `b_.elem_addr(base, ix, l, Add|Sub)` (A1), spelled as written (`p + i`, `i + p`, `p - i`, `Builder::text` through c_text + `user_spelling`), `finish`.
   Named arrays: the base is `AddrOf(a)` / `GlobalAddr` through `element_base`, never `array_decay` (trap 5).
5. **`pointer_difference`** (`p - q`): pointee test on both, both operands `expr`, same VIR pointer type, `b_.ptr_diff(a, c, <IL result type>, l)`, `finish`.
6. **`pointer_ordering`** (called from `comparison()` for `<`, `<=`, `>`, `>=` in a gate position): a null constant on either side (both modes), a non-pointer operand, the
   pointee test, different pointer types are refused; else `b_.binary(op, a, c)` over pointers (no new node; the type rule is A2's). `==` and `!=` untouched.
7. **`operation()`**: cases `eok_padd`, `eok_psubtract`, `eok_pdiff` before the default; outside the position they `break` to the default, whose text is `pointer_arithmetic_refusal`.
8. **`index_address`** (null-test detectors; flag only): `p + i`, `a + i`, `p - i` are addresses formed by an index, so `p + 1 != NULL`, `if (a + 1)`, `!(p + 1)` are
   `array_address_null_test` exactly as `&p[i]` is (`comparison()`'s `decays` and `truth_context` reach it unchanged).
9. **`returned_local_address`** (flag only): `padd`/`psubtract` recurse into the pointer operand (either order); a pointer variable is not looked through, so `return a + 1;`
   and `return &a[0] + 1;` are `return_local_address`.
10. **`same_pure_expr`** (flag only): `eok_padd`, `eok_psubtract`, `eok_pdiff` join the case list (operand order kept), so `p + 1 == p + 1` is `self_comparison`; `detect_overlapping_comparisons`
    cannot reach it (report 3).
11. **The guards** (flag only; record 0065 items 7, 10): the quantifier's pointer-argument guard also refuses `padd`/`psubtract` (tag `unsupported_expression`, the tag the refusal had; `&a[1]` keeps
    `unsupported_annotation`); the pure application's guard refuses `p + c`, `p - c` and `&p[c]` WHETHER OR NOT the callee reads through the argument (the old guard stays for `&x`).
12. **Two sites that rebuilt or re-spelled an ElemAddr and would have dropped the form** (found by reading every `Kind::ElemAddr` consumer in encode.cpp; the plan names neither):
    - the struct copy's `stable()` (the copy of structures between objects, `root = b_.elem_addr(base, index, l)`): now passes `root->elem_form`. Without it `struct S t = *(p - 1);` would read
      `p[+1]`: **unsound**, and reachable once the lowering accepts `Sub`. (Flag-independent edit, no effect while no node has a form.)
    - `spell_range_arguments` re-spells a constant-0 ElemAddr over an array to the array's name: now only `elem_form == Subscript` (il-analyst-2's note).
    Other consumers read only `->a` or the kind (listed below), none the index of a form.

## The proof (plan section 3 item 3; lane `edg`, snapshot e2-edg03, gate closed)
- Build: the Mac (`lockf build/m4.5e2/build.lock cmake --build build/cmake`, no warnings, `-Werror`), lane `edg` (`box_lane.sh build edg --fast`, ok).
- `scripts/rejections.py build/e2-edg03-rej.txt --base build/e2-rejected-base.txt -j 4`: 2736 runs, 4144 lines; **0 changed, 0 removed**, 16 added entries =
  the 8 files Commit 1 adds (reject_contract_pointer_add.c ... in both modes; each is a Commit 1 file: `comm` against `git diff --diff-filter=A b9a35f5c b1344a78 -- tests` is empty).
  The only difference from section 11 is none: **with the gate closed nothing changed**.
- Byte identity of the helper split and of everything else: `regen_vpr.py --out build/e2-edg03-regen -j 4` (7643 expected, 7643 written, 0 missing, 81 s) against the baseline
  (`build/e2-base/regen`, copied into the lane): `vprdiff.py`: **7643 identical, 0 differences** (0 allowed, 0 unexpected). Also the earlier e2-edg02: identical.
- Gate OPEN (e2-edg03o, lane `work`, `rejections.py ... --base` the closed record): the ONLY difference is `global_array_reject_expressions.c` L37 (`g + i` in code, both modes): its rejection is gone
  (it is Flip A's row: "L37 (`g + i` in code)"). `array_reject_pointer_arith.c` L12/L17/L22, `reject_struct_member_arith.c`, `global_address_arith_cpp.cpp` are unchanged here because the forms are now built by the encoder and
  refused by A1's check_program with the same tag and line (`unsupported_expression`); they change when A2/A3 land. `forall_reject_base_arithmetic.c` L15 keeps its tag (edg02o had changed it to `unsupported_annotation`: fixed in edg03).
- Probes with the gate open (lane `work`, `build/e2-probe-2/`, c23, my own pre-check, not the Task 3 probe): code `*(p + 1)`, `*(i + p) + *(p - i)`, `int *q = p + 1`, `q - p`, `p < q`: built by the encoder and refused by A1's check_program;
  contract `p + 1 != NULL` and `if (a + 1)` and `m + 1 != NULL` (row parameter): `array_address_null_test`; `return a + 1;`: `return_local_address`; `p + 1 == p + 1`: `self_comparison`;
  `p < NULL`: refused (null constant); `(void *)p + 1`, `(void *)p - (void *)p`: refused by the pointee test (`void *`); `(void *)p < (void *)p`: refused at its type; `&g + 1`: refused at its constant;
  a loop invariant, a `check` and a contract with `p + i` / `p + 1`: the Part C texts; a pure function's body (called, with a contract) and a quantifier's function with `*(a + i)`: the M4.5f1 text;
  `cerastes_forall(ok, p + 1, 2)`: refused by the guard. An uncalled pure function without a contract is not encoded at all (its body is never read: not a hole).

## The gate table (each gate: what stands behind it today, A1 being in the tree)
"flag" = only the constant `kPointerArithmetic` (and `pointer_arithmetic_position()`) stops it in the encoder. With the gate closed everything below behaves as before this record.

| Gate (encode.cpp) | Closed by | Behind it, A1 in the tree | After A2/A3 (the lowering and checker accept the forms) |
|---|---|---|---|
| `operation()` padd/psubtract/pdiff in CODE | flag | A1's check_program refuses both nodes in every position, lowering raises an internal error on them | flag only |
| the same in a contract (`requires`/`ensures`) | `pointer_arithmetic_position()` (contract) | A1's refusal; C 4704-4710 for a value | **flag/predicate only: `*(p + i)` in a contract is `Deref(ElemAddr)`, which C accepts as `p[e]` once the form is allowed** |
| the same in a loop invariant / measure / `check` | predicate (annotation) | A1's refusal | **flag/predicate only** (`q == p + i` is accepted by every layer once built) |
| the same in a `pure` body or the function a quantifier names (`pure_body`, `forall`, `pure_fn`) | predicate | A1's refusal | **flag/predicate only** |
| a folded form (`const_depth != 0`: `ga + 2`, `&ga[3] - ga`, `&g + 1 == &h`) | predicate (`const_depth == 0`) | the same encoder refusals as today (report 3) | predicate only; widening is the coordinator's/advisor's |
| ordering `<` `<=` `>` `>=` of pointers (`pointer_ordering`) | flag/predicate | C 5686-5700 (the integer-type rule) | **flag only once A2 relaxes it** |
| the null-test detectors (`index_address`), `returned_local_address`, `same_pure_expr` | flag | none (they only add rejections) | n/a (rejections) |
| the quantifier's and the pure application's pointer-argument guards | flag | C 2845/2863-2875 only when the body reads through the argument; the pure guard `bare` check only for atom-named arguments | flag: **the only stop for a callee that does not read through the argument** |
| pointee test (`void *`, function pointer, pointer to array) | not gated (runs wherever the three kinds are built) | the IL's warning only | n/a |
| struct-copy rebuild (`root->elem_form`), `spell_range_arguments` guard | none needed (correct for every form) | n/a | n/a |

To open the gate in a composed snapshot: set `static constexpr bool kPointerArithmetic {true};` (encode.cpp, next to `pointer_arithmetic_position`); nothing else.

## Existing files whose outcome changed
None with the gate closed (rejections.py: 0 changed, 0 removed; regen: 7643 identical). With the gate open: only `global_array_reject_expressions.c` L37 (section 11, Flip A).

## Things for the others / open
- A1/A2/A3 interface I rely on: `c_text` of Add/Sub = `p + i` / `p - i` / `i + p` (no `&`, as il-analyst-2's note says), `user_spelling` true; **a rebuilt Add/Sub node loses its encoder spelling** (the struct-copy rebuild keeps the form; its text is the Builder's default `p + i` for `i + p`).
- Every consumer of an ElemAddr in encode.cpp read (`Kind::ElemAddr` sites at lines ~1290, 1632, 1661, 8168, 10834, 13249, 14950, 15238-15362, 16922, 17938, 22210, 23272, 23472): they read `->a`, the kind, or a constant-0 index; none reads the index of a Sub. The lowering (lower.cpp) and checker need the same read for every `->b` of an ElemAddr (il-analyst's: `Sub` index sign).
- Left for Task 3: the end-to-end probes need the lowering snapshot; the flag-open probes above stop at A1's check_program refusal.
- Not done: nothing in this half is deferred. Part A5 (Flips P) and Part B's encoder half (`is_encoded_assignment_kind`, `assignment_parts`, `bool += p`) are not started.
