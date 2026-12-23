# edg-fork report 1: FP (where the fork accepts the attribute)

**Outcome: approach 1 works** [R]. The typedef's own function declarator counts for a flagged attribute; the attribute
stays on the `tk_routine` entry (location `al_post_func`), parameters in scope; in the `il_display` output a condition's
parameter is `{1,0}` and a named-result `ensures` has the result `{1,0}` and the parameters one level up, as on a
function. Item 12's tests pass in C23 and C++20; `GH-postfunc-err*` and `GH-result-name-err*` keep their recordings.
Approach 2 was not tried. No IL layout, enumeration or `il_display` change. Details and the series: report 2.
