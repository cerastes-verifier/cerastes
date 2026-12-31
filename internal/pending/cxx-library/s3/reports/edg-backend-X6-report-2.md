# X6b: the four additions are built; x8 against x9 only adds refusals
**Outcome.** S/x-fix5.diff (whole, against x-final3's tree, x-fix4 included; applies on x2, s-final3 on top), S/x-fix5-only.diff, S/frozen/x9. -Werror, format.sh --check (190), --selftest 6113. C++ scan on x9, both libraries: 13931 runs, 0 differ each.
1. `around_transparent` climbs inline and unnamed namespaces in `outside_every_namespace` (its one use: `kFindable`). Also in `global_constant` and in `written_function`'s "global", which stopped at the first namespace the same way. `written_value` asks about classes only; `written_homes` climbed inline already.
2. `read_using` reads twice: as before, and with `;` `=` `,` honoured only outside `( [ { <: <%`, where a `=` behind a `::` or a `<` ends nothing. Nothing counted before is lost; unbalanced brackets take every word to the end of the text.
3. A header's scoped enumerator (`kLibraryMember`) counts when any using-declaration holds its word.
4. `written_homes` reads `using_directives` too; no scan moved.
**RX4's p/**: u1, u2, u3, d2 (both libraries) and y1 (libstdc++; libc++ lacks its header) now C9; every other verdict as x8.
**Other sets** (192: RX2 q, e2; RX3 h, m, n, l, k, ev, g; orch/c3; my enum and probe): x8 against x9, 0 differ.
**Self-test rows** hold 2 and 3; none can hold 1 or 4 (back end), so 1 needs a test with a system header (the fixture is not mine).
**Not run:** check.sh, script self-tests, session tests, mutants, prover runs, C scan. No counsel call. Nothing of mine still runs.
