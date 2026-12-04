#!/usr/bin/env python3
"""Read-only: for each file, the set of `@ L<n>` rows must equal the set of lines carrying `<- here`
(rows of one line may repeat). Files with no `<- here` marker are listed as 'no-marker'."""
import re, sys
bad = 0
for path in sys.argv[1:]:
    lines = open(path).read().split('\n')
    rows = set()
    for l in lines:
        m = re.match(r'// expect: (?:error|rejected) \S+ @ L(\d+)', l)
        if m:
            rows.add(int(m.group(1)))
    here = {i + 1 for i, l in enumerate(lines) if '<- here' in l}
    if not rows:
        print('ok-no-rows', path)
    elif not here:
        print('no-marker', path)
    elif rows != here:
        print('MISMATCH', path, 'rows', sorted(rows), 'here', sorted(here))
        bad += 1
    else:
        print('ok', path)
sys.exit(1 if bad else 0)
