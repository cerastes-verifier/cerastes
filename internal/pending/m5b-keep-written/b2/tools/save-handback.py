#!/usr/bin/env python3
"""save-handback.py <agent id> <out.md>: writes an agent's last SubagentHandback text (or last assistant text) from its transcript."""
import json
import sys
T = "/tmp/claude-1000/-home-matt-Documents-cerastes-cerastes--claude-worktrees-m5b-keep-written/f6e65476-ee54-4971-9499-c57da7321ee0/tasks/"
best = last = None
for line in open(T + sys.argv[1] + ".output"):
    try:
        m = json.loads(line)
    except ValueError:
        continue
    c = (m.get("message") or {}).get("content")
    if (m.get("message") or {}).get("role") != "assistant" or not isinstance(c, list):
        continue
    for b in c:
        if b.get("type") == "tool_use" and b.get("name") == "SubagentHandback":
            best = b["input"].get("message") or b["input"].get("report") or max((v for v in b["input"].values() if isinstance(v, str)), key=len)
        elif b.get("type") == "text":
            last = b["text"]
t = best or last
open(sys.argv[2], "w").write(t + "\n")
print(len(t), "characters:", t[:80].replace("\n", " "))
