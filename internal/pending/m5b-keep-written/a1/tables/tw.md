# T-W, first pass: the 62 wrong programs by the new front end (il-analyst-3)

**Build** [run]: `cerastes-fe` of `kw-snap-3` = d95d9a74d6 (0035 + the field; **not 0036**, so `compare` is still 2, not E, not the
crash fixes). Trees of each program's `f` (values, fields, kept expressions, scope references): `S/il-analyst-3/tw/NN.txt`;
the dry run of C1 and C3 over them: `S/il-analyst-3/wrong.tsv`. **Rule named for every row: no row is without one.**
The rule is the one expected to refuse (by the record's and 0020's words); no prover run (half A has none).

| # | name | constant or expression on the wrong value's path | rule expected to refuse | seen in the IL |
|---|---|---|---|---|
| 1 | I/x9 | statement expression in a bound (integer bound kept with scope reference; calls __builtin_is_constant_evaluated) | bound closed list (1609); text 1610/1611 (B stays) | call __builtin_is_constant_evaluated; statement expression; 2 scope refs |
| 2 | I/w1 | statement expression in a bound (integer bound kept with scope reference; calls __builtin_is_constant_evaluated) | bound closed list (1609); text 1610/1611 (B stays) | call __builtin_is_constant_evaluated; statement expression; 2 scope refs |
| 3 | I/w2 | statement expression in a bound holding `if consteval` | 1609; keyword consteval 1610 (B stays) | statement expression; 2 scope refs |
| 4 | I/w3 | statement expression in a bound (integer bound kept with scope reference; calls __builtin_is_constant_evaluated) | bound closed list (1609); text 1610/1611 (B stays) | call __builtin_is_constant_evaluated; statement expression; 3 scope refs |
| 5 | I/x7 | statement expression in a bound (integer bound kept with scope reference; calls __builtin_is_constant_evaluated) | bound closed list (1609); text 1610/1611 (B stays) | call __builtin_is_constant_evaluated; statement expression; 2 scope refs |
| 6 | I/w8 | statement expression in a bound (integer bound kept with scope reference; calls __builtin_is_constant_evaluated) | bound closed list (1609); text 1610/1611 (B stays) | call __builtin_is_constant_evaluated/__builtin_trap; statement expression; 2 scope refs |
| 7 | I/b5 | bound kept in the scope reference: calls of accumulate/find + is_constant_evaluated | 1609 (bound closed list); 1610 (the name) (B/N stays) | call __builtin_is_constant_evaluated/accumulate; 2 scope refs |
| 8 | I/b4 | bound kept in the scope reference: calls of accumulate/find + is_constant_evaluated | 1609 (bound closed list); 1610 (the name) (B/N stays) | call find/is_constant_evaluated; 2 scope refs |
| 9 | I/d4 | bound kept in the scope reference: calls of accumulate/find + is_constant_evaluated | 1609 (bound closed list); 1610 (the name) (B/N stays) | call accumulate/is_constant_evaluated; 3 scope refs |
| 10 | I/v9 | bound kept in the scope reference: calls of accumulate/find + is_constant_evaluated, assignment n = 2 | 1609 (bound closed list); 1610 (the name) (B/N stays) | call accumulate/is_constant_evaluated; 3 scope refs |
| 11 | I/v8 | bound kept in the scope reference: calls of accumulate/find + is_constant_evaluated, assignment n = 2 | 1609 (bound closed list); 1610 (the name) (B/N stays) | call accumulate/is_constant_evaluated; 2 scope refs |
| 12 | I/f03 | bound kept in the scope reference: calls of accumulate/find + is_constant_evaluated | 1609 (bound closed list); 1610 (the name) (B/N stays) | call accumulate/is_constant_evaluated; 1 scope refs |
| 13 | I/d3 | bound with `__builtin_constant_p` call | 1609; 1610 (B stays) | call __builtin_constant_p/accumulate; 2 scope refs |
| 14 | I/w4 | bound with `__builtin_constant_p` call | 1609; 1610 (B stays) | call __builtin_constant_p; statement expression; 2 scope refs |
| 15 | J/max | statement expression with std::max/clamp/midpoint in the bound/argument | 1611 (S stays) | call find/max; statement expression; 2 scope refs |
| 16 | J/clamp | statement expression with std::max/clamp/midpoint in the bound/argument | 1611 (S stays) | call clamp/find; statement expression; 2 scope refs |
| 17 | J/mid | statement expression with std::max/clamp/midpoint in the bound/argument | 1611 (S stays) | call find/midpoint; statement expression; 2 scope refs |
| 18 | K/a1 | statement expression with std::max/clamp/midpoint in the bound/argument | 1611 (S stays) | call find/max; statement expression; 2 scope refs |
| 19 | K/z9 | statement expression with std::max/clamp/midpoint in the bound/argument | 1611 (S stays) | call find/max; statement expression; 2 scope refs |
| 20 | K/z6 | statement expression with std::max/clamp/midpoint in the bound/argument | 1611 (S stays) | call find/max; statement expression; 2 scope refs |
| 21 | K/z21 | bound with `compare` + `find` calls, `a[..]` length from the front end | 1609 (call in a bound); after 0036 the front end errors | call compare/find; 1 scope refs |
| 22 | K/z14 | bound with `compare` + `find` calls, `a[..]` length from the front end | 1609 (call in a bound); after 0036 the front end errors | call compare/find; 1 scope refs |
| 23 | K/z18 | bound `compare(...) < -1 ? 3 : n++` with calls | 1609; 1607 after 0036 | call compare/find; 2 scope refs |
| 24 | K/c2s | bound with `std::string().capacity()` call | 1609 (call in a bound) | call accumulate/capacity/find; 2 scope refs |
| 25 | K/z5 | bound with `std::string().capacity()` call | 1609 (call in a bound) | call capacity/find; 1 scope refs |
| 26 | N/c09 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 27 | N/d14 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference); also gives `internal_inconsistency` today (half B) | call compare/find; 3 scope refs |
| 28 | N/g15 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 29 | N/d15 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference); also gives `internal_inconsistency` today (half B) | call compare/find; 1 scope refs |
| 30 | N/b03 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 31 | N/d13 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 32 | N/c22 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 33 | N/c08 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 34 | N/m06 | s = {sizeof(char[DIFF]) + 0*sizeof(find), 5} kept; copy t's elements are bare under (a) var s | 1609 on DIFF's bound (call); half B reads t's list behind the expression | call compare/find; 1 scope refs |
| 35 | N/f05 | x = `noexcept(string_view("").find(..)) + ...`, kept: noexcept of a library function | C6 (and `side_effect_not_evaluated`) | call find; noexcept kept |
| 36 | N/k02 | x = `noexcept(string_view("").find(..)) + ...`, kept: noexcept of a library function | C6 (and `side_effect_not_evaluated`) | call find; noexcept kept |
| 37 | N/u01 | x = `sizeof(conditional_t<CMP == 2, long, int>)`: the type's template argument is a constant with no field [run] | C3 template-argument sentence (and 0024 item 6: `long`); C1 refuses the bare bool | call find |
| 38 | N/k01 | `sizeof(std::string)` kept in the expression | 1615 (size of a library class) | sizeof std::string |
| 39 | N/b15 | `sizeof(std::string)` kept in the expression | 1615 (size of a library class) | sizeof std::string |
| 40 | N/u09 | `sizeof(std::string)` kept in the expression | 1615 (size of a library class) | sizeof-type (std::string, unnamed in the tree) |
| 41 | R/a01 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 42 | R/a02 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 43 | R/a07 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 44 | R/a11 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 45 | R/a12 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 46 | R/a20 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 47 | R/b02 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference); also gives `internal_inconsistency` today (half B) | call compare/find; 3 scope refs |
| 48 | R/b03 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference); also gives `internal_inconsistency` today (half B) | call compare/find; 3 scope refs |
| 49 | R/b12 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 50 | R/b15 | x = `noexcept(string_view("").find(..)) + ...`, kept: noexcept of a library function | C6 (and `side_effect_not_evaluated`) | call find; noexcept kept |
| 51 | R/e05 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 52 | R/e01 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 53 | R/e04 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 54 | R/e09 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 55 | R/e12 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 56 | R/e13 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 57 | R/e14 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 58 | R/e15 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 59 | R/e17 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 60 | R/x01 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 61 | R/x03 | x (or the element/label/bound) holds the kept expression over `sizeof(char[DIFF])` (bound with compare/find calls, kept by 0035) and `sizeof(find(..))` | 1609 (call in the bound DIFF, in the scope reference) | call compare/find; 1 scope refs |
| 62 | R/s40 | `sizeof(std::string)` kept in the expression | 1615 (size of a library class) | sizeof std::string |

