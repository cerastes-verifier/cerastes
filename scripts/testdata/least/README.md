# Fixtures of the least statement (record 0081 item 7; `LeastStatementTests` in scripts/test_lint_viper.py, `LeastClassTests` in scripts/test_lint_mutate.py)

`<shape>.c` is a program in which a callee keeps part of one element's read share (twice) and a read lend of the whole
range follows.  `<shape>.vpr` and `<shape>.vpr.map` are the encoder's output for it (M4.5e1f Part A, `--std=c23`; the
map's paths cut to `least/`).  `<shape>.base.vpr` is the file the session's base (tree 57ece29be0) emitted for the same
program, without the least statement.  `element_array.base.vpr.map` is that base file's map, for
`ElementRowAtOffsetTests` (the rows of `reads(p[i])` at an offset over a structure with an array member).

`copy.*` is record 0081 item 5 (Part C): two structures' array members (`int`, `char`) copied after `keep_slot`, guarded
(`*d = *s`) and unguarded (a global source).  `copy.vpr` and `copy.vpr.map` were emitted before
question 1919's rule: the encoder now takes the first slot at `t = *s` in `f` (`owns(*d)` is a second atom of the
element type there; at `*d = *s` it is the copy's own destination).  They stay as the lint's fixture, whose rule does
not depend on that choice;
`copy.base.vpr` is the output of the tree with Part D and without Part C, which takes the first element's share.

`loop_*` are record 0081 item 6 (Part P; `LoopLeastTests` in scripts/test_lint_viper.py, `LoopLeastClassTests` in
scripts/test_lint_mutate.py): a function in which `keep_slot` keeps part of one element's read share and a loop
reads the range.  `loop_guarded` is a guarded range (`g == 0 || reads_range`), `loop_parts` the two array parts of
one `reads(*s)` atom (the marked rows' sum form), `loop_heap` a heap array part (`calloc` of a structure with an
array member), `loop_main` `main`'s `argv` (a `kb__` count and the entry's `amt_0`), `loop_nested` two nested loops.
`<shape>.vpr` and `<shape>.vpr.map` are the encoder's output (M4.5e1f Part P, `--std=c23`; the map's paths cut to
`least/` and to `vlibc/`).
