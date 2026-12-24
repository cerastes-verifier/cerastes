"""pg.py: exact replacements in a page; each old text must stand exactly once."""
from pathlib import Path
import os
W = Path(os.environ.get('PGROOT', '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7'))
def edit(path, pairs):
    p = W / path; s = p.read_text()
    for old, new in pairs:
        n = s.count(old)
        assert n == 1, (path, n, old[:90])
        s = s.replace(old, new)
    p.write_text(s); print('edited', path, len(pairs))
P = 'doc/modules/ROOT/pages/'