## The programs of question 2011 (`S/orch/o1/`) against C3's array sentence

Every spelling that gives the array type a count and no written bound is refused (`__typeof__`, `decltype`, a typedef,
`auto&`, `sizeof(__FILE__)`/`__VERSION__`/`__DATE__`/`__TIME__`/`__BASE_FILE__`/`__FILE_NAME__`/`__TIMESTAMP__` in a bound or
`sizeof`). `q3`, `q4`, `e1`, `e2`, `e3`, `t7`, `t8` are correct programs and pass. `p6`, `p7`, `p8`, `p10` pass C3: they read the bytes of
a function name (`p[9]`, `__builtin_strlen(__PRETTY_FUNCTION__)`, `__builtin_FUNCTION()`); their refusal is the readers' (C1
(g): no reader accepts a value by (g)): half B's, not seen by this pass. `nr.c` is EDG bug probe, not a wrong program.

## Note

The wrong programs that include `<string_view>` also fail the gate on a user or library `""` (the shared-message finding,
`tables/tv2.md` item 4); that is a second refusal, not the one the row rests on.

## Second pass, kw-snap-4 = 5c4f87e028 (il-analyst-4; 0035, the field, the event, 0044; still not 0036)

**Rows that rest on what changed** [run: `S/il-analyst-4/tw/{21,22,23,27,29,37}.txt`]: the same trees as the first pass, but
the `""` of rows 22 and 23 now holds value 1 (the shared-message fix). Same rules: 1609 (a `compare`/`find` call in a
bound) for 21, 22, 23, 27, 29, and C3's template-argument sentence for 37. **0036 is not in this snapshot** [run:
`il-analyst-4/tmp/cmp.cpp`: `__builtin_memcmp("c", "a", 1)` folds to 2], so rows 21 to 23 are not re-judged under it; their
rule does not rest on the value. No row of the 62 has a `_Generic` or writes a parenthesized enumerator.

