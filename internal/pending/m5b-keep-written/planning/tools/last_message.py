#!/usr/bin/env python3
"""Write the last long assistant text of an agent's JSONL transcript to a file: last_message.py <transcript> <out.md>"""
import json, sys
best = ""
for line in open(sys.argv[1], errors="replace"):
    try:
        e = json.loads(line)
    except Exception:
        continue
    m = e.get("message") if isinstance(e, dict) else None
    if not isinstance(m, dict) or m.get("role") != "assistant":
        continue
    c = m.get("content")
    text = c if isinstance(c, str) else "".join(p.get("text", "") for p in c if isinstance(p, dict) and p.get("type") == "text")
    if len(text) > 1500:
        best = text
open(sys.argv[2], "w").write(best)
print(sys.argv[2], len(best))
