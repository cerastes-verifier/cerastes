# T-P (edg-fork-p). Fork worktree `m5b-fork-p`; line numbers are of 088182e8b1.
[R] = run or read this session, [I] = inferred. Probes: `build/m5b/s2/p/probes/`.

**As built: `c759f65083`** (T-P accepted, A to D). Differences from the table below: `record_preprocessing_event(kind,
position)` is extern and returns the new event (empty chain) or NULL when nothing is recorded; the node of a
`__COUNTER__` is made after its event, so it is not in its own chain; PCH works [R]; the fallback is not needed.

**For edg-fork-a.** `ev = record_preprocessing_event(ppek_..., position); if (ev != NULL) ev->name = ...;` Add the
enumerator and the fields in `macro.h`; copy strings with `alloc_primary_file_scope_il`; add the case in
`list_preprocessing_events` (its default is `unexpected_condition`). A scan repeated at instantiation raises again:
decide whether that matters. Events are recorded only when requested or under PCH processing.

## Invariant and its argument (Audit P)

*Every macro invocation whose expansion can have contributed, removed or enabled the event's own token, or a token
of the text that led to it, is in the chain; it can list more.* Where can a token of the current text come from?

| Source | Where it is scanned | Why its invocations are in the chain |
|---|---|---|
| (1) the source file | the source line | none produced it |
| (2) a replacement list (verbatim, `#`, `##` also lexed again, `__VA_OPT__`) | the invocation's modification | the modification names its node; node ancestors = lexical and argument parents, captured when the invocation began (not looked up later, so a lost modification parent does not matter) |
| (3) a raw argument | scanned again in a modification set to the invocation's node, or, for text from an expansion, where it stands (the other macro's modification) | argument parent = the current invocation (set from "(" to the end); lexical parent = the holding modification's node |
| (4) an expanded argument, copied into a replacement | the invocation's modification | it may hold names and `_Pragma`s left by invocations now over: the node's **range** (every node made while it ran) is added |
| (5) text after an invocation, read as arguments of a name it left at its end | source line or parent text; the name is in the invocation's modification | the name's node has that node as lexical parent |
| a built-in's operand (`_Pragma`, `__has_include`, ...) | tokens fetched by the built-in | the built-in has a node, the argument parent while it scans |

Removed tokens matter only where the text is scanned again, i.e. in (3)/(4): the range covers the remover. Enabled
by an earlier invocation's state change (counter value, `push_macro`): that change is itself an earlier event.
Nodes are dropped when a macro name is next found in the source line with no invocation in progress; a later read of
a dropped node is an internal error (fail closed), never a shorter chain.

Checked [R]: `p/fuzz/fuzz.py`, random macro programs; oracle: if defining macro m as empty removes events from a
line, at least as many of that line's events had m in their chain. gcc C23 900 programs, 18,367 events; Microsoft
and C++20 150 each; tree-on configuration 300: 0 violations, 0 internal errors (pcc mode: all programs are errors;
no internal error). All `changes/`, `regressions/` and every test with `__COUNTER__`/`_Pragma`/`--pcc` (3466 cases)
with the events recorded: no internal error.

## The reverse channel: shapes with no event, or an event the other build lacks

[R] gcc 15, clang 21 and EDG agree on each (`probes/rev/rev.c`, `-DVER` gives `ANN` a non-empty expansion).
`F(x)` is `__COUNTER__`.

| Shape | Other build (ANN empty) | This build | Event here |
|---|---|---|---|
| `ID(F ANN(1) (1))`, also inside `#define W ...` | invokes F, counter moves | F not invoked | none |
| `OPT(ANN(1))`, `#define OPT(...) __VA_OPT__(+ __COUNTER__)` | no expansion | expands | yes, ANN in the chain (test) |
| `OPT2(ANN(1))`, `OPT2(...) FIRST(__VA_OPT__(0,) __COUNTER__)` | expands, counter moves | does not | none |
| `XSTR(ANN(1))` (stringized after expansion) | `""` | the expansion as text | none; no counter involved |
| `HAS(ANN(1))`, `HAS(...) (0 __VA_OPT__(+1))` | `(0)` | `(0 +1)` | none; no counter involved |
| `F ANN(1) (1)` at top level or in a replacement list, not in an argument (`probes/rev/top.c`) | F not invoked | F not invoked | no difference |

