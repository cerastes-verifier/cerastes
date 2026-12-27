# T-I: the pin's IL against kw-snap-4 (il-analyst-4; replaces il-analyst-3's partial pass)

**Build** [run]: `cerastes-fe` of `kw-snap-4` = 5c4f87e028 (0035, the field e22b6a13d3, the event 010f341882, 0044;
**not 0036 to 0039, not 0045**) against `S/pin/cerastes-fe` (9a224d16f2), same include directories and `EDG_BASE`.
**Runs:** all 24,322 (every `.c`/`.cpp` of `tests/` and the doc examples, each mode, with their options), completed
displays (`gdbcomplete.py`), `origin:` lines and the run's time removed. Tool: `S/il-analyst-4/tools/ti4.py` (a
difference is compared again with every reference to a constant replaced by the constant's content, so that sharing does
not show as a difference; constants as copies counted by content; three invariants over the own files). Rows:
`il-analyst-4/ti4.tsv`, cause of every run that differs: `il-analyst-4/ti-causes.tsv`, residues `il-analyst-4/ti-diffs/`.

## Result
| | runs | files |
|---|---|---|
| the same IL | 19,906 | 12,700 |
| the front end refuses the file with both (expected-error tests): **same exit code and output, all** | 366 | 282 |
| different | 4,050 | |

**Over the own files, in every one of the 4,050: no constant's position is gone, no constant lost its expression, no
expression node is gone, no own expression node newly reads a constant with an `orig_type`.** No file selects an
enumerator with `_Generic` (none differs for it; 0044 changes no test).

## Causes
| cause | runs | files | what differs |
|---|---|---|---|
| A. message and attribute strings no longer shared (M6) | 3,950 | 3,934 | only further copies of string constants (libc++/glibc: `static_assert` messages, `"default"`, `"hidden"`, the ABI tag `"ne210108"`; 17 C runs, 3,933 C++); no record, reference content or node differs |
| B. the same, a block-scope `static_assert` | 61 | 35 | the message string now stands in the function's region: the one difference is `static-assertion.string_literal` file-scope -> func-scope |
| C. converted constants no longer merged with literals of the same value (M6) | 25 | 25 | two libc++ constants split off, `1UL` with `orig_type int` (the carried literal) and `(unsigned long)0` (`explicit_cast_applied`); the expression nodes that used them now point at their own; in the 2 `libcxx_headers*.cpp` also template argument constants of libc++ instances (the same values; `orig_type` or `needed` differs) |
| D. kept expressions (0035) | 14 | 14 | new expression nodes, dynamic initializations, scope references and constant positions; all 14 are negative tests of refusal |

Cause C, by name: `annotations/macro_channel_{feature_libcxx,libcxx_nested_ok}.cpp` and
`annotations/negative/macro_channel_{feature_libcxx_wrong,libcxx_nested}.cpp`; `edg-smoke/libcxx_headers{,_cerastes_fe}.cpp`;
`memory/lit_has_include_system.cpp` and its `_wrong`; `scalar/constant_written_library_header.cpp` and its `_wrong`;
`scalar/mode_query_system_headers.cpp` and its `_wrong`; `scalar/negative/reject_array_bound_{alias,assignment,cast_typeof,constant_p}_wrong`,
`reject_array_bound_{kinds,library_past_the_limit_wrong,places}`, `reject_constant_{array,global}_element_wrong`,
`reject_library_class_sizeof_wrong`, `reject_sizeof_std_array`; `vlibc/array_shim.cpp` and `negative/array_shim_post.cpp`.

Cause D, by name (`scalar/negative/`): `reject_constant_dropped_{address,bound,case,converted,label_converted,loop,sizeof,value}_wrong`,
`reject_mode_query_{contract,dropped_bound_wrong,names}`,
`reject_statement_expression_{argument_order_wrong,dropped,no_semicolon_wrong}`.

Cause B, by name: `ti-causes.tsv`; all 35 files hold a `static_assert` in a function (`scalar/static_assert_*` and their negatives,
`il/m3/p11_statements.cpp`, `memory/lit_assert_beside.c`, `lit_nonvalue_only{,_wrong}.c`, ...).

## Not in this snapshot
0036 (`compare`'s value: `__builtin_memcmp` still folds to the host's value [run: `il-analyst-4/tmp/cmp.cpp`, 2 where
0036 gives 1]), 0037 to 0039, 0045: a T-I on the final tip has these still to show.

## Final tip 59dcfb6e98 against kw-snap-4 (il-analyst-5)

**Build** [run]: `S/il-analyst-5/s4/out/cerastes-fe` (+ `build.sh`): the fork's 59dcfb6e98 (0036 to 0039, 0045, the
literal-operator-template mark) and W's `src` at 365e4e492e. The old side is il-analyst-4's kw-snap-4 binary (its IL
displays were not kept, so both binaries were run). **Runs:** the same 24,322, completed displays, `origin:` lines and the
run's time removed (`il-analyst-5/tools/ti4.py`, `run-ti.sh`, `ti.tsv`, `ti-diffs/`; `fails.py`, `fails.tsv`).

| | runs |
|---|---|
| the same IL | 23,946 |
| the front end refuses the file with both: **same exit status and output, all** | 366 |
| different | 10 |

**The 10 differing files** (all `tests/scalar/negative/`, c++20), **all from 0036** (each calls `std::string_view::compare`,
libc++'s `__builtin_memcmp`; the values go 2 -> 1): `reject_constant_array_element_wrong`,
`reject_constant_global_element_wrong`, `reject_constant_dropped_{address,bound,case,converted,label_converted,loop,sizeof,value}_wrong`.
Two residues, read: `converted`'s `EXPR-LOST=2` (lines 66, 186) is the tool keying by value: the case value's constant is
now 1 and still holds its expression (no field), and the 0 at that position is the macro's written `0`
[run: `atline.py`]; `sizeof`'s fewer template records follow from the value alone: kw-snap-4 on the same file with
`< -1` made `< -2` has the tip's record counts (`probe/sz2.cpp`) [run].
**No file differs for the literal-operator-template mark, for `pop_macro`, or for 0037 to 0039.**
