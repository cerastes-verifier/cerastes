#!/usr/bin/env python3
# usage: slog.py "text"  -- adds a timed line to the state log, at the end of its "## Log" section
import subprocess, sys
p = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s2/orchestrator-state.md'
t = open(p).read()
now = subprocess.run(['date', '-u', '+%H:%M'], capture_output=True, text=True).stdout.strip()
head, sep, rest = t.partition('\n## Agents alive')
open(p, 'w').write(head.rstrip('\n') + f'\n- {now} {sys.argv[1]}\n' + sep + rest)
