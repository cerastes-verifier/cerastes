# edg-fork-744, report 1: the table (2026-12-23 14:20Z)

Table: `$S/744/table.md`. No question blocks; I go on to the code.

- [R] On the fork's tip `7ca74c058a` every pointer/reference/array/callback/member-pointer pair of the table is silent in
  C23, C17 (gnu mode) and C++20, in both orders (`$S/744/probe/parent.txt`). Old-style `int ()` in C17 and `noexcept`
  are errors already.
- The rule: a parallel walk after `skip_typerefs`; the same entry ends it; shapes that cannot be walked in parallel are
  the error if either side reaches a flagged list, else nothing.
- **For you (does not block; outside this rule):** [R] `--il_display` (`probe/targ_il.txt`): `S<F *>` and
  `S<int (*)(int)>` are ONE specialization (one `a_type` entry), and its member keeps the type of whichever template-id
  came FIRST. So `U<int (*)(int)> c; U<F *> d;` gives `d.q` no contract, silently (the other order gives a plain one the
  contract). The typedef walk cannot see it (one entry on both sides). It matters only if cerastes verifies a program
  with such a class template; what I would do: record it beside §5.16's list and let cerastes refuse a function
  typedef with a contract as (part of) a template argument, or give it its own fork rule later.
- Lookup merges (using-declaration after typedef, two using-directives, two using-declarations, inline namespace) stay
  silent for the pointer forms too: named in the table, not built.
