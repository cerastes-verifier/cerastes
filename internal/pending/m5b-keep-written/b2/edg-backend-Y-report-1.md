# edg-backend-Y report 1: opening_angle by the tokens alone (record 0084 C7 (v) (3), (5))

Frozen: S/frozen/asm8 (17:13). S/drafts/final rewritten with X/mkstages.sh (apply on 89aeba1843 == asm/src).

## Change
- two_readings.cpp `opening_angle`: walk back to the `<` where the count is zero, then on to `;` / unmatched opener / start;
  any further `<` refuses; the word `operator` outside a skipped group, in either walk, refuses. class_template_alone removed.
- `at_name`: the name before `<` needs kClassTemplate and neither kOtherType nor kPlainType; kValue, kFunction ignored;
  `.`/`->` refused; no name: refused (token `>`).
- `head_of_a_class_or_namespace`: no `<..>` in a head.
- selftest.cpp `test_empty_braces`: new rows (Z4 label twice, parameter name, `a < b &&`, `operator>`/`>>`/`==`, the
  accepted ones of the briefing). record_braced_names unchanged.

## Changed expectations (self-test)
| row | was | now | reason |
|---|---|---|---|
| `struct Tmpl<Bad> final {}` | accepted | refused (`final`) | no `<..>` in a head; the name judged in front of `{` is `final` |
| `Bad<int>{}`, `Plain<int>{}`, `-> Bad<int> {}`, `struct_of<1>{}` | refused at `>` | refused at the name | the `<` is now found, the name is judged |
| `Bad<a.Tmpl<1>>{}` | refused at `Tmpl` | refused at `>` | one more `<` further left |
| `TmplToo<int>{}`, `plus<int>{}` | refused | accepted | kValue, kFunction no longer matter |
| `Tmpl<limit<int>>{}`, `Tmpl<make<int>()>{}`, `Tmpl<static_cast<int>(y)>{}` | refused | accepted | names inside the list are not asked |

## Price of the text (to decide)
- `template<> struct X<..> {}` and partial specializations with an empty body are now refused (`template <` stands left).
- Also refused: a list behind `a < b &&`, or at namespace scope behind a template function definition with no `;` between.

## Results
- `cerastes --selftest`: 2008 passed. `format.sh --check` in asm: 183 files conform (selftest.cpp was reformatted).
- Hook (S/edg-backend-Y/out/p8.tsv; same sources as asm8, before the selftest.cpp format): orch/{auditZ,auditZ2,auditZ3,
  auditZ4,tbrace,w3}: only auditZ2/d_plus0.cpp accepted; orch/alias/a.cpp accepted; auditor-Z4/b and auditor-Z3/{h,f}: none.
- 287 C++ runs with `{}`: none refused (out/vbr8.txt).
- 9,580 C++ runs (S/edg-backend-C3/cxx.list): none refused (out/vscan8.txt).
