# edg-backend report 3: Task 3, the close-out drafts (uncommitted in the worktree; drafts until audit round LW)

Docs were not built and check.sh was not run, as asked. Files edited: internal/encoding.md, doc/modules/ROOT/pages/dev/soundness.adoc, doc/modules/ROOT/pages/dev/testing.adoc, scripts/check.sh.

(a) internal/encoding.md: a paragraph "The type witness (M4.5e1e2 Part W, record 0064 item 17; question 405)" at the end of section 6 (Linting), just before section 7, beside the `// cerastes:result`
and `owning-global` tag text of that section. It says what the comment names (`<ref>=<type>` entries, which methods carry it, on `program_start` per global and `static` local), that it adds no line so every `.map` is
byte-identical, that the lowering writes it from the VIR type (const and typedef'd structure pointers get the pointee's entry, `struct S **` none), what the lint refuses (missing entry, entry naming no
`alloc_struct_` method, a root named twice, an entry for an undeclared name, no per-variant fallback), and what it cannot do (the lint cannot know the C type).
(b) soundness.adoc: one bullet in the list of lint rules after the `wildcard` bullet (a row group rooted at a formal, result or global is read under the type the head names; missing or wrong entry refused).
testing.adoc: after "`scripts/test_lint_viper.py` tests the lint." in "The Viper lint", a paragraph naming scripts/lint_mutate.py (mutation classes over a `.vpr`) and scripts/lintcmp.py (the set difference of two
lints' problem lines over corpora) as the tools that prove a rule; and the "full check" list item now reads "the lint and its two proving tools (`lint_mutate.py`, `lintcmp.py`)". No C++ appears in the added text.
(c) scripts/check.sh, two lines after `python3 scripts/test_lint_viper.py`:
    python3 scripts/test_lint_mutate.py
    python3 scripts/test_lintcmp.py
Both files exist (the lint-owner's); I ran each once on the Mac: test_lint_mutate.py "Ran 24 tests ... OK", test_lintcmp.py "Ran 12 tests ... OK". shellcheck scripts/check.sh: clean.
Not added: box_lane.sh's --self-test (was never in check.sh); say if wanted. VIR_CASES_MIN is not changed here (it is set in the preflight to the final count; the baseline is 3631).
