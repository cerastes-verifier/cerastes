# il-analyst-p report 1 (S15 session 2)

**Outcome:** the texts of record 0078 item 6 for a scalar and a structure exist, need no `inhale`/axiom/trusted row, and verify; every wrong variant fails at its own row [R]. Texts, times, variants: `build/s15/s2/row-shapes.md`.

**Recommendation:** one clause per permission, flag and value per leaf, one liveness row per block, last. The one-conjunction form is no faster [R].

**Over 60 s** [R]: three `const` structures (each `int[8]` + `char[8]`) in one function: median 88 s split, 71 s conjunction, under load 20-40; 53 s nearly idle. The cost is the array leaves. Today's mutable structure of the same type: 57 s for one, over 180 s for two or three (not a new text; a fact about the pin's Viper, hand-modelled twins of record 0044's shape are the encoder's own output here).

**Soundness condition, for the encoder and the lint** [R]: a liveness row per leaf is vacuous from three leaves on (`assert false` verifies), and invisible at two (correct program verifies, nothing fails). Exactly one `lv` row per block; test it with `assert false` over a structure of three or more leaves.

**Caveats** [I]: the const texts are hand-modelled (gen.py) on the pin's Viper for `const int K[1]` and a mutable structure global; the real lowering's text differs in the callee and body rows, so the times are estimates of its cost, to be re-measured on the built encoder with 2 and 3 objects. Function pointers and `bool`/enum leaves were not timed. Timing was on a loaded machine.

**Decisions needed:** none. **Counsel calls:** none. **Source files changed:** none. **Processes left:** none.
