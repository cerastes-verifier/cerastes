import re,sys
W="/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/"
def mk(name, twin, pins, prereg, body, rows):
    """rows: list of (text with {0},{1}) lines numbered by `// <- here N` markers (N = 0,1,..)"""
    hdr_tail = ["// mode: c23, c++20", "// twin: " + twin, "// Pins: " + pins,
                "// Pre-registered from record 0075 items 8 and 10 (Part C1), probed on frozen/c1c (run-c1c2) in both modes before the first run (question 160 wording: the expect rows come from that probe; test-mutator-c4's report 3 argued the bound row unkillable only for \"abc\"[4] and the string-argument site): " + prereg,
                "#include <cerastes.h>"]
    n = len(rows)
    lines = ["// expect: X"] * n + hdr_tail + body.strip("\n").split("\n")
    marks = {}
    for i, l in enumerate(lines):
        m = re.search(r"// <- here (\d+)", l)
        if m:
            marks[int(m.group(1))] = i + 1
    lines = [re.sub(r" ?// <- here \d+", "  // <- here", l) for l in lines]
    exp = ["// expect: " + re.sub(r"\{(\d+)\}", lambda m: str(marks[int(m.group(1))]), r) for r in rows]
    lines[:n] = exp
    open(W + "tests/memory/negative/" + name + ".c", "w").write("\n".join(lines) + "\n")
