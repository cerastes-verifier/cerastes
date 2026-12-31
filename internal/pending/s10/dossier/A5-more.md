# A5 extras (see A5.md)

## More on the meetings
- Audit J (`internal/pending/m4.8/s3/audit-J/report.md`, programs in `p/`, Viper in `vpr/`, `vpr2/`): tried named and
  capped amounts in loops (`a1`-`a5`, `w3`-`w6`, `m*`), kept values beside carried permission (`kv*`, `t*`, `u*`,
  `b*`), S21 item 7 over const atoms (`c*`, `q9w`-`q19w`, `rs*`), orderings in S19's positions (`o*`, `q1`-`q4`),
  2243 (c) spellings (`g_*`, `h_*`, `k*`). None wrong-verified. Do not repeat these shapes unchanged.
- Audit J note 3: a written `owns(*c)` with `c` into a local array of structures ends in exit 3 (right programs).
- D/0087 "The lint" (l.251): a row of item 7 dropped or weakened alike at both places passes the lint; only tests
  find it. D/0088: neither lint nor inverse tool sees one meaning of `<` written for the other.
- D/0086 "Not built" (l.98): third keeping call over one object; several keeping calls in one expression; a
  conditional argument that reads memory; structures of about 450 cells crash. All exit 3 or crash.

## Known verified-and-wrong forms at the joins (one ledger line each)
- `cerastes_forall(f, p + 1, 0)` with a dead `p` in the older positions; `cerastes_strlen(s)` of a freed `s` in a
  plain `check` (`internal/pending/m4.8/s3/reports/audit-Q-report.md:31`).
- A dead pointer in the guard of a quantifier in the new positions (same report, note 3; programs
  `internal/pending/m4.8/s3/audit-Q/guard_*.c`); without the quantifier it verifies too.
- `!(p <= q)` over two null pointers (`internal/pending/m4.8/s3/audit-D/p/a08*`, `d06*`).

## Page claims the audits found wrong (fail closed; the tool refuses or forgets more than the page says)
`audit-D2/report.md` F1-F8, `audit-D/report.md` B3-B7, S4-S7.

## Open mutation units at loops (origin at the base; `survived`)
`block_rows`: "cannot put the list back together after the loop" (260, 260, 236, 125), "an iteration ... still owns an
allocation" (214), "ends without owning the whole allocation" (206); `loop`: "owns `x`, which may be `y`" (124),
"ends with `x` holding something other than what it began with" (94), "enters this loop without owning" (68).

ready
