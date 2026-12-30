#!/usr/bin/env python3
"""lane-v/tables.md from originals.json, functions-renamed.json, twins.json and cerastes/."""
import json
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
import sys
sys.path.insert(0, HERE)
import cerastes_runs as cr
import vf_differential as vf
from linemaps import read_map, original_of, PORTS

# VeriFast's three expected failures of address_of_local.c and two of carrays.c, checked by -allow_should_fail
SHOULD_FAIL = {"address_of_local": [158, 174, 185]}

# the class of each twin whose line or verdict differs (read from the messages by hand)
CLASS = {
    "memcmp_invariant_no_result": "loop contract (VeriFast's requires/ensures) against loop invariant: cerastes fails the function's postcondition, VeriFast the loop's `ensures`",
    "memcpy_body_wrong_value": "loop contract against invariant: same loop, VeriFast fails its `ensures` (7), cerastes invariant-preserved at the invariant (counterpart: `requires`, 6)",
    "memcpy1_body_wrong_value": "loop contract against invariant: as memcpy_body_wrong_value (24 against 23)",
    "memcpy_test_null_zero_count": "VERDICT DIFFERS: VeriFast verifies `memcpy(0, 0, 0)`; cerastes's range atoms need a non-null pointer into a live block (the port's header, item 3)",
    "reverse_dispose_nonempty": "the port's own `check(head == NULL)` before its `abort` stands for VeriFast's leak report at the end of the function",
    "stack_dispose_nonempty": "as reverse_dispose_nonempty",
    "reverse_push_wrong_value": "predicate value parameter (question 548): VeriFast fails the `close nodes(n, ints_cons(value, values))`, cerastes, whose predicate has no value, the postcondition",
}


def load(name):
    with open(os.path.join(HERE, name)) as f:
        return json.load(f)


def cerastes_result(path, mode):
    for p, m, result in cr.runs():
        if os.path.realpath(p) == os.path.realpath(path) and m == mode:
            break
    else:
        return None
    if not os.path.exists(result):
        return None
    text = open(result).read()
    code = int(re.match(r"exit (-?\d+)", text).group(1))
    errors = [(c, int(n)) for n, c in re.findall(r":(\d+): error: ([a-z0-9-]+(?::[a-z0-9-]+)?):", text)]
    return code, errors, text


def modes(path):
    return [m.strip() for m in ",".join(cr.header(path, "mode")).split(",") if m.strip()]


def expects(path):
    out = []
    for line in cr.header(path, "expect"):
        if line == "verified":
            out.append("verified")
        m = re.match(r"error (\S+) @ L(\d+)", line)
        if m:
            out.append((m.group(1), int(m.group(2))))
    return out


def cerastes_cell(path, mode):
    """(text of the cell, whether the run gave exactly what the file expects); NOT MEASURED otherwise."""
    got = cerastes_result(path, mode)
    if got is None:
        return "not run", False
    code, errors, text = got
    want = expects(path)
    if code in (124, 137) or "did not finish within" in text:
        return "NOT MEASURED (exit %d)" % code, False
    if want == ["verified"]:
        ok = code == 0
        return ("verified" if ok else "exit %d %s" % (code, errors)), ok
    wanted = sorted(w for w in want if w != "verified")
    ok = code == 1 and sorted(errors) == wanted
    return ", ".join("%s@%d" % e for e in errors) or "exit %d" % code, ok


def vf_cell(run):
    if run["verdict"] == "verified":
        return "verified (%s)" % re.search(r"\((\d+) statements", run["text"]).group(1)
    if run["verdict"] == "error":
        return "fails at %d: %s" % (run["line"], run["message"].split(". (")[0][:60])
    return "OTHER"


