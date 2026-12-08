# S9 evidence from M4.5f4 session 2 (Audit CL round 1)

Hand-written Viper by the soundness-auditor (Audit CL, build/m4.5f4/s2/auditor-report-CL-1.md, condensed in
`internal/pending/m4.5f4/s2/README.md`): each is lint clean with and without M4.5f4's Part C lint, because the lint does
not check the content of a token row's exemption (S9's admission (A), `internal/notes/s9.md`).
- `t02_ordinary_nofree_tok_exempt.vpr`: an ordinary loop without `free`, the back-edge token row exempting the body's
  node: Silicon VERIFIES (a leak per iteration). `t03_ordinary_nofree.vpr`, the honest row `false`: fails.
- `t04_return_in_loop_end_row_exempts_local.vpr`: a `return` in a loop, the function-end token row exempting a local:
  VERIFIES. `t05_return_in_loop_end_row_false.vpr`, with `false`: fails.
- `r07_fodonly_tok_exempt_bodyvar.vpr`: a loop's token row exempting a body variable: VERIFIES.
None is output of the encoder; each is a second-gate admission for S9 to close.
