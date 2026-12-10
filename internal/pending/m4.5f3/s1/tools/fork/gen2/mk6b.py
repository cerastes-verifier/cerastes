import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from lib import build
EXPW = r'expected\s+a\s+declaration'
cases = [
 ('An attribute that is not a spec-only one on an empty declaration at file scope is as before: a warning.', '[[gnu::foo]]; // N:warning:unknown\\s+attribute\\s+"gnu::foo"\nint v1;'),
 ('A registered attribute without code on an empty declaration is as before: the warning and the error.', '[[edg::r_fn]]; // E:attribute\\s+does\\s+not\\s+apply\\s+to\\s+any\\s+entity'),
 ('An empty attribute list on an empty declaration is as before: the warning.', '[[]]; // N:warning:' + EXPW),
]
build('GH-spec-only-empty-decl-c', '.sft.c', '--c23', cases,
      '[GH #?] An attribute-declaration without spec-only code is as before in C23',
      ['// The attribute-declaration at file scope that C23 diagnoses ("expected a declaration") is taken over only for an',
       '// attribute that has spec-only code (GH-spec-only-file-c); any other attribute on an empty declaration behaves as',
       '// before, so this test passes on the commit that added the code too.'])
