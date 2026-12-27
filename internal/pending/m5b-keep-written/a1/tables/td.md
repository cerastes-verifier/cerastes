# T-D: recordings of the six suites that show an il_display of a constant (pin 9a224d16f2)

Method: `S/tools/td.py` over the recording files (`.NAME.rto/*.txt`) of the six suites: a display block headed
`... constant@ADDR` or `constant#N` with `kind: ck_...`.  "could change" = the file holds such a block with no `expr:` line and a kind that a
literal, a zero of the front end's own or an address can have (an upper bound: not every such constant will get
a field, e.g. a front-end-made size or index).  Not run: no suite was run with the field; `match_regex` tests on
il_display output were not looked at (an added line changes them only if the regex spans it).

| suite | recording files with a constant | of those, could change | tests (.rto) with a constant | tests that could change |
|---|---|---|---|---|
| changes | 28 | 28 | 17 | 17 |
| regressions | 3 | 0 | 1 | 0 |
| imported | 0 | 0 | 0 | 0 |
| edg | 64 | 17 | 3 | 2 |
| cwg | 0 | 0 | 0 | 0 |
| stdlib | 0 | 0 | 0 | 0 |
| **total** | 95 | 45 | 21 | 19 |

**For the plan's threshold (fewer than 40):** by test 19 (could change), by recording file 45, of which 22 are `default.*` or
`edg_x86_64[_cp].*` (the two configurations of the suite runs).  The tests: changes/EDGcpfe24848, changes/GH-postfunc, changes/GH-postfunc-c, changes/GH-postfunc-cls, changes/GH-postfunc-inherit, changes/GH-postfunc-inst, changes/GH-predicate-instance, changes/GH-reg, changes/GH-result-name, changes/GH-result-name-member-il, changes/GH-result-name-unnamed, changes/GH-spec-only-block-ok, changes/GH-spec-only-block-ok-c, changes/GH-spec-only-file-ok, changes/GH-spec-only-file-ok-c, changes/GH-typedef-fn, changes/GH-typedef-fn-result, edg/cmeerw/gnats-26294-fn-disp, edg/cmeerw/gnats-27628-display.

## The files

| recording | constants | could change |
|---|---|---|
| tests/tests/changes/.EDGcpfe24848.rto/default.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_legacy.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_legacy_cp.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_macos_like.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_macos_like_cp.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_variants.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_variants_cp.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_windows_like.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_windows_like_cp.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_x86_32.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_x86_32_cp.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.EDGcpfe24848.rto/edg_x86_64_cp.1.1.txt | 1 | yes (1) |
| tests/tests/changes/.GH-postfunc-c.rto/default.1.1.txt | 3 | yes (3) |
| tests/tests/changes/.GH-postfunc-cls.rto/default.1.1.txt | 63 | yes (53) |
| tests/tests/changes/.GH-postfunc-inherit.rto/default.1.1.txt | 25 | yes (22) |
| tests/tests/changes/.GH-postfunc-inst.rto/default.1.1.txt | 16 | yes (10) |
| tests/tests/changes/.GH-postfunc.rto/default.1.1.txt | 10 | yes (10) |
| tests/tests/changes/.GH-predicate-instance.rto/default.1.1.txt | 7 | yes (5) |
| tests/tests/changes/.GH-reg.rto/default.1.1.txt | 53 | yes (40) |
| tests/tests/changes/.GH-result-name-member-il.rto/default.1.1.txt | 11 | yes (11) |
| tests/tests/changes/.GH-result-name-unnamed.rto/default.1.1.txt | 9 | yes (9) |
| tests/tests/changes/.GH-result-name.rto/default.1.1.txt | 11 | yes (6) |
| tests/tests/changes/.GH-spec-only-block-ok-c.rto/default.1.1.txt | 5 | yes (5) |
| tests/tests/changes/.GH-spec-only-block-ok.rto/default.1.1.txt | 11 | yes (5) |
| tests/tests/changes/.GH-spec-only-file-ok-c.rto/default.1.1.txt | 2 | yes (2) |
| tests/tests/changes/.GH-spec-only-file-ok.rto/default.1.1.txt | 3 | yes (3) |
| tests/tests/changes/.GH-typedef-fn-result.rto/default.1.1.txt | 3 | yes (3) |
| tests/tests/changes/.GH-typedef-fn.rto/default.1.1.txt | 20 | yes (18) |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/default.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/default.2.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/default.3.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/default.4.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/default.5.1.txt | 5 | yes (2) |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/default.6.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/default.7.1.txt | 5 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy.7.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy_cp.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy_cp.2.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy_cp.3.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy_cp.4.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy_cp.5.1.txt | 9 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy_cp.6.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_legacy_cp.7.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_macos_like_cp.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_macos_like_cp.2.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_macos_like_cp.3.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_macos_like_cp.4.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_macos_like_cp.5.1.txt | 9 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_macos_like_cp.6.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_macos_like_cp.7.1.txt | 5 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_variants_cp.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_variants_cp.2.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_variants_cp.3.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_variants_cp.4.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_variants_cp.5.1.txt | 9 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_variants_cp.6.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_variants_cp.7.1.txt | 5 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like.6.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like.7.1.txt | 4 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like_cp.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like_cp.2.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like_cp.3.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like_cp.4.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like_cp.5.1.txt | 9 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like_cp.6.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_windows_like_cp.7.1.txt | 4 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_x86_64_cp.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_x86_64_cp.2.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_x86_64_cp.3.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_x86_64_cp.4.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_x86_64_cp.5.1.txt | 9 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_x86_64_cp.6.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-fn-disp.rto/edg_x86_64_cp.7.1.txt | 5 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/default.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/edg_legacy.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/edg_legacy_cp.1.1.txt | 6 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/edg_macos_like_cp.1.1.txt | 6 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/edg_variants.1.1.txt | 3 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/edg_variants_cp.1.1.txt | 6 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/edg_windows_like_cp.1.1.txt | 6 | no |
| tests/tests/edg/cmeerw/.gnats-26294-local-disp.rto/edg_x86_64_cp.1.1.txt | 6 | no |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/default.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_legacy.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_legacy_cp.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_macos_like.1.1.txt | 17 | yes (4) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_macos_like_cp.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_variants_cp.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_windows_like.1.1.txt | 17 | yes (4) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_windows_like_cp.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_x86_32.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_x86_32_cp.1.1.txt | 19 | yes (6) |
| tests/tests/edg/cmeerw/.gnats-27628-display.rto/edg_x86_64_cp.1.1.txt | 19 | yes (6) |
| tests/tests/regressions/.gh-725-il.rto/default.1.1.txt | 2 | no |
| tests/tests/regressions/.gh-725-il.rto/edg_windows_like.1.1.txt | 1 | no |
| tests/tests/regressions/.gh-725-il.rto/edg_x86_64_cp.1.1.txt | 2 | no |