**Question 2013's programs** (`S/orch/f3/h1.c`, `h2.c`, `g2.c`; all `--c23`):

| program | value's path | at the pin | on kw-snap-4 | rule expected to refuse (half B) |
|---|---|---|---|---|
| h1 (bit-field operand through `<netinet/ip.h>`), ensures `r == 2` | `return _Generic(((struct iphdr *)0)->ihl, unsigned int: B, default: A)` | `return` = the cast of B's definition, no `_Generic` node | constant B with expression `_Generic` (not flagged a definition) | C1 (a): the expression is judged; `expr()` has no case for `enk_c11_generic` (`encode.cpp`, the `default:` of the switch, about line 23947): `unsupported_expression`, "an expression of kind ..." |
| h2 (`sizeof(__FILE__)` in the type of the controlling operand) | `_Generic((char (*)[sizeof(__FILE__)])0, char (*)[113]: B, default: A)` | cast of the selected definition, no node | the same shape, `_Generic` node | the same |
| g2 (`_Generic(n, int: B, default: A)`) | the same | cast of B's definition | the same shape | the same |

The other programs of `S/orch/f3/` (`g1`, `g3` to `g8`, `g10`, `n`, `gen`) have the same shape, and `g9`
(`__builtin_choose_expr`) is an `enk_builtin_choose_expr` node: the same `default:` [run: trees by `tools/dump.py`].
**This rests on 0044:** the reader asks `is_enumerator(c)` (`is_named_constant_definition`, `encode.cpp` 51333) before it
reads a constant's expression (about line 18349), so a constant that kept the flag would be read by its value.

## Final tip 59dcfb6e98 (il-analyst-5; 0036 to 0039, 0045, the literal-operator-template mark)

