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
