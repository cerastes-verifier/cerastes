# edg-fork-a, report 2 (A1 and A2 built), 2026-12-23 ~18:40Z

**Outcome.** A1 and A2 are committed on `m5b-a` (worktree `m5b-fork-a`, clean). Each new refusal and event test fails on its parent
and passes on itself (native stock `cpfe`, `sft2.py`); the 154 `GH-*` tests that use registered test attributes give the same
results before and after A1 and after A2 (3 pre-existing failures, all `GH-spec-only-empty-decl-c` under `sft2.py`, on the parent too).

## Commits (assembly: yours after P's; skip `aa33036529`, it is my cherry-pick of P's `c759f65083`)
| commit | what |
|---|---|
| `4ba2fda06e` | A1: an attribute-declaration or null statement with spec-only code carries nothing else (`ec_spec_only_not_alone`, new last message of `error_msg.txt`) |
| `33a35afff8` | A2: `ppek_unregistered_attribute` on P's list (needs P's commit) |
| `d6434cd7b6` | A1's test in Microsoft mode |

## Proofs [R]
- A1: `GH-spec-only-alone` (C++20, 27 cases), `-c` (C23, 14), `-ms` (3): 44/44 fail on `088182e8b1`, pass on `4ba2fda06e`;
  `-ok`, `-ok-c` pass on both (and on `cpfe-cp` with code generation).
- A2: `GH-pp-events-attributes.sft.cpp` (73 events), `.sft.c` (50), `-scan` (10), `-ms` (2): fail on `aa33036529`, pass on `33a35afff8`;
  `-ok` (no option: nothing listed) passes on both. Expected events are computed from the source text (`$S/a/gen_events*.py`), not
  copied from output. P's `GH-pp-events*` still pass.
- No IL layout change, no `cerastes` string, no attribution trailer.

## What behaves how (beyond your list)
- A1 one error per case; `__extension__` in a block gave #1835 before and gives only the new error now (the code is not queued there).
- Accepted and pinned in `-ok`: `[[]]`, a trailing comma, `[[using x: ...]]`, `extern "C" { }`, a label or `case` before the block
  form, `__attribute__((unused))` after a label's colon (it is the label's, as in a `;` reading). Not `[[...]]` after the colon
  (that is an error).
- A1 also catches an attribute the front end does not record (stock configuration, `record_unrecognized_attributes` FALSE): the
  pending spec-only argument is marked in `scan_attributes`.
- Microsoft mode: `__declspec` is refused. Every `[...]` block shape probed (`ms1`..`ms12`) was already an error, so the added
  `ms_attributes` check is defensive and has **no test** (nothing reaches it).
- A2's event: fields `attribute_family` (standard, GNU, `__declspec`, alignment), `attribute_namespace` (NULL if none; a `using`
  prefix counts), `attribute_name` as written (`__unused__` stays; alignment specifiers are `alignas` or `_Alignas`: in C both
  spellings give `_Alignas`); `position` the attribute's; `n_invocations` 0. Also raised for annotations and `__declspec("...")`.
  Seen twice for a lambda in a requires-expression (expected).
- il-analyst's other findings each have a probe: `using` declaration and directive, namespace, `using T = int * alignas(16);`,
  `sizeof(int __attribute__((mode(__QI__))))`.

## T-A rows and their tests
| row | test |
|---|---|
| standard / same list / GNU / alignas / `__extension__` / unbraced `extern` / registered / unrecognized prefix, file, namespace, linkage block, block | `GH-spec-only-alone`, `-c`, `-ms` |
| accepted neighbours | `-ok`, `-ok-c` |
| AD (file, namespace, unnamed, linkage block and unbraced, class), `static_assert` (file, block), using-enum/directive/declaration, namespace, before/after linkage, tags and enums, `(void)`, type-ids (`sizeof`, casts), alias with `alignas`, `__extension__` (C), compound literal (C) | `GH-pp-events-attributes` (C++ and C) |
| macro, template body, suppressed/repeated scan, pragma-suppressed, system header, `using` prefix, GNU vs `gnu::`, `assume`, registered raise none | `-scan` |

## Not tested / limits (for the auditor)
- EDG's own harness (`edgy`, box only), cerastes's configuration (edg-box, Part E), system libc++ headers (the stock build
  cannot parse them here), PCH with attribute events (P's list; not exercised).
- `-scan` cannot run on `cpfe-cp` (it rejects `--no_defer_parse_function_templates`, as other tests using that option).
- Events only for text that is parsed: cerastes passes no `--no_defer_parse_function_templates`, so the body of a function
  template that is never instantiated raises none (and nothing of it is verified). Microsoft `[...]` blocks, module files,
  pragma-made attributes raise none.
- The pin move's reader must apply its allow-list to events (superset of the IL's), and cerastes's reader must request the events.
- Upstream draft: `$S/a/upstream-section.md`. Table: `$S/a/table-TA.md` (note: its C23 column was re-run with `--c23` set
  explicitly: `_Alignas` is recognized; a block already refused alignment specifiers there).
