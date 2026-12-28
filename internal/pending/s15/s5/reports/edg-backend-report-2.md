# edg-backend report 2 (S15 session 5: the proof of Part M, snapshot m2 = 6276e3ea08)
**Outcome: STANDS, with no difference beyond the ones named. No decision needed; nothing changed outside $S.**

The result lines, with their evidence paths, are in `$S/M2-PROOF` [R].
- Viper: 37,672 base files, 0 differ; 726 new files, all of const_mem_*, const_ptr_init_*, the new doc examples and const_array_reject_ptr_global_init.c (1540).
- Self-test: 11,894 base files the same; 132 new files; 6,013 / 1,934 cases, 0 problems.
- Refusals: changed records only in the five pins of 1545 and the two of 1540; texts otherwise differ only in Part P's two files. fnptr_node_reject_const in C++: same tag and line, another text, as expected.
- 1545's five base files run by m2's binary give exactly the outcomes 1545 names.
- One thing seen, not a difference: the new C++ text of fnptr_node_reject_const ends "... is built (M8, record 0078 item 10) is not supported by \"cerastes verify\"": the reason is followed by the generic "is not supported", which reads doubled. For the encoder's owner if wanted.

## How it was run
`REJ=0 tools/proof.sh m2 m2-wt m2 16` (load 64-99), `tools/rej8.sh m2 8` beside it (one run for each rejection; record derived by tools/rejrecord.py), `tools/pins1545.py m2` (10 verifier runs through memrun, 2 at a time). Regeneration 19:19-19:31Z, refusals 19:18-19:29Z.

## Counsel calls
None.
