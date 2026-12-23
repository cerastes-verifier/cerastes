# il-analyst-2 report 2 (part 2: the front end, gcc and clang again)

Outcome: NO FINDING. No file was found where the merged front end differs from gcc or clang and the pin's did not.
Every pin/merged difference found is a fix or a fail-closed change.

Versions, the same as in the old reports' host (decision 0001): `gcc-16`/`g++-16` 16.0.1 20260322 (r16-8246-g569ace1fa50),
`clang-21` Ubuntu 21.1.8 (6ubuntu1), EDG emulating clang 210108; stock `cpfe` of the pin `f6ef17b29e` and of the merged
`81af5f444b`, compile mode (`--gen_c_file_name`). All [R].

## What ran (scripts: `ila2/compare/` = the old ones with paths set; `ila2/cmp.py` compares pin against merged on exit code,
diagnostics with carets, generated C and markers, and runs gcc/clang where they differ)
- Hand matrices `dm1`..`dm6`, `probedelim`, `probetail`, `probetail2`, `probetail3`: output identical on pin and merged.
- `probes-679.tar.gz` (1,091 C/C++ files) and `holes-679b.tar.gz` (7): identical results, 0 differences.
- `linefuzz` C and C++, seeds 0..2999 and 10000..34999 (56,000 files); `gen2` seeds 2 (20,501) and 3 (40,461);
  `gen3`'s generator seeds 11 (12,706) and 12 (11,308). All the old seeds and counts. 0 findings.
- New, for the two `lexical.c` position commits (`09b7f51abd`, `6c5d71dffc`): `cols.py` seeds 1, 2 and `cols2.py` seed 3
  (10,000 files; multibyte characters, tabs, comments, splices with trailing blanks, raw strings before a declaration).

## The differences, all classified (`ila2/classify.py`)
- `#pragma GCC diagnostic` now known (the old "unrecognized GCC pragma" gone, or "expected a string literal"): about 1,100.
  Already listed for the pin move (`d2a3c083a1`).
- Columns: pin wrong, merged right. 773 of 773 differing names in `cols`/`cols2` (IL `decl_position.column` against the
  file's own character count); 79 caret-only differences in the generators. No name where both are wrong.
- Internal errors gone (`conv_line_loc_to_source_pos: bad orig line modification`, `pragma found in suppress_pragma mode`):
  the pin crashes, the merged rejects with ordinary errors or accepts. Where it accepts, gcc and clang agree (2 checked by
  hand, the generator's `rc -6->0` cases by marker).
- One marker change (`run/fuzz-c-10000`, `c_27064`; minimal `ila2/min/pr3.c`): `#pragma GCC diagnostic push \` + newline +
  `int M_1 = 1;`. The pin declares `M_1`; merged, gcc and clang do not. A pin divergence, fixed. `verify` at the pin
  makes the pin's #1675 on that line an error, so it was not reachable [I].
- `concat_adjacent_string_literals: bad mode` and one `decl_spec.c` assertion abort pin and merged alike (10 files; only
  the assertion's line number differs). Upstream defects that fail closed; not chased.

## Not run
- No `cerastes` binary: the old reports' "reaches Viper" column has no counterpart; where needed the model `model.py`
  (record 0074 item 18 parts (1) to (4) only) stands in. No finding needed it.
- The `-D` body matrix (`ddm.py`), 679b's `u/`, `r/`, `s/` matrices and its older probe files: not in `compare/` or the archives.
- `-E` token comparison (679b's second oracle): not repeated.
- `gen3.py` as such (it needs the frozen binary): only its generator.
The pin move still owes `internal/handoff.md` section 3's run with a cerastes binary if it wants the refusal side checked.
