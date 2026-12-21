# auditor-r report 1 (M4.7 session 1): Commit R, the 20-minute read (saved by the orchestrator from the hand-back; condensed)

**Verdict: PASS on points 1 to 3 (no blocking finding). Point 4 (the proof) not determined at the hand-back (21:33Z): the proof's report did not exist.**
Read: `git diff -- src tests`, sha256 5388d0a9f5a0cfe84822097d4f135459c9dd2017a53f83abb2fbd72f4f2dc452; encode.cpp sha256 7fbc9e6f...8575744 (the hash edg-backend-r built).
- Point 1 PASS [R]: 18 files, 24 lines out and in (7 in encode.cpp, one in each of 17 tests), each the old line with exactly one substitution; modes, line counts, tags, positions, conditions unchanged; the 17 test lines all start `// Pins:`; no script reads `Pins:`; no expectation holds an old text; clang-format clean (not vacuous: a deliberate break gives rc 1).
- Point 2 PASS [R]: every reworded home is M8 in the plan's §1 (or the record draft / F1's site list for :44312); no reworded message is reachable by a form in "Form built".
- Point 3 PASS [R]: 3 lines still name M4.7 (encode.cpp:17036, :43782, reject_struct_function_pointer_member.c:4), all built by later parts; HEAD had 27.
- Point 4: compare.py must show non-zero equal file counts, no ONLY-BASE/ONLY-NEW, a non-empty CHANGED set differing only by the home, each of the 7 strings in a pair; a string no test reaches is covered by this read only: say which.
Findings:
1. Should fix (comment): reject_not_invalidating_typedef_used.c:4 now says "unsupported_type at the use (M8)" of a pointer whose unmarked case Part A builds: leave at (M4.7) or say both.
2. Note: encode.cpp:7638 also serves `not_invalidating`; §1 and the draft do not name it: the record should.
3. Note: encode.cpp:44312 is reached through computed_type_reason (:42946) for an array anywhere under pointers, results and parameters.
4. Note for Parts A and C: encode.cpp:17036 (callers :17218, :17276, :18120, :18380) is reached also by forms the row will not build (an object pointer initialized by a function's address, a cast); the part that adds the designator reader must send the residue to M8, and Part C the same at :43782, else a message names a closed milestone.
5. Note for record 0076: older records name M4.7 for the re-homed forms (0028:83, 0040:295, 0042:111, 0045:56, 0047:370-371, 0052:139, 0055:86, 0058:70, 83, 293, 0063:115); the draft's "Amends" has no sentence that re-homes them.
6. Note for the cut: il-inventory.md (+24, P94) is not part of Commit R; stage exactly the 18 paths.
7. Pre-existing: reject_typedef_function_array_param.c:4 says "the message names e1e" (it names M8); not determined: whether a `cerastes_seq(T)` parameter with a marker reaches :7638 and is told "a pointer to a function: M8".
Not run: no verifier, no run_tests.py, no build, no probe.
