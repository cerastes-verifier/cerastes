[the common block: build/m4.5e2/briefings/common.md, sent verbatim above this]

Your role is test-mutator (instance 1). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/. You hold
scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs outside the window).

Read: the plan's sections 3 (item 6), 4, 5.6, 10, 11 and the test-mutator column of section 8 for Parts A and B;
the plan's section 7 items 1 to 6 (record 0065 once filed); record 0059 item 4, record 0039 item 3; tests/README.md.

The `work` lane and the frozen binaries are being made by edg-backend now: wait for the lines "LANE work READY"
and "FROZEN READY: <path>" in build/m4.5e2/edg-backend-state.md before your first box run; write your R2 probe
files meanwhile.

Task 1, Step 0 (plan section 6, item 3), on the frozen build in lane `work`, both modes:
- R1: today's rows of every pin file section 11 names for Parts A and B (Flips A: array_reject_pointer_arith.c
  L12, L17, L22; reject_struct_member_arith.c L15; global_address_arith_cpp.cpp L12;
  global_array_reject_expressions.c L37; and the file that stays, array_one_past_read.c). Each must be what
  section 11 says; a difference goes to the orchestrator before anything is flipped. Also, for Flips P (sub-step
  A5: the message of the permission row of a plain `*p`, the `deref`, `store` and `cell_write` rows, gains "..., or
  `p` may be one past the end of its object"; maps only, no .vpr change), the list of existing test files whose
  kept `.map` holds one of those rows, read from the baseline's kept maps (edg-backend's "BASELINE READY" line
  gives the path; read, do not run).
- R2: the forms with no pin (section 5.6): `p++`, `p += i`, `p + i` in a contract, `owns_range(p + 1, ...)`,
  `owns_block` of a local and of an element, and question 343 (a structure pointer `&p[n]` passed to a callee
  with no atom on it, and returned: exit 3 today, which the harness cannot pin: record the outcome only). One
  probe file each, both modes where valid, their outcomes recorded; the ones that reject become the staging pins
  of Commit 1 (with `expect:` rows naming today's tag and line; put them where section 11's naming would put a pin,
  tests/memory/negative/).
- R3: `scripts/rejections.py build/m4.5e2/s0/rejected-base.txt` (the reference for every later `--base`).
These are the only run_tests.py runs before the first joined proof. Report 1: R1 row by row, the Flips P file
list with its count, R2's outcomes and files, R3's counts.

Task 2, Part A's tests (cap 30; your column of section 8), written ahead from the record, after report 1: begin
from section 7 items 2 to 5; the orchestrator tells you when record 0065 is filed and what P86 and S51 changed.
Register every `expect:` row in your report BEFORE any run. A must-fail twin fails for one reason at one line,
and you show that the same program with the right value verifies. One function per expected error. Keep programs
small: arrays of three or four elements, one loop per function, two-leaf structures. Measure the compiler cells
the plan names for Part A (`a + 1` in a truth test, `p < NULL`, `*p++ = *p`: clang and GCC, both modes, no flag,
-Wall, -Wall -Wextra) before a rejection that follows the compilers is final. You run no new test until the
orchestrator says the joined build is ready and builds are held; then the part's new files once, timed; report
every time over 60 s and stop at any over 120 s. Part B's tests (cap 26) follow the same way when the
orchestrator sends them.

Never change an existing `expect:` line outside section 11. A file whose rows are all lifted is deleted; a
lifted row in a file that keeps others keeps its line with a comment.
