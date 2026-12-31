# C3 with eight `static` locals: diagnosis (il-analyst-C6, S19 session 2). Nothing built.

**Outcome.** The program verifies with a larger Java stack: `-Xss160m` (49 s, 6.3 GB) and `-Xss192m` (49 s) on clang4,
`-Xss1g -Xmx8g` here (29.6 s, 4.7 GB). At the driver's `-Xss128m` it ends in `StackOverflowError` (47 s, 6.7 GB).
**No row of `main` nests deep** (longest line 273 characters; no long `&&`, `||`, sum or conditional). The depth is the
statement sequence: Silicon consumes each statement inside the continuation of the one before it. The full trace at
overflow (`-XX:MaxJavaStackTraceDepth=2000000`) has 187,940 frames, 2,840 `executor$.exec` and 1,658
`consumer$.wrappedConsumeTlc` spread from the bottom of the stack to the top: about 200 frames a row.

**Rows of `main`** (954 lines, 793 `assert`): 9 calls x 8 statics x 12 asserts (+ 1 assignment), all written by
`call_atoms` for the atoms of the escaped `static` locals that every function without a body takes:
non-null, well-formedness, in bounds, `perm(v_int) == write`, `perm(d_int) == write`, the flag, the value range,
liveness `> none`, `amt := perm(..)/9`, `none < amt`, `amt < write`, liveness `>= amt`. Rows grow as calls x statics.

| statics | lines of `main` | at -Xss128m |
|---|---|---|
| 5 | 405 | verified, 20 s, 2.7 GB |
| 6 | 562 | verified, 26 s, 4.5 GB |
| 7 | 745 | verified, 34 s, 5.1 GB (fails at -Xss96m) |
| 8 | 954 | StackOverflowError (verified at -Xss160m) |

**A change of the lowering that keeps every row's value:** none is small. There is nothing to split or balance. Joining
rows into one `assert` keeps one consume level per conjunct (not measured how much stack it would save), and fewer rows
means dropped checks. What would end it: the driver's `-Xss` (src/driver/silicon.cpp 79, not S19's column, and a stop),
or fewer atoms per call for a function without a body (rule text, M8). My advice: leave it at M8, with "eight escaped
`static` locals beside nine such calls overflow Silicon's stack" as the pinned fact.

Evidence: `$S/c3/c3_static8.vpr` (+ .map), `$S/c3/run-xss128m.log`, `$S/c3/sil-1g.log`,
`$S/lane-runs/il6-c3a` (5, 6, 7, trace), `il6-c3b` (160m, 192m, 96m), `il6-c3c` (frame counts).
