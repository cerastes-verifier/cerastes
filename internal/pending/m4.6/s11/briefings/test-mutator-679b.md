# test-mutator-679b (M4.6 session 11): finish the pins of questions 679 and 683

You take over from test-mutator-679 (context full). Read `$S/briefings/common.md`, `$S/briefings/test-mutator-679.md`, its state file
`$S/test-mutator-679-state.md` and reports `$S/test-mutator-679-report-{2,3}.md`, then the rules: decision 0074 item 18 "The rule for them" (1) to (6) and decision 0011
item 4's last sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers", (a) to (f) (both uncommitted, in the worktree). Role
`test-mutator-679b`: reports `$S/test-mutator-679b-report-<k>.md`, state `$S/test-mutator-679b-state.md`, scratch `$S/test-mutator-679b/`. You own `tests/`, the doc examples,
`scripts/run_tests.py`, `scripts/test_run_tests.py`. Machine share: 3 verifier runs, one `run_tests.py` runner, only when I say so (but for `--check-headers`).

**Changed since your predecessor's briefing: no existing `expect:` line changes.** The orchestrator's permission for three re-expected files (questions 683 and 684) is
WITHDRAWN: the owner has not answered, and an existing expectation changes only on his word. The product changed instead: the refusal of a `-D` value is reported last (so
`config_read_command_line_paste_gate_utf8.c` keeps `config_macro_read @ L10`), and the GNU comma is refused per use (0011 (a)). `tests/annotations/pp_gnu_comma_paste.c` and its
twin stay as they are in the repository (check: `git diff --stat -- tests/annotations` shows neither). Delete the drafts under `$S/test-mutator-679/reexpect/`.
1. **Job B** (679's commit; `$S/test-mutator-679/jobB-files.txt`): two tests still fail, `source_null_before_embed.c` and `source_null_in_comment.c`: the error's source excerpt stops at
   the null character and the harness cannot find the next line. The implementer (edg-backend-683) looks whether the product can print it whole cheaply; if I tell you it cannot, move the two
   cases to `scripts/test_run_tests.py` (the class of your predecessor's live cases: a temporary file, the tag and the line checked in the output) and take their files and
   `.gitattributes` lines out (tell me the lines; I own that file). Check the list again for a pin of each part of the rule, and that it holds no file of Job C.
2. **Job C** (683's commit; `jobC-files.txt`): rework the comma pins for the per-use rule: must-fail: `COUNT()` of `#define COUNT(...) G(0, ##__VA_ARGS__)` (il-analyst's va.c), `F(0, )`, a use through
   another macro with an empty argument, a macro with the form on an `#if` line; must-verify: `F(0)`, `F(0, x)`, an unused definition, the `__VA_OPT__(,)` pair. The error is at the use's line. The other pins
   as the record states them ((b): every `__LINE__`; positions: (c), (d) at the `#define` of a verified file's macro, else at the `#if`; (f) and the predicate names at the `#if`).
3. When I name the frozen builds: one run of Job B's changed files on c2b and of all of Job C's on c3; the harness self-tests of the new classes.
Never `git add`, never commit, never call the advisor.
