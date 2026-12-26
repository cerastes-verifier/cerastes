# il-analyst-i, report 1 (S15 session 1): T-I and T-A's evidence

**Outcome.** T-I: every kind Part L accepts has one definite last statement; none ends in an `if`, a loop, several paths or a
later write of a call's result. T-A's evidence: done. No source edited, no Silicon run, no counsel call.

- Full tables: `build/s15/s1/table-t-i.md` (rows and traps), `build/s15/s1/table-t-a.md`.
- Probes, dumps, Viper: `build/s15/s1/il-analyst-i/`.

**The statement that ends it** [R: il_display of the probes, encoder code, Viper through the no-Silicon hook]
- Every auto `const` local with an initializer is `initk_dynamic` with one `stmk_init` per declarator, C23 and C++20, constant
  or not; no `initk_static` among the autos probed. So the constant-at-declaration branches of `declaration()` are not reached
  by an auto local.
- Scalar, pointer, function pointer: the one `Decl(var, x)` pushed last by `initializer()` (`encode.cpp:42807`).
- Array, structure: `Decl` at `stmk_decl` (42469), then stores/copies/fills at `stmk_init`, straight line; the last of them.
- Array writing no element (`= {}`, C++ `{}`) or without an initializer: the `Decl` itself.

**For the orchestrator and edg-backend**
- T1: another declarator's statements stand between an array's/structure's `Decl` and its stores (`const int m1 = 1,
  m2[2] = {1,2}, m3 = m2[0];`). Record 0078 item 2 ("before any statement that is not of its initialization") is wrong for
  that; `interface-notes.md` §3 already allows it. Decision: amend the record's sentence.
- T2: `const int a[3] = {};` pushes nothing at `stmk_init` (`array_initializer` only sets `var->zero_filled`, 4882): apply
  `freezes` to the `Decl` already pushed (interface-notes §3 says so).
- T3: record 0078 item 2 freezes a structure without an initializer at its declaration, but with the struct gate (42328)
  removed, 42413 (`initk_none && is_const_object`: "a const local variable without an initializer") refuses it. Recommended:
  let a structure through at 42413 as the record says (scalars stay refused), or amend the record to keep it refused.
- Refused today and not built by Part L: `const int m[2][2]` (rows), designated array lists, `?:` structure values,
  declarations in a condition. The const function pointer as a cell (42432) and the const structure local (42328) are the
  gates Part L removes.
- Folding: the IL folds reads of a `const` scalar (`const[int 7 {expr=k}]`), but the reader re-encodes `expr`, so the cell is
  read. `case k:` of an address-taken `const` is refused at 19317 (the flip); `case a1[2]:` and `case st1.y + 10:` are
  refused by another rule (0032 item 10) and stay.
- Own initializer: `h(&k)`, `{h(k), 1}`, `{hs(&s)}`, `*(&k)` are refused today. `h((int *)&k)` is refused only at the
  conversion, so after Part C the own-initializer check must catch it (not testable yet).

**T-A** [R] `address_taken` is set by code and static initializers, **not** by `requires`, `ensures` or `check` (the
`eok_address_of` is in the attribute's expression all the same). Scalar constants fold everywhere; a member of a `const`
structure global folds only for C++ `constexpr`, never in C.

**Not run:** `dik_zero` was produced by no probe; `volatile`, `_Atomic`, VLA, ghost locals not probed; invariants,
reference binding and headers not probed for T-A.
