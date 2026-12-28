# Array bounds over constant arrays: base (fceea164a0) against the Part A build (edg-backend, 2026-12-27)
Probes: S/edg-backend/bounds/{gen.py,run.sh,*.cpp,base.txt,now.txt,short.txt}; no Silicon. Each program: `<the array>`, then `int a[(int)<element> + 1]; a[0] = 0; return sizeof(a)/sizeof(a[0]) + a[0];` (C++20).
Values of the element: `ord` (a literal), `cmp` = `std::string_view("c").compare("a")` (question 1614: 2 for the front end, 1 for g++/clang), `drop` = `3 + (int)std::string_view("abc").find('c') * 0` (1614's dropped shape).

## constexpr arrays (the only ones whose element can be a bound)
"Without" = the Part A build; "with" = the same plus $S/from-keep-written/bound_constexpr_array.diff (applied verbatim to src/backend/encode.cpp; `bound_form`, `bound_constant`, `reject_bounds`, `is_const_array_object` unchanged).
cmp/drop = the two shapes of question 1614 as the element read. Every cmp and drop row is refused in all three builds (no program accepted).
| array (element read) | place | base | without the hunk, ord | without, cmp / drop | with the hunk, ord | with, cmp / drop |
|---|---|---|---|---|---|---|
| `int X[2]` (X[1]), control | global, static | accepted | accepted | range designator / kept_constant at the element | accepted | same as without |
| `int X[2]` | automatic | refused (element in a constant context) | same | refused | same | same |
| `using Arr = int[2]; Arr X` | global, static | accepted | accepted | range designator / kept_constant | accepted | same |
| the same | automatic | refused | refused | refused | refused | same |
| `using Arr = const int[2]; Arr X` | global, static | refused (typedef of a `const` array) | **ACCEPTED (new)** | range designator / kept_constant | **ACCEPTED** | same |
| the same | automatic | refused | refused | refused | refused | same |
| `int X[2][2]` (X[1][0]) | global, static | refused (matrix) | **ACCEPTED (new)** | brace elision at the initializer / same | **refused at the bound** (unsupported_expression) | brace elision at the initializer |
| the same | automatic | refused | refused (element in a constant context) | brace elision | refused at the element (same) | same |
| `bool X[2]` (X[0]) | global, static | refused (bool array) | **ACCEPTED (new)** | kept_constant | **refused at the bound** | refused at the bound and at the element (kept_constant) |
| the same | automatic | refused | refused (element in a constant context) | refused | refused | same |
| `E X[2]` (X[1], enum class) | global, static | refused (enum array) | **ACCEPTED (new)** | kept_constant | **refused at the bound** | refused at the bound and at the element |
| the same | automatic | refused | refused (element in a constant context) | refused | refused | same |
| `P X[2]` (X[1].x) | global, static | refused (structures) | refused (bound form: dot) | brace elision | refused | same |
| the same | automatic | refused | refused (member in a constant context) | brace elision | refused | same |

## const (not constexpr) arrays, all forms and places
A `const` array's element is no constant expression in C++, so the bound is a VLA: the base and the build refuse every form (`int a[<expr>]`, unsupported_declaration), or, for the cmp/drop initializers in `const` arrays, "a member function call is not supported" (dynamic initialization). Nothing newly accepted.

## kept_constant
Every value a new accepted bound can read is an element of a global or `static` local array, read by `read_array_element` (1-D, rows, element structures through `build_value_tree`/`read_aggregate_elems`), which calls `kept_constant` before it reads; the bound's own constant goes through `constant_value` (kept_constant). The cmp and drop shapes are refused in every row above: no accepted program. Where the refusal is "brace elision" or "range designator" the front end's folding destroys the written braces, so the value is never read; the kept_constant call for that cell is still in `read_array_element`. No STOP.

## m5b-keep-written's three tests (from-keep-written/*.cpp, with the hunk, no Silicon)
matrix and bool: refused unsupported_expression at L11 as expected. enumeration: refused unsupported_expression at L12 as expected, and ALSO unsupported_declaration at L10 (an enum declared in a block, decision 0018 item 2; the base build says the same) and unsupported_type at L13 (`sizeof a` of the refused array): their file, their call.
