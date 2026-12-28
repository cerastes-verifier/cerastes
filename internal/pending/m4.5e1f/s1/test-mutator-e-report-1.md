# test-mutator-e, M4.5e1f s1: Part C's tests (2026-12-27, 03:23Z to 03:40Z)

Paths: S = build/m4.5e1f/s1, M = S/test-mutator-e. Binaries: S/frozen/p1 (new), S/frozen/d2 (base). No counsel call.

## Files (S/cp-wt/tests/memory, 16 new, `git add -N`; nothing existing changed)
- struct_array_copy_after_keep{,_kinds,_pointer,_nested,_global}.c (verified, native-ok, c23 and c++20).
- negative/<each>_vacuity.c (`check`; kinds has three, L45 L54 L63) and negative/<each>_gone.c (`permission` at the copy; kinds has three, L67 L76 L85).
- negative/struct_array_copy_after_keep_two_ranges_pin.c (question 1917: beside `reads(*q)` of the same structure, `permission` L27).
- The plain form's three files are the drafts unchanged. Headers: 14371 of 14371 ok, 0 orphan goldens.

## Runs (16 files x 2 modes; -j 2; every verify through memrun)
- p1: all at their `expect:` lines (M/run-p1.log, and M/run-p1-kp.log for the kinds positive's last form).
- d2: the 5 positives and the 5 vacuity twins report `permission` at each copy (no `check`); the 5 gone twins and the pin are at their `expect:` lines (M/run-d2.log, run-d2-kinds.log, run-d2-kp.log).
- Section 5 (M/times-table.txt): 0 of 32 over 1.5*base+10. Sums d2 163 s, p1 199 s; max p1 14.1 s (kinds_vacuity c23, base 6.4, limit 19.6). Pin 7.0 / 7.7 s.

## Smoke sweep (S/test-mutator-b/probe.py; M/smoke, M/smoke-check.txt; c23 vprs, statement lines identical in c++20)
| set | probes | reported | unreported |
| new tests (15 files; the pin holds no statement) | 78 | 72 | 6, explained |
| self-test least_copy* (p1's selftest; 26 files byte-identical to il-analyst-5/st) | 22 | 22 | 0 |
The 6: kinds_gone, statements after the expected failing `assert none < t__5` in copy_chars (4: the `p` and `b` members) and after `assert none < t__8` in copy_ptrs (2: `b`). A probe placed BEFORE the first such statement of each method is not reported either (M/smoke-before), so the earlier failed row ends the path, not a statement. The same statements are all reported in the kinds positive (18 of 18).

## Wrong predictions of mine (my new programs; each fixed; no `expect:` line number or category changed)
1. `(void)t;`: rejected unsupported_expression (a struct used as a value).
2. `_Bool` is undefined in c++20: now `bool`.
3. `(void)t.n;`: rejected unsupported_expression (member access not used as a value).
4. `int z = t.n; (void)z;`: EDG warning 550 in c++20 only; the three kinds functions now return `t.n` (return type int).
5. Kinds positive, `CERASTES_CHECK(t.p[1] == s->p[1])`: `lifetime` L52 (comparing pointer values needs the pointee live). d2 says the same with no keeping call (M/probe/ptr_value.c), so not Part C's. Now `t.n == s->n`: the pointer member's copied VALUES are checked by no test.
Before the first run that got past the front end I also moved the given-away element of kinds_gone to a non-first slot (char c[2]; p[1], b[1] with [0] kept).

## Not run / not mine
The lint over the new tests' Viper (lint-owner; fixtures from p1 with maps in M/vpr, 32 files); the mutation lane; whole suites; the other machines. check.sh's VIR_CASES_MIN is 5555, the self-test writes 5568 (a floor; edg-backend's).
