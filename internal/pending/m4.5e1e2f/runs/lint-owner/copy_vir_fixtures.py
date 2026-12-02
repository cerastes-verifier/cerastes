#!/usr/bin/env python3
"""ONE-SHOT, already run (lint-owner-2, 2026-12-01): replaced 43 fixtures under scripts/testdata by their il02 counterparts (the VIR self-test output with the witness comment),
after proving that the counterpart with its witness comment stripped is byte-equal to the fixture.  data/vir_pairs.txt names each pair; data/il02sel holds the counterparts.  NEVER run again."""
import re
from pathlib import Path
D = Path("build/m4.5e1e2f/lint-owner/data")
WIT = re.compile(r" ?// cerastes:struct-types[^\n]*")
for l in (D / "vir_pairs.txt").read_text().split("\n"):
    if not l:
        continue
    f, n = l.split()
    new = (D / "il02sel" / n).read_text()
    old = Path(f).read_text()
    assert WIT.sub("", new) == old, (f, n)
    assert Path(f + ".map").exists()
    Path(f).write_text(new)
