# il-analyst-d report 2 (M4.7 s5): Audit R's N6
Added to `$S/q749-wt/src/viper/selftest_cases84.inc`: `fnptr_kcrej_element_of_another_type` (`&table[0]` of a `K1` table typed `K2 *`, passed to a `K2 *` parameter) and `fnptr_kcrej_return_element_of_another_type` (a `K2` function returns
`table[0]`); each draws exactly one diagnostic, from `check.cpp` [R: must-contain replaced by a bogus text, "got 1"]. No existing case had either. Self-test: 5121 lowering / 1531 rejection, 0 problems [R].
`$S/il-analyst-d/fix.patch` refreshed (lower.cpp and cases84 against ref q1); binaries in il-analyst-d/bin refreshed. My two files pass format; `check.cpp` and `selftest_cases83.inc` still differ from the style at ref q1's content
(a whole-tree `format.sh` of mine reformatted them; I wrote q1's blobs back, so q749-wt holds them as before) [R]. No process left.
