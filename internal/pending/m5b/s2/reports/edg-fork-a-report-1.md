# edg-fork-a, report 1 (table T-A), 2026-12-23 ~18:28Z

**Outcome.** The table is `$S/a/table-TA.md` (il-analyst's IL column merged). (b) raises no blocking question; A1 can be coded now.
A2: the carrier is an event of Part P's interface, not a diagnostic. No source change yet; fork worktree `m5b-fork-a` is clean at
088182e8b1 (a temporary trace in `attribute.c` was built, used and reverted; the stock build was rebuilt clean). Parent binaries:
`$S/a/base-bin`.

**What the probes show** [R]
- Accepted today before the `;` of a spec-only attribute-declaration, and silently dropped: another standard attribute (before, after
  or in the same list), GNU `__attribute__`, `alignas`, `__extension__` (file/namespace; a block refuses it), unbraced `extern "C"`.
  In a block the leftovers are not moved to the next statement; a registered non-spec leftover is error #1866.
- Every `;`-less form, for/if/switch init, dependent statement, storage class or type keyword, class scope: already an error.
- A2: dropped with a written Viper file (il-analyst): attribute-declarations at file/namespace/linkage/`__extension__`/class scope,
  before `static_assert`, around tags and enums without a declarator, type-ids (`sizeof`, casts, compound literals), `(void)`, and more;
  also kept in the IL but never checked by cerastes: attributes of using-declarations/directives and namespaces.
- A diagnostic raised by `--diag_error=<n>` is silenced by `#pragma diag_suppress <n>` in the source and by `--no_warnings`: unsound
  as a carrier. All 3049 accepted probe cases pass `scan_attribute`/`scan_alignas_construct`, so an event raised there loses none.

**Decisions for you** (my recommendation, which I will take unless told otherwise)
1. A2 reports **every** attribute that is not registered (not only dropped ones): "dropped" cannot be told at the ~30 drop sites.
   Consequence for the pin move: its reader applies the IL allow-list to these events, so it also refuses a non-allow-listed attribute
   on an entity cerastes never walks. Stricter only.
2. A2 sits on edg-fork-p's list (`$S/p/table-TP.md` §0: new enumerator `ppek_unregistered_attribute`, field `name`,
   `record_preprocessing_event` extern). I need P's commit(s): I would cherry-pick them into `m5b-a` once they exist and put A2 on top
   (the assembly takes P before A). A1 does not wait. Please tell edg-fork-p, or tell me P's commit ids.
3. A1: `[[]]`, a trailing comma and `[[using x: ...]]` stay accepted (no attribute); a label or `case` before the block form stays
   accepted; `extern "C" { }` stays accepted; everything else in the list above is one new error at the prefix.

**Not checked:** Microsoft mode (`[...]` blocks, `__declspec`); PCH (Part P's). `_Alignas` is not recognized in C23 under
`--clang_version=210108` (error either way).

**Next:** A1's code and tests (both forms, C23 and C++20, `-ok` companions), then A2.
