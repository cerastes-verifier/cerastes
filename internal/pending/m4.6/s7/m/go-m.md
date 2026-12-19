# go-m (M4.6 session 7, orchestrator): Part M's code, encoder and VIR

Audit M0 (the pre-code read, `$S/auditor-m0-report.md`): **PASS, no blocking item**; seven should-fix items, all
taken. Record 0075 item 17 now has the paragraph "Amended before Part M's code (session 7 ...)": read it; it wins over
the designs. Build `design-m-encoder.md` (edg-backend-m) and `design-m-vir.md` (il-analyst-m2) with
`m0-decisions.md` and these changes:

1. **The order of `Builder::give_entry_args`** (Audit M0 S4). The encoder calls it once, for the entry form only,
   **after** every one of its own checks of `main`'s contract (a `requires` on `main` refused as today; an `ensures`
   that names `argv` refused at its C line, D2; any `ensures` atom on this entry refused at its C line; the partner rule
   for an `ensures` atom must never see the synthetic clause) and **before** the body and its annotations are encoded
   (an annotation read such as `CERASTES_CHECK(argv[argc] == NULL)` in `main` sees the place). The synthetic clause is
   identified **positively by a field** the Builder sets (not by its shape alone), and every encoder or checker rule
   that reads `requires_` names it explicitly (skips or requires it by that field). edg-backend-m states the call site
   in its report; il-analyst-m2 defines the field.
2. **The backstop's rejection cases** (S5): one `marej_*` self-test case each for a synthetic-looking clause with
   `c != nullptr`, with `string_atom`, with `implicit_atom`, whose base is `Formal(0)`, whose count is `1 + argc` or
   `argc + 2`; an entry that is `lemma`, `pure`, `predicate` or trusted; an entry with the two parameters and no body;
   an `ensures` that names `Formal(1)` under `old`; and the field-less twin of the real clause.
3. **Unnamed parameters** (note 4): the formals are whatever the encoder's `param_vars` names; il-analyst-m2's
   lowering reads them from the VIR and never assumes `p_argc__0`/`p_argv__1`. State the names in your reports (the
   lint reads them).
4. **`register`** on the parameters (note 3) is accepted as the entry (no semantic effect).
5. **Freeze:** when both halves build and il-analyst-m2's self-test proof holds (0 problems; every existing case's
   `.vpr` and map identical to `$S/base/st/`; only `ma_*`/`marej_*` new), **edg-backend-m** freezes into `$S/frozen/m/`
   (`cerastes`, `cerastes-fe`, `cerastes-vir-selftest`, `SHA256`, README last, the `src/` tree id with `git -C $W
   write-tree`-free means: `find src -type f | sort | xargs sha256sum | sha256sum` is enough) and reports. Then the
   orchestrator starts the proofs (edg-backend-base), the tests (test-mutator-m) and Audit M.
6. **Expectation:** no existing program's Viper or map changes; no existing test's verdict; no existing self-test
   case. Any of these is a STOP.

Machine shares in the code phase: edg-backend-m 1, il-analyst-m2 2. Builds through the flock, `-j 6`.
