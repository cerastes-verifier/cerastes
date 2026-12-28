# DRAFT for the owner to file (sessions never open upstream issues, PRs or Discussions: decision 0003 item 6)

Written 2026-12-27 (M5b keep-written, half A; record 0084). Two additions of the fork's series to the front end's interface
for programs that embed it. They are independent of each other and of the attribute series; the bug fixes found beside them
are `internal/edg_bugs/0035` to `0039`, `0044` and `0045`, each with its own branch (the field's tests rest on 0035 and 0044).

## 1. A constant says that its value was written

### Title
Record in the IL that the value of a constant was written, not computed

### The problem
The front end folds constant expressions and usually keeps the expression behind the value (`a_constant::expr`). A literal
has none, by design (`il_def.h`: "Otherwise, NULL"). A program that reads the IL therefore cannot tell a literal from a value
whose expression was not recorded, and the front end does not record it in a number of places: a template argument outside a
template, a tree that mixes memory regions, an enumerator without an initializer, a subobject that the interpreter makes.

For a source analyzer the difference matters. The value that the front end computes may be one of several that compilers
give (`sizeof` of a type of another library, a call that is evaluated with other limits), and an analyzer that wants to show
the user what the source says must know when it does not know. "No expression" is the absence of a sign and changes meaning
with every new place that drops one.

### The proposal
A two-bit field `origin` in `a_constant`, with the values `cno_unknown` (0), `cno_literal`, `cno_empty_initializer` and
`cno_enumerator` (External Interface, "Constant Origins", has the text). Only the places that read the source set it: the
primary-expression scanner for a literal token, the initializers that write no value, the use of an enumerator's name, a
braced list. Everything that makes or changes a value leaves `cno_unknown`: `clear_constant` and `set_constant_kind` set it, a
constant with an expression never has another value, and a construct that hands on its operand's own constant (`+`, a cast,
`?:`, the comma, `_Generic` ...) clears it. As a second check the operand remembers the range at which its literal was
written, and the field is dropped where the operand no longer stands there.

A place that forgets to set the field loses information; a place that forgets to clear it would claim something false. The
list of the places that copy a constant was therefore made by the compiler (deprecated copy members, and `clang-query` over
the build's compile database: the two agree), and each line has a verdict; the scripts can be part of the contribution.

### Cost
Two bits in a run of bit-fields that has room (no change of size or offset of any other member of `a_constant` on Linux; on
macOS `kind` moves by one byte and the size stays), one source range in `an_operand`, which is not part of the IL.
`--il_display` prints the field when it is set.

### Questions for the maintainers
1. Is the field wanted for every configuration, or behind a macro?
2. Should it survive the IL being written and read back? Today it may be lost there, never gained.
3. `is_simple_zero` is a flag of the same kind and is inherited by results that start as a copy of an operand (`(int)0`,
   `+0`, `(1, 0)`): both its readers look at the token's own constant, so nothing is wrong today. The new helper could clear it
   too.

### Series
One commit, `a8fafbf1ee` ("A constant records that its value was written"), on the fork's branch `cerastes-keep-written`; it needs 0035's
commit first (`fe443d74f1`).

## 2. The event of a pragma operator describes its operand

### Title
Preprocessing events: record where the operand of `_Pragma` and `__pragma` comes from

### The problem
`a_preprocessing_event` (the fork's series, External Interface, "Preprocessing Events") records a pragma operator before its
operand is scanned: the position of the operator and the macros that *it* came through. `_Pragma(STR(x))` with a macro of the
program looks like the header's own `_Pragma("...")`, so a reader cannot say who wrote the pragma's text.

### The proposal
Collect the chain after the operand has been read, with every macro invocation that was made while it was scanned (one that
supplies the `(`, the string literal or the `)`, one that adds or removes tokens, one that is expanded while the pragma itself is
read), and leave the operator out of its own chain. Give the event four positions: the `(`, the first and the last token of the
operand (both the string literal for `_Pragma`) and the `)`; a position that the front end did not scan is null.
`--list_preprocessing_events` prints them, with `written at` and the place of the token's own text where the front end records it
(`FULLY_RESOLVED_MACRO_POSITIONS`). `EDG_PREPROCESSING_EVENTS` becomes 2, so that a program that embeds the front end can ask for
it. The tokens of a `__pragma` operand between the first and the last have no position in the event.

### Series
One commit, `8f77e97627` ("The preprocessing event of a pragma operator covers its operand"), on the preprocessing events of the
fork's series.