def main():
    originals = load("originals.json")
    renamed = load("functions-renamed.json")
    twins = load("twins.json")
    by_port = {}
    for name, path in ((os.path.splitext(os.path.basename(p))[0], p)
                       for p in open(os.path.join(HERE, "twins.lst")).read().split()):
        by_port.setdefault(twins[name]["port"], []).append((name, path))

    out = ["# Lane V: VeriFast (0fb63506, bin/verifast of 2026-10-07) against cerastes (base 6a648313a2, frozen)", "",
           "## Ports (26 over 23 originals)", "",
           "VeriFast's command is testsuite.mysh's line (`verifast_both` runs it twice: the default prover and",
           "`-prover redux`; this binary's default is Redux; both gave the same verdict everywhere). `ovf on`: the same without",
           "`-disable_overflow_check`, where the line has it; for cell.c, which has no line and fails `-c` by an overflow, the run *without* the check.",
           "", "| Port | Original (testsuite line) | VeriFast command | VeriFast | ovf on | cerastes c23 / c++20 | Twins: same line / statement / differ / none | Agreement |",
           "|---|---|---|---|---|---|---|---|"]
    for port in sorted(os.listdir(PORTS)):
        if not port.endswith(".c"):
            continue
        key = original_of(port)
        record = originals[key]
        runs = record["runs"]
        first = runs[0]
        both = [r for r in runs if r["set"] in ("testsuite", "plain")]
        assert len({r["verdict"] for r in both}) == 1, key
        ovf = [r for r in runs if r["set"] in ("overflow-on", "no-overflow")]
        path = os.path.join(PORTS, port)
        cells = [cerastes_cell(path, m) for m in modes(path)]
        ported = " / ".join(c for c, _ in cells) if len({c for c, _ in cells}) > 1 else cells[0][0] + " (both)"
        matched = all(ok for _, ok in cells)
        tally = [0, 0, 0, 0]
        for name, _ in by_port.get(port, []):
            t = twins[name]
            if t.get("counterpart") is None:
                tally[3] += 1
            elif t["same_line"]:
                tally[0] += 1
            elif t["same_statement"]:
                tally[1] += 1
            else:
                tally[2] += 1
        ovf_text = "-"
        if ovf:
            label = "without: " if ovf[0]["set"] == "no-overflow" else ""
            ovf_text = label + vf_cell(ovf[0])
        vf_text = vf_cell(first)
        if key == "address_of_local":
            vf_text += "; its 3 `should_fail` lines fail as marked (158, 174, 185)"
            mapping = dict(read_map(open(path).read().split("\n"))[1])
            lines = sorted(mapping[n] for c, n in expects(path))
            assert lines == SHOULD_FAIL[key], lines
            agree = "same verdict, same 3 lines through the map"
        elif key == "functions":
            agree = "class functions.c's duplicate name: VeriFast rejects the file; with 5 ghost names renamed it verifies only without the overflow check (%s)" % vf_cell(renamed["renamed-no-overflow"])
        elif key == "cell":
            agree = "class overflow check: VeriFast verifies only without it; the port adds bounds in `requires`"
        elif matched and first["verdict"] == "verified":
            agree = "same verdict (verified)"
            if ovf and ovf[0]["set"] == "overflow-on" and ovf[0]["verdict"] == "error":
                agree += "; overflow class: with the check on VeriFast fails at %d, the port states bounds or a wider type" % ovf[0]["line"]
        else:
            agree = "DIFFERS"
        if not matched:
            agree = "CERASTES RUN NOT AS EXPECTED: " + agree
        line = record["testsuite_line"]
        out.append("| %s | %s (%s) | `%s` | %s | %s | %s | %s | %s |" % (
            port, record["original"], line if line else "no line",
            first["command"].rsplit(" ", 1)[0], vf_text, ovf_text, ported,
            " / ".join(str(n) for n in tally), agree))

    out += ["", "## Twins (%d)" % len(twins), "",
            "Original line = the counterpart, through the line map, of the line cerastes's twin expects.",
            "VeriFast's `at` is the line of its message (often the contract clause consumed), `stmt` the statement it was",
            "executing (the innermost `Executing ...` entry of its `-json` trace); both in the unedited original's numbering",
            "(`+L` = an inserted line, the counterpart of twin line L). VeriFast stops at its first error.", "",
            "| Twin | cerastes expects (and both modes gave it) | Original line | VeriFast at / stmt | Result |",
            "|---|---|---|---|---|"]
    totals = {"same line": 0, "same statement": 0, "differs": 0, "no counterpart": 0}
    not_expected = []

    def show(who):
        if not who:
            return "-"
        return str(who[1]) if who[0] == "o" else "+%s" % who[1]

    for port in sorted(by_port):
        for name, path in sorted(by_port[port]):
            t = twins[name]
            cells = [(m, cerastes_cell(path, m)) for m in modes(path)]
            bad = [(m, c) for m, (c, ok) in cells if not ok]
            gave = ", ".join("%s@%d" % tuple(e) for e in t["expect"])
            if bad:
                not_expected.append((name, bad))
                gave += " - NOT: " + "; ".join("%s: %s" % b for b in bad)
            else:
                gave += " - yes (%s)" % ", ".join(m for m, _ in cells)
            if t.get("counterpart") is None:
                totals["no counterpart"] += 1
                out.append("| %s | %s | - | not run | no counterpart: %s |" % (name, gave, t["reason"]))
                continue
            run = t["run"]
            if run["verdict"] == "error":
                seen = "%s / %s" % (show(t["got"]), show(t["statement"]))
            else:
                seen = run["verdict"]
            if t["same_line"]:
                result = "same verdict, same line"
                totals["same line"] += 1
            elif t["same_statement"]:
                result = "same verdict, same statement"
                totals["same statement"] += 1
            else:
                result = CLASS[name]
                totals["differs"] += 1
            if t.get("note"):
                result += " (%s)" % t["note"]
            out.append("| %s | %s | %s | %s | %s |" % (name, gave, show(t["want"]), seen, result))
    out += ["", "## Line maps", "",
            "Checked by script against the originals (linemaps.py exact text, linemaps_sim.py low similarity, read by eye,",
            "linemaps_align.py alignment). Four were wrong and are repaired (comment lines only):", "",
            "- carrays.c: every entry's port line was one short (10:1 for 11:1, ... 42:26 for 43:26).",
            "- malloc_block.c: every entry wrong; now 10:3, 14:7, 16:11, 17:12, 18:13, 19:15.",
            "- call_in_struct_init.c: three entries named port line 5 (a header comment); now 16:8, 22:14, 25:19.",
            "- struct_assignment.c: 5:11 is 20:11; 39:33, 42:36, 48:42, 51:45 were one past, 64:59 and 76:74 off; now 39:32, 42:35, 48:41, 51:44, 64:60, 76:72.", "",
            "The other 22 hold: an entry whose two texts differ is a paraphrase (contract, predicate, cast, `NULL`,",
            "`CHECK`), or a split line (memcmp.c 39:16). The maps of the two carrays_vf_fail twins are right.", "",
            "## Limits of this comparison", "",
            "- VeriFast reports one error and stops; where a twin expects more than one, only one is compared.",
            "- The twins' counterpart edits are written by hand in vf_twins.py (SPEC); `twin-<name>/` under lane-v/run/ holds each edited original.",
            "- functions.c's twins ran on the copy with the five ghost names renamed (not an unmodified original).",
            "- cell.c's and functions.c's twins ran with `-disable_overflow_check` (no testsuite line).",
            "- Categories are not compared (VeriFast has none)."]
    out += ["", "Totals: " + ", ".join("%s %d" % kv for kv in totals.items()) + ".",
            "Twins whose cerastes run was not as expected: %s" % (not_expected or "none"), ""]
    with open(os.path.join(HERE, "tables.md"), "w") as f:
        f.write("\n".join(out))
    print("\n".join(out[-3:]))
    print([l for l in out if "CERASTES RUN NOT" in l or "| DIFFERS" in l])


main()
