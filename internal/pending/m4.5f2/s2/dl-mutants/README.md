# Audit DL's re-read (M4.5f2 session 2): the four mutants that lint clean and verify a must-fail test

Hand-edited Viper of emitted must-fail tests (with their `.map`), kept for the lint's freeze (S9) that closes the two
admissions of `internal/notes/s9.md` ("Open after audit DL's re-read"): `D_inner_owner_loop_launders_token` (B: an
owner-site inner loop in `pred_loop_dispose_drop_node.c`'s predicate loop), `HM_end_row_names_local`,
`HC_end_row_names_formal` (A: the end token row's exemption over a local or a formal; `heap_leak_main.c`,
`heap_consume_leak.c`) and `HL_tok_ex0` (A at a loop's back edge; `heap_loop_alloc_leak.c`). Each lints clean with
the lint of Commit 4b and verifies in Silicon; each test's own emission fails with one `leak`. The rest of both rounds'
mutants is in `build/m4.5f2/s2/lint-corpus/DL1` and `DL2` (git-ignored, in the session's worktree).