**What an embedding program must check itself** (`ext_intf.rst`, "What the events do not show"): a difference
arises only where the preprocessor looks at the macro's expansion again: expanded while another invocation's
arguments (or a built-in's operand) are being expanded, or in a directive. Note for a check made on EDG's invocation
records: `#define W ID(F ANN(1) (1))` records ANN with parent W (object-like), not ID, so "no function-like
ancestor" would miss it; only "no parent at all" is closed there.

## Memory [R]

Node about 56 bytes (stock positions); dropped after each outermost invocation. `#include <bits/stdc++.h>` (C++20):
408 to 410 MB peak with and without the request, three runs each. One outermost expansion of 262,000 invocations:
168 MB to 185 MB. Those headers raise no event.

---

## 0. Interface (edg-fork-a: read this)

Declared in `src/macro.h`, implemented in `src/macro.c`, feature macro `EDG_PREPROCESSING_EVENTS`.

```c
typedef enum a_preprocessing_event_kind {
  ppek_counter_expansion,          /* __COUNTER__ expanded */
  ppek_pragma_operator,            /* _Pragma executed */
  ppek_microsoft_pragma_operator   /* __pragma executed */
  /* A later part appends an enumerator here. */
} a_preprocessing_event_kind;

typedef struct a_preprocessing_macro_invocation {
  a_const_char      *macro_name;
  a_source_position  position;             /* of the name where it was invoked */
  a_source_position  definition_position;  /* null for -D and predefined macros */
} a_preprocessing_macro_invocation;

typedef struct a_preprocessing_event *a_preprocessing_event_ptr;
typedef struct a_preprocessing_event {
  a_preprocessing_event_ptr         next;        /* NULL at the end; list order = order of occurrence */
  a_preprocessing_event_kind        kind;
  a_source_position                 position;
  sizeof_t                          n_invocations;
  a_preprocessing_macro_invocation *invocations; /* outermost first */
} a_preprocessing_event;

extern void request_preprocessing_events(void);                    /* before the front end runs */
extern a_preprocessing_event_ptr first_preprocessing_event(void);  /* asserts that they were requested */
```

Internally one routine, `record_preprocessing_event(kind, position)`, computes the chain, copies it and appends.

**How another part adds a kind.** Append an enumerator; add the field it needs to `a_preprocessing_event` (for a
dropped attribute: `a_const_char *name`; `position` is the attribute's; `n_invocations` can stay 0 or be filled by the
same routine from the attribute's place, which only works while the scan is in the text, so Part A should assume 0
unless it needs a chain); call `record_preprocessing_event` (made extern). The list, the request, the PCH saving and
the test listing are then shared. A listener that does not know a kind must refuse it (the header comment says so).

**Test listing (e).** `--list_preprocessing_events`, a command-line switch that exists only under
`INCLUDE_EDG_TEST_ATTRIBUTES`; neighbour copied: `--list_macros` (option table `cmd_line.c:1563`, output from
`fe_wrapup.c:793`). It requests the events and prints one line per event at the end of the translation unit:
`preprocessing event: __COUNTER__ at line 5 column 3 in [W (line 7), ANN (line 5)]` (file name only if not the primary
file). Printed directly, not as remarks: remarks in system headers are suppressed, and that route must be tested.

## (a) Readers, writers, callers

[R] `counter_macro_number` (`macro.c`): declared 213-216; the only read and the only increment 6346-6347; PCH saved
variable 12819; translation-unit variable 12860; reset 12901. `counter_macro_symbol`: 209-211, 6341, 12560 (entered
only under `ms_extensions || gnu_mode`), 12818, 12859, 12900. Nothing else in `src/` names them.

[R] `scan_pragma_operator`: defined 2827, one caller 6317. `scan_microsoft_pragma_operator`: defined 2931, one caller
6336. Below them `scan_pragma_string` (only from 2872), `process_microsoft_pragma_operator`; `record_pragma` with
`is_function_style_pragma` TRUE only at 2815 and 2924 (`preproc.c:3464` is the directive). `macro_invocation` has one
caller, `lexical.c:18454`, under `expand_macros`.

Events are raised: counter, at 6346 next to the increment; operators, just before the two calls (so a malformed
operator also raises one).

| Operation reached by expansion | Changes state the rest of the file sees? |
|---|---|
| `__COUNTER__` | yes: event |
| `_Pragma`, `__pragma` (every pragma: push_macro, pop_macro, once, pack, poison, ...) | yes: event |
| `__TIME__`, `__DATE__`, `__TIMESTAMP__` | no (same value at every use; TIMESTAMP reads the file's mtime) |
| `__LINE__`, `__FILE__`, `__FILE_NAME__`, `__BASE_FILE__`, `__INCLUDE_LEVEL__`, `__STDC__` | no (a function of the place) |
| `defined`, `__has_include(_next)`, `__has_embed`, `__is_identifier`, `__has_warning`, `__building_module`, `__has_attribute/_builtin/_cpp_attribute/_c_attribute/_feature/_extension` | no: queries [R `scan_has_include` 5509: a header search]; macros expanded in their operands go through the same increment |
| the predefined-macro file (`process_predefined_macro_file` 11625) | no: text macros only; a use of one is an ordinary invocation |
| a `#pragma` or `#define` directive | cannot come from an expansion. One written inside a macro argument is processed while the argument is collected, by every compiler (record 0074 item 18): not an operator, no event |

## (b) Alive at back_end(); list or callback

[R] `back_end()` is called at `cfe.c:170`, after `fe_wrapup()`; it is not called after an error
(`suppress_back_end`, unless `CALL_BACK_END_EVEN_WITH_ERRORS`), and a catastrophe exits before it. File-scope IL
memory is alive there (the macro invocation records live in it).

**Recommendation: a list** (the orchestrator's preference holds). Entries are self-contained copies (names and
positions, no index into EDG's records, which `revert_macro_invocation_record` removes), allocated in file-scope IL
memory: no IL structure changes. After an error the list holds everything up to where the front end stopped and the
program is rejected anyway; nothing is removed from it, ever. A callback would add nothing and would lose the events
of a PCH.

- **Second translation unit, second run:** head and tail are reset in `macro_trans_unit_init` and registered with
  `register_trans_unit_variable`. The request itself is not reset.
- **PCH:** the counter is saved and restored (12819), so a header state restored from a PCH had expansions this run
  never saw. Therefore events are recorded whenever they are requested **or** PCH processing is on, and head and tail
  are PCH saved variables (as `last_macro_invocation_record_block` is): a restored PCH restores its events. [I] until
  tested with `--create_pch`/`--use_pch`; if it cannot be made to work, the fallback is a command-line error for
  events with PCH (fail closed).
- **Opt-in:** with no request, nothing is recorded and no memory is used; `first_preprocessing_event()` asserts, so an
  embedding program that forgot to ask cannot read an empty list as "nothing happened".

## (c) The chain: NOT from EDG's invocation records

**[R] EDG's records (`MACRO_INVOCATION_TREE_IN_IL`, cerastes's configuration) leave the annotation out of the `W`
shape.** `#define ANN(e) ... (e) ...`, `#define W(x) ANN(__COUNTER__ >= 0)`, `W(1)` with today's `cerastes-fe.sh
--il_display` (`probes/w.c`, `w.ild`): records 1 W (parent 0), 2 ANN (parent 1), 3 `__COUNTER__` **(parent 1 = W, not
2)**. Cause [R code]: an argument whose text came from an expansion is pre-expanded by rescanning that text where it
is (`macro.c` 7012-7045, `initial_raw_text_not_in_primary_source_line`), so a name in it takes the parent of W's
source line modification. A reader on these records would accept the program: wrong program verified. The plan's and
F4's assumption that the records give the chain does not hold.

**Design (independent of the configuration; the same chain in EDG's stock build):** the front end keeps its own
small node per macro invocation, only when events are recorded:
- `lexical` parent: the node carried by the source line modification(s) the macro's name stands in (a new field of
  `a_source_line_modif`, not IL; set on every replacement text, on the argument-rescan text and on the Microsoft
  inert-name text);
- `argument` parent: the node whose arguments are being collected or pre-expanded now (a variable saved and restored
  in `macro_invocation`);
- the range of nodes created while the invocation itself was running (its arguments; in the Microsoft traditional
  preprocessor also the flattening rescan).

An event's chain = every node reachable from the modification(s) of its own name and from the current argument node,
through both parents, plus, for each node reached through a `lexical` edge, its range. Sorted by creation: outermost
first. It is an over-approximation: "every invocation the event stands in, or that was expanded inside the arguments
of one of them and may have left the text". The range is needed: see (d).

Positions of entries: where each name was invoked (`a_source_position`). Without
`FULLY_RESOLVED_MACRO_POSITIONS` (EDG stock) a position inside an expansion is that of the outermost invocation; with
it, `orig_seq`/`orig_column` give the spelling. So no second configuration is needed for the chain; I will still
compile one build with `-DMACRO_INVOCATION_TREE_IN_IL=1` and run the tests by hand.

Chains (`ANN` uses its argument; [R] marks an expansion seen by the counter's value in `probes/f1.c`, `f2.c`):

| Shape | Event? | Chain |
|---|---|---|
| `ANN(__COUNTER__ >= 0)` directly | yes | ANN |
| `#define W(x) ANN(__COUNTER__ >= 0)`, `W(1)` | yes | W, ANN (EDG's records: W only) |
| counter in ANN's replacement list | yes | ANN |
| argument expanded before substitution, `ANN(M(__COUNTER__))` | yes | ANN, M |
| argument used twice | one (one increment) [R] | ANN |
| argument never used | none: not expanded [R] | - |
| argument only an operand of `#` or `##` | none: not expanded [R] | - |
| argument only inside `__VA_OPT__`, variadic part empty | yes: EDG expands it (counter moves) [R] | the macro |
| name formed by `##` (also lexed again), in a replacement list | yes, at the rescan | the macro (plus its range) |
| `ANN(F)(__COUNTER__)`: name formed inside, arguments follow outside | yes | ANN, F (too many: another compiler compiles those arguments; fail closed) |

## (d) `_Pragma` in a nested invocation

[R code] At 6308 (`__pragma`: 6327) `macro_depth > 1` returns it as an identifier; nothing marks it inert, so it
stays in the expanded argument text and runs when the replacement text that received it is rescanned at depth 1 (if
that happens inside another argument, it waits again). [R] `probes/d1.c`: `ID(ANN(_Pragma("push_macro(\"N\")")))`
runs it (N is 1 afterwards). Never run = no state change = no event.

The event is raised where it runs. There the text is in **ID's** replacement and ANN has returned: by source line
modifications (and by EDG's records) the chain is ID only, ANN is lost, and in the erased build ANN's argument never
runs: a hole. The range rule of (c) gives ID, ANN. Same for an object-like macro giving `_Pragma` inside ANN's
argument, and for a function-like name left over from an argument and called later. When ANN is the outermost
receiver (`ANN(_Pragma(..))`, or `W` around it) the chain is ANN, or W, ANN.

## (f) The other routes

| Route | Event | Chain |
|---|---|---|
| `#if` / `#elif __COUNTER__` [R increments] | yes | empty |
| computed `#include`, `#line __COUNTER__` [R increments], other directives that expand | yes | the macros used |
| `-D X=__COUNTER__`, use of X [R] | yes | X (definition position null) |
| system header: at file level, or through its macro in user code [R] | yes, same as any file | its macros |
| `--preinclude` file [R] | yes | - |
| skipped group | none (not expanded) | - |
| a module or header unit built separately | its events are in that build, not in the importer's | limit, to be written down |

## Tests planned (step 2)

`tests/tests/changes/GH-pp-events*.sft.c[pp]`, C23 and C++20 where both apply, with `--list_preprocessing_events` and
`match_regex` per line: every route of record 0074 item 18 (replacement list, pasted name, paste lexed again,
`__VA_OPT__`, `-D`, system header, `#if`), the `W` shape, `ID(ANN(_Pragma(..)))`, the object-like and left-over-name
forms of (d), skipped group and unused argument (no event), `__pragma` under `--microsoft`, `cpfe-cp` for one. PCH if
the harness can do two steps, else by hand and recorded.
