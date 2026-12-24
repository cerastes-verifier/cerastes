#!/usr/bin/env python3
"""The corrections of the advisor's report 3 to the landed documents.  argv[1]: the tree."""
import pathlib, sys
W = pathlib.Path(sys.argv[1])
def sub(rel, pairs):
    p = W/rel; s = p.read_text()
    for o, n in pairs:
        assert s.count(o) == 1, (rel, o[:90], s.count(o)); s = s.replace(o, n)
    p.write_text(s)
sub("internal/decisions/0073-owning-trees-and-mutual-cycles.md", [
("every form of \"Not built\" keeps its outcome and is pinned; every listed limit is pinned as it behaves.", "every form of \"Not built\" keeps its outcome and is pinned; every listed limit is pinned as it behaves, but the `return` half of question 1208 (exit 3, which a test cannot expect) and the caps for three and more links (the self-test pins their text only)."),
("takes the nested blocks and the inserted `if`s out of every changed file and gives the old text byte for byte, maps too;", "takes the nested blocks and the inserted `if`s out of every changed file and gives the old text byte for byte, maps too (but for three doc examples whose source lost its written fold);"),
])
sub("internal/notes/m8.md", [
("at depth 1 it\n  changes the Viper of two existing programs (`fnptr_node_payload.c`, `fnptr_node_payload_untested.c`), so it waits for the owner's word. The call is pinned (`own_deep_limit_root_payload_site.c`).",
 "at depth 1 it\n  changes the Viper of eight tests (two older than S13: `fnptr_node_payload.c`, `fnptr_node_payload_untested.c`) and of four self-test cases, two of which pin today's outcome (`own_deep_limit_root_payload_site.c`, `s13f_root_payload_site_one_level_has_no_row`), so it waits for the owner's word (the handoff's §8); if yes, S14 does it."),
("one function over a tree and a list with many chains, none in 300 s (`audit-r2/p/a1_adjacent.c`).", "one function over a tree and a list with many chains, none in 300 s (`audit-r2/p/a1_adjacent.c`); eight functions over trees with several links open, none in 300 s under load, their smaller forms as expected (Audit U, \"Not reached\")."),
])
sub("internal/notes/m4.8.md", [
("`read_fold_block` and `chain_unfold_problem` in `scripts/lint_viper.py`.", "`read_fold_block` and `chain_unfold_problem` in `scripts/lint_viper.py`. What no audit reached: the caps of 8 and 4 with chain prefixes, a `goto` out of a loop with nodes open, a `CERASTES_CHECK(0)` behind a loop's entry with a nested fold, the auditors' own programs in C++20 (a few only), Commit 3's stricter lint rule."),
])
p = W/"internal/questions.md"; s = p.read_text()
i = s.index("## S13 session 1 (2026-12-24)"); head, tail = s[:i], s[i:]
def once(o, n):
    global tail
    assert tail.count(o) == 1, (o[:90], tail.count(o)); tail = tail.replace(o, n)
once("With one open node it stays as it was (its row would change two existing programs, `fnptr_node_payload.c` and `fnptr_node_payload_untested.c`): `internal/notes/m8.md`.",
     "With one open node it stays as it was: its row would change the Viper of eight tests (two older than S13, `fnptr_node_payload.c` and `fnptr_node_payload_untested.c`) and four self-test cases, two of them pins of today's outcome (`internal/notes/m8.md`). **Open for the owner's word: `internal/handoff.md` §8.**")
once("(b) in a narrow form: M8.", "(b) in a narrow form: M8. **Open for the owner's word: `internal/handoff.md` §8.**")
once("settled by the orchestrator). `s->head->value` in a lemma", "settled by the orchestrator, confirmed by the advisor). `s->head->value` in a lemma")
p.write_text(head + tail)
sub("doc/modules/ROOT/pages/memory.adoc", [
("  of a structure (`+s->head->value+`; read the value before the loop), and the same in a lemma\n  (which holds what it reads by `cerastes_reads`); in the condition of a\n",
 "  of a structure (`+s->head->value+`; read the value before the loop), and in the condition of a\n"),
])
