# il-analyst-3, report 1: T-E, T-A and the real gate over the corpus (2026-12-26)

[R] run or read in this session; [I] inferred. `D` = `S/il-analyst-3`. Binary: `S/frozen/c1a` (snapshot `e97f5cda04`; it does NOT
hold edg-backend-H's later changes). No Silicon. counsel: 0 calls. No repository file touched.

## Outcome
- **No stop.** The real gate over every verified and `error` test of the tree (tests, long, doc examples): 17,246 of 17,246
  files written, 0 missing. All 17,220 of `edg-backend-e/out/tip-vpr` (`.vpr` and `.map`, 34,440 files) are byte-identical once the
  path `worktrees/m5b-lane/` is read as `worktrees/m5b/` (`scripts/vprdiff.py` on the raw trees lists 5,133 `.vpr.map` differences:
  that path only) [R]. 26 further entries are the new tests'. (`D/regen-c1a.log`, `D/regen-c1a/`.)
- **T-E holds** for the narrowed rule 2: 0 events refused in a verified or `error` test.
- **T-A holds** for V3 as filed: none refused.

## Method
1. Event logs of edg-backend-E (`D/te.py` -> `te-logs.txt`, `D/ta.py`).
2. The real reader: hook `list_events` on every verify test (23,567 runs) and on the 2,384 + 53 probes, with
   `--keep-vpr=/proc/nonexistent/x.vpr` so that the driver stops before Silicon (the hook cannot be combined with `silicon_timeout`)
   (`D/list_all.py`, `D/la.py` -> `la-tests.txt`, `la-probes.txt`, `la-s2.txt`). One probe timed out at 600 s (`internal_CC_2719.c`,
   known slow). The s2 probes hold no operator event.

## T-E: every `__COUNTER__` / pragma-operator event (test runs; place = `seq`/`orig_seq`)
| position | chain: invoked at / defined at | reader | verified | error | rejected | probes |
|---|---|---|---|---|---|---|
| system / system | system macros only / system | accepted | 11,515 | 10,533 | 6,391 | 29,056 |
| program / program | `<cerastes.h>` only | inside annotation | - | - | 32 | 1 |
| program / program | none (raw operator) | program's own | - | - | 20 | - |
| program / program | program macro(s) | program's own | - | - | 6 | - |
| program / system | system macro only (`__glibc_macro_warning1`) | program's own | - | - | 10 | - |
| program / - (orig_seq 0) | `-D` or predefined | program's own | - | - | 4 | - |
| program / program, system or 0 | `<cerastes.h>` + program, system, `-D`, predefined | inside annotation | - | - | 49 | - |
| program / 0 or system | program + `-D` or system (pastes) | program's own | - | - | 2 | - |
Totals: verified 11,515 (all `_Pragma`), error 10,533 (all `_Pragma`), rejected 6,470 `_Pragma` + 44 `__COUNTER__`, probes 29,057.
No `__COUNTER__` and no `__pragma` in any verified or `error` test. Chain length 1 (16 of length 2) in the good runs.

**Exact accepted form** (what `pp_events.cpp` `accepted_pp_event` does [R]): the event's `position.seq` and `orig_seq`, and for every chain
member `position` and `definition_position` (each `seq` and `orig_seq`), lie in a system file that is neither `<cerastes.h>` nor vlibc's;
the chain may be empty. A null position anywhere refuses. **The plan's expectation "the chain is not empty" is not part of the filed
rule** (see below). It cannot accept what today's rules refuse: it is a last gate that only adds refusals [I].

**Ambiguous classes.** vlibc and `<cerastes.h>`: neither holds `_Pragma`, `__COUNTER__` or `__pragma` (grep of `include/cerastes.h` and
`third_party/vlibc/include`) [R]; a position in them is refused by class. `-D` and predefined macros: null definition, refused; seen
only from program positions (`CTR`, `X`, `XYZW`, `PUSH`, `POP`, `__has_cpp_attribute` with `X201907L`; rejected tests) [R]. A system
position reached from a program macro: not observed; its definition class would refuse it [I].

**A system header's own `_Pragma`, empty chain** (probe `D/empty/`, stock tip cpfe `--list_preprocessing_events`, a header under
`--sys_include`) [R]: `preprocessing event: _Pragma at file sysraw.h line 1 column 1 in []` (likewise `__COUNTER__`); a raw
`__COUNTER__` in the program is `at line 4 column 9 in []`; a system macro invoked by the program is `[SYSM (line 2 ...; defined at
file sysraw.h ...)]`. So an empty chain is told apart by the position alone. The corpus has none (every system event has a chain).
The reader accepting it is read from the code, not run [I].

## Added items
1. **System-header events with a chain member of null definition: none** in any run of any kind (the 6 classes with one are all at
   program positions in rejected tests). No stop.
2. **`__glibc_macro_warning1(GCC ivdep)`** (`tests/annotations/negative/pp_event_glibc_ivdep.c` L16, c23 and c++20) [R]:
   `_Pragma at ...:16:3 [verified file], written at .../sys/cdefs.h:807:42 [system]: refused as the program's own`;
   `chain 1: "__glibc_macro_warning1" invoked at ...:16:3 [verified file], defined at .../sys/cdefs.h:807:10 [system]`.
   The run's one diagnostic is the SCAN's text; the test does not reach the reader (as its header says).
3. **Attribute entries of `_Exit`, `abort`, `__builtin_trap`** (probe `D/p3/a.c`/`.cpp`: two declared by the program, one used;
   `--il_display`) [R]: **there are none** (`attributes: NULL` on every routine and type of both listings); so `check_attributes`
   visits nothing for them. `__builtin_trap`'s type has the flag `does_not_return: TRUE` without an entry. Over the whole regen event
   log no attribute entry has `seq` 0 (`D/ta.py`: unplaced entries `{}`).
4. **T-A, V3 as filed** (placed entry, family, namespace, name, whole position, one event of that name there): the regen is the test
   (the gate reports only when nothing else did): **0 verified/`error` tests refused** [R]. Own-file events in them (list runs): 778
   allowed by name, 44 need an entry (34 `[[noreturn]]`, 4 `[[gnu::noreturn]]`, 6 `__attribute__((noreturn))`), all accepted.
   **Events sharing name and whole position, own files: 0** in verified/`error` tests; 2 in one rejected run
   (`scalar/negative/attr_noreturn_macro_twice.c`: a macro invoked twice).

## Why events share a name and a whole position
- A macro invoked twice inside another (the test above).
- **Scanned again per template instantiation** [R `D/tmpl/{a,b,c}.cpp`]: one `[[noreturn]]` on a function template or a class
  template's member, instantiated twice, gives 3 events at one position. System headers are full of this (libc++
  `integral_constant.h:25`: `__visibility__` 3 to 8 times; skipped as system) [I for the cause there]. A non-template declaration
  gives 1 (`D/tmpl/d.cpp`: 6 attributes, 6 events) [R].
  **For M5 (templates):** the filed (b) would refuse every instantiated template that needs an entry (`noreturn`). Fail closed, and no
  loss today (templates are refused: decision 0012); worth a line in M5's owed list.

## Left in place
`D/` is 946 MB, nearly all `regen-c1a/`; it can be deleted. No unit, process or waiter of mine runs.
