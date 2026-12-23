#!/usr/bin/env python3
# usage: slog.py "text"  -- append a line with the real UTC time to the state log's Log section
import sys, datetime
p = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1/orchestrator-state.md'
t = open(p).read()
line = '- %s %s\n' % (datetime.datetime.now(datetime.timezone.utc).strftime('%H:%M'), sys.argv[1])
t = t.replace('\n## Agents alive', line + '\n## Agents alive', 1)
open(p, 'w').write(t)
