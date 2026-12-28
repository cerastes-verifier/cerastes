# edg-backend-X, report 1: asm4 (empty braces and the reach of a call)

S = build/m5b-keep-written/b2. **S/frozen/asm4** = 89aeba1843 + the four diffs over fork 9613577df0 (headers S/fork-161b, S/edg-backend-C3/gen-161b).
`S/drafts/final/{macos,c7,literals,commit3}.diff` rewritten; they apply in order on 89aeba1843 and equal S/asm/src. c7 and literals stages build and pass
the self-test (1,745 and 1,855). **The asm4 of 14:44 to 14:57 was wrong (refused `S{}` of a struct): re-run anything done on it.**

## Built
- C7 (v), `src/driver/two_readings.cpp` (`empty_braces_findings`, `EmptyBraces`): every `{` `}` pair of a verified file behind the macro expansion. The
  names' kinds come from the encoder (`record_braced_names`, `VerifyOutput::braced_names`); without them exit 3. Runs after the readings' comparisons,
  before the "constant ... without keeping what was written" report, so `std::size_t n = std::size_t{};` gets the `T(0)` advice. The check at the
  constant's place is unchanged but for its text (`T(0)`).
- C8: an inline or unnamed namespace named by a directive; a function of the name with C linkage; an argument naming a function with more than one
  declaration or a template (also as an address or member-pointer constant).
- `kLaterContract`: "write the contract once, on the first declaration".
- c7.diff now also touches verify_config.h, two_readings.{h,cpp}, verify_main.cpp and selftest.cpp.

## Choices for you (record wording)
1. Accepted: the name an unnamed class or enumeration takes from its `typedef` (`typedef struct {..} P; P{}`): it is the class's own name.
2. `(T){}` (compound literal): the last name in the parentheses is judged.
3. Template parameters without a position or of <cerastes.h>, template template ones too, are passed by (the front end's own built-ins name one `S`).
4. With template arguments the name must be a class template's: refused also if an object, member or enumerator has it, or behind `.` (a `<` may be a
   less-than). A lambda's `[]<..>{}` passes only as `<class` or `<typename`.
5. A declarator is taken as one only behind a word (not reserved), a fundamental word or a declaration specifier; behind `*`, `&`, `)`, `,`, `>`, `]` the
   declared name is judged by its entities, so one that is also a computed alias's name is refused.

## Refused forms a user can meet (fail closed; page text)
- An alias of a class or of an instance before `{}`: `using P = Point; P{}`, `typedef struct Node Node_t; Node_t{}`, `std::string{}` (not in the record's
  list; widening it to plain verified aliases that end in a class would be sound as far as I see: yours to decide).
- A library typedef (`std::size_t{}`), `decltype(x){}`, a template parameter.
- A class or enumeration whose name any alias in the program or a system header also has with a computed or library target (`type`, `value_type`).

## Proof
- Z's final programs and orch/auditZ (33): all refused. Z's probes (1,214): 42 accepted, the same list on both builds; on the prover every verified
  one agrees with its g++ and clang++ binaries.
- Other orch programs (66, auditZ not among them): 65 refused, underlying/c.cpp accepted (a control, asm3 accepts it too).
- All 9,580 C++ runs of the verified and `error` tests and doc examples: none refused (on the final build).
- C++ refusal texts (795) against p3base: 8 differ, each identically on asm3: no new difference.
- `cerastes --selftest` 1,855; `format.sh --check` clean.

## Not run
run_tests.py, the regeneration, C runs (C changes: the two message texts only), macOS, lint, docs, cerastes-vir-selftest. The scan is a classifier of
tokens, not a parser; the forms it passes without asking for a name (heads, `)` of a function or lambda, declarators, `-> T`) deserve a re-read.

Counsel calls: none.