**Build** [run]: `S/il-analyst-5/s4/out/{cerastes-fe,cerastes}` (the fork's 59dcfb6e98, W's `src` at 365e4e492e; the driver
built with `CERASTES_JAVA=/bin/false`, so no prover can start). **Run** [run]: the 62 programs through that `cerastes verify`
with `--cerastes_verify_selftest=silicon_timeout` (`il-analyst-5/verify/`, compared with test-mutator-A's pin outputs,
`verify.tsv`); front-end values by test-mutator-A's `static_assert` probes, re-run at the tip with the compilers' value and a
control at another value (`il-analyst-5/fev/`, `fev.tip.txt`, `fev.cv.txt`); IL kw-snap-4 against tip (`wp.tsv`, `wp/`).

**All 62 are refused** by today's encoder at the tip (58 exit 2; rows 27, 29, 47, 48 exit 3, the known
`internal_inconsistency`). At the pin 29 were refused and 33 reached Silicon.

**Values that the memcmp fix (0036) changes** [run]. IL differs between kw-snap-4 and the tip in rows 21 to 23, 26 to 34, 37,
41 to 49, 51 to 61 (33 rows); the other 29 have the same IL.

| rows | value at the pin and kw-snap-4 | at the tip | still a wrong front-end value? |
|---|---|---|---|
| 26, 27, 28, 29, 30, 31, 32, 33, 34 (N/c09 d14 g15 d15 b03 d13 c22 c08 m06) | 2 | 1 (the compilers') | no |
| 37 (N/u01) | 8 (`long`) | 4 (`int`, the compilers') | no |
| 41, 42 (R/a01 a02) | 1 | 0 | no |
| 43, 44, 45 (R/a07 a11 a12) | 0 | -1 | no |
| 46 (R/a20) | 2 | 0 (the compilers' divisor; the front end now warns "division by zero") | no |
| 47, 48 (R/b02 b03) | 2 | 1 | no |
| 49 (R/b12) | 127 | 126 | no |
| 51 to 59, 60, 61 (R/e05 e01 e04 e09 e12 e13 e14 e15 e17 x01 x03) | 1 | 0 | no |
| 21, 22 (K/z21 z14) | bound 4 | bound 3: the front end rejects under the driver (error 175, `--diag_error=175`; a warning with no option) | no |
| 23 (K/z18) | bound 3, no `n++` | the `n++` arm (as clang): a variable length array | no |

Rows 35, 36, 50 (`noexcept`): unchanged (0, 0, true). Rows 1 to 20, 24, 25, 38 to 40, 62: same IL, not resting on `compare`.
The programs of the 33 rows claim the old value in their contract, so they stay must-fail; a reader that accepted the
constant by its value would now refuse them by a failed postcondition, not by name: half B's `expect:` lines depend on it.

**Diagnostic at the tip where it differs from the pin** [run] (rows 1 to 7, 9 to 14, 38 to 40, 62: the same):

| rows | at the tip |
|---|---|
| 8, 15 to 19 | `unsupported_expression`, "an array bound that is more than a constant built of literals, ..." (at the pin the text checks of 1610/1611; in the driver they come after the encoder, which now errs first) |
| 20 | `unsupported_expression`, "the comma operator in ... an expression the compiler folded to a constant" |
| 21, 22 | the front end's error 175 |
| 23 | `unsupported_expression` (`enk_sizeof`) and `unsupported_declaration` (a variable length array) |
| 24 | `unsupported_expression` (the bound's closed list) |
| 25 | `unsupported_expression`, "a member function call" |
| 26, 28, 30 to 34, 41 to 43, 45, 46, 49, 51 to 61 | `unsupported_expression`, "a member function call", and `side_effect_not_evaluated` (`sizeof`) |
| 27, 29, 47, 48 | the same two and `internal_inconsistency` |
| 44 | `unsupported_expression` (a struct temporary), `side_effect_not_evaluated` |
| 35, 36, 50 | `side_effect_not_evaluated` (`noexcept`) |
| 37 | `unsupported_type` (`conditional_t<false, long, int>`), `side_effect_not_evaluated` |

Rows 21 and 22 are now refused by the value (error 175: `a[3]` past an array of 3, the compilers' bound). Every other row whose value
changed is refused by a construct that its kept expression holds (a call, or a `sizeof` operand with one), not by the value
[run: the messages; u01's operand holds a `find` call, read in the source].
