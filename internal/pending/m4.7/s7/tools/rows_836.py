"""internal/il-inventory.md: two rows that Audit P found wrong (questions 832, 833; closed by 836)."""
from pg import edit
import re, os
from pathlib import Path
W = Path(os.environ['PGROOT']); p = W / 'internal/il-inventory.md'; t = p.read_text()
a = 'an asm label on any declaration, a file-scope `asm`'
assert t.count(a) == 1; t = t.replace(a, 'an asm label on any declaration but a local `register` variable\'s, whose register the encoder does not read (Audit P: question 836), a file-scope `asm`')
b = '| `ident`, `#ident`, `once`, `hdrstop`, `no_pch` | yes | no effect on the program\'s meaning |'
assert t.count(b) == 1; t = t.replace(b, '| `once`, `hdrstop`, `no_pch` | yes | no effect on the program\'s meaning |\n| `ident`, `#ident` | yes | gcc writes the string of `#ident` into the assembler\'s text as it stands, so a quote in it ends the directive and any directive can follow (Audit P: question 836); `#pragma ident` does nothing in either |')
p.write_text(t); print('rows corrected')
