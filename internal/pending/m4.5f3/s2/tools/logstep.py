#!/usr/bin/env python3
"""Append a step line (with the current UTC time) to the Steps section of the orchestrator state log."""
import sys, datetime
p = "build/m4.5f3/s2/orchestrator-state.md"
t = datetime.datetime.now(datetime.timezone.utc).strftime("%H:%M")
line = f"- {t} " + " ".join(sys.argv[1:]) + "\n"
s = open(p).read()
i = s.index("\n## Agents alive")
s = s[:i].rstrip("\n") + "\n" + line + s[i:]
open(p, "w").write(s)
print(line, end="")
