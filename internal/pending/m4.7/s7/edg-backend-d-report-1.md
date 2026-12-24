# edg-backend-d, report 1: questions 832 (`weak`, `redefine_extname`) and 833 (`pack`), 2026-12-24

## Outcome
Both holes are closed; two patches, in order: `$S/part-weak.patch` (832), then `$S/part-pack.patch` (833). No EDG edit. Each has src, tests and il-inventory text. [R] Both apply in turn to W's HEAD `61e4ea2629` (temporary index).
No existing test, rejection, text or Viper file changes (proof below). `run_tests.py` itself was **not run** (no runner for me).

**One change from "the same late gate"** (please note for the record): the refusal is printed by the **driver**, after the two-readings comparison, not by the back end. [R] A back-end gate ran before that comparison and changed `tests/annotations/negative/two_readings_hash_line_inside.c` (c23 and c++20) from `annotation_changes_program` @ L12 to `unsupported_declaration` (my first proof). The back end renders the errors into `VerifyOutput::refused_pragmas`; `verify_main.cpp` prints them with the "N errors detected" line and returns 2. Any other refusal wins and is itself a refusal; warnings do not suppress it.

## What is built
- A recorder on EDG's pragma handlers (`weak_pragma`, `redefine_extname_pragma`, `pack_pragma`) through `function_pointers`, as for the diagnostic pragmas (`register_attributes.cpp`, `install_refused_pragma_recorders`).
- Every one in a verified file is refused at its line, `cerastes-unsupported_declaration`, all forms; a pragma that cannot be placed is refused too. Library and system files stay accepted.

## The front end (briefing step 1) [R] (`--il_display`, and a debug print on the handler)
- At file scope: one `a_pragma`, kind `pk_weak`, `pragma_text` unexpanded, `entity` null; the `= name` part is recorded nowhere.
- **Inside a function body: no IL entry at all**, though gcc and clang honour the pragma. The handler still runs.
- The handler ran in every position tried: bodies, templates (also uninstantiated), friends, default arguments, NSDMI, discarded `if constexpr`, contract arguments, macro arguments (also dropped), attributes, `sizeof`, a header, after the last declaration, a missing final newline. Not in `#if 0` (gcc and clang ignore it there). `-include` is not a `cerastes verify` option.
- `_Pragma` (also from a `-D` macro, and glibc's `__glibc_macro_warning1(weak pub = count)`) was refused already (record 0074 item 18); `upragma.c`'s error is that one (`preprocessor_state_change`).

## Forms (today = frozen base; after = final)
| form | today | after |
|---|---|---|
| `#pragma weak a = b`: undeclared / declared before / after / pragma first / variable / global function / in a body / header / twice / target never defined | accepted | refused |
| `#define A pub = count` + `weak A` (clang: alias) | accepted | refused |
| `#define F count` + `weak F` (clang: `count` weak) | accepted | refused |
| C++ `weak _Z5countv` before the definition (g++: weak) | accepted | refused |
| `weak pub = count extra` (gcc: alias) | accepted, warning #14 | refused |
| plain `weak f` of a used function or variable | refused at the use | unchanged |
| `redefine_extname a b` on a declared entity, also in a body | refused at the declaration or call | unchanged |
| `redefine_extname F two`, `#define F one` | **verified**, false check | refused |
| `#pragma pack`, EDG packs | struct refused | unchanged (struct error first) |
| `#pragma pack`, EDG natural, a compiler packs | **verified**, false check | refused |
| attributes `alias`, `ifunc`, `weakref`, `weak`, `symver`, `copy`, `constructor`, `destructor`, `section`, `visibility`, `cleanup`, `target_clones`; `[[gnu::alias]]`; asm label on a declaration; file-scope `asm`; `asm` statement with `.symver`; `#pragma comment`/`init`/`fini`/`export`/`export_all`/`extern_prefix` | refused | unchanged |
| `#pragma GCC visibility push/pop` | accepted | accepted (no second name found) |

The full sweep of the other recognized pragmas is in the il-inventory text of `part-pack.patch`.

## Wrong programs, verified by the base with Silicon, false in a native binary [R]
- `edg-backend-d/wrong/extname_macro.c`: verified; gcc and clang builds exit 1.
- `edg-backend-d/wrong/pack_zero_macro.c` (`pack(1)`, `pack(Z)`): verified; gcc build exits 1.
- `edg-backend-d/wrong/pack_pop_unknown.c` (no macro): verified; clang build exits 1.
The `weak` forms other than P4 were shown accepted by the base up to Silicon (zero-timeout hook), not proved by Silicon.

## Tests (new)
- 832, `tests/memory/negative/`: `static_local_weak_alias.c` (P4), `weak_alias_global.c`, `weak_alias_variable.c`, `weak_alias_body.c`, `weak_alias_macro.c`, `weak_macro_name.c`, `weak_mangled_name.cpp`, `weak_pragma_operator.c`, `redefine_extname_macro.c`.
- 833: `negative/pack_reject_macro.c`, `negative/pack_reject_pop_unknown.c`, and `tests/memory/pack_system_header_pack.c` (`verified`, linux only: `<linux/batadv_packet.h>`'s own `pack(2)`/`pack()` pass; `twin-exempt`).

## Proof against `$S/base` [R]
- Viper (`edg-backend-d/proof2`): 31070 files in both; only `MANIFEST` and `.regen.lock` differ; the only new files are the 4 of `pack_system_header_pack.c`. VIR self-test: 10400 identical.
- Rejections (`proof3`, final binary): rc 0, 5901 runs, no header mismatch; 0 base lines gone, 25 new, all from the new tests. Texts: 5880 shared runs, 0 differ.
  (`proof2`'s Viper was made before the summary-line fix, which touches only the refusal path.)
- `--check-headers`: 13066 ok. `format.sh --check`: conforms. Both patch states build; the 832 state's 17 test runs give their header's outcome. The 832 state has no corpus proof of its own (833 only adds refusals).
- Positive test verified with Silicon in c23 and c++20; its native compile (gcc, clang, both languages) succeeds. Not run on macOS (its SDK headers use `pack`; accepted as system files [I]).

## For you
- Invariant 8: `doc/` needs the three refusals (`verifying.adoc` near line 1280 speaks of `#pragma weak`). Not mine to edit.
- Cost: a harmless `pack` (an all-`char` struct) is now refused; the literal-forms list is M8 (needs the source scan: the handler's text is macro-expanded).
- Notes only: `#pragma once`'s file identity (compilers differ) was not looked at.
- `$S/weak-dev` is still there (a git worktree of mine, final state in its working tree, 832 in its index); remove with `git worktree remove --force` when done. No process of mine is left running.
