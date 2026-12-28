"""table.py LOG...: for each part log (with its .start, .exit and .commit beside it) one row: machine by directory, times,
harness results, VIR results, the last check.sh line, time limits; then the sums."""
import re
import sys
from pathlib import Path

total = {'passed': 0, 'failed': 0, 'skipped': 0, 'vir': 0, 'files': 0}
skips = []
for name in sys.argv[1:]:
    log = Path(name)
    text = log.read_text(encoding='utf-8', errors='replace')
    start = log.with_suffix('.start').read_text().strip()
    status, end = log.with_suffix('.exit').read_text().split()
    commit = log.with_suffix('.commit').read_text().strip()[:10]
    results = [tuple(map(int, m)) for m in re.findall(r'^(\d+) passed, (\d+) failed, (\d+) skipped', text, re.M)]
    files = re.search(r'^check_parts\.py: \S+: (\d+) of \d+ test files', text, re.M)
    vir_share = re.search(r'^check_parts\.py: \S+: (\d+) of \d+ VIR cases', text, re.M)
    harness = results[0] if results and files else (0, 0, 0)
    vir = results[1] if vir_share and len(results) > 1 else (0, 0, 0)
    last = [line for line in text.splitlines() if line.startswith('check.sh: ')]
    limits = re.findall(r'^check\.sh: .*time limit.*$', text, re.M)
    total['passed'] += harness[0]
    total['failed'] += harness[1] + vir[1]
    total['skipped'] += harness[2] + vir[2]
    total['vir'] += vir[0]
    total['files'] += int(files.group(1)) if files else 0
    skips += [line for line in text.splitlines() if line.startswith('SKIP  tests/') and files]
    print(f'{log.stem:13} {commit} {start[11:19]} {end[11:19]} exit {status} harness {harness} vir {vir} '
          f'files {files.group(1) if files else "-"} limits {len(limits)}')
    print(f'    {last[-1] if last else "NO check.sh LINE"}')
print('sums', total)
print('skipped:')
for line in skips:
    print('   ', line[6:])
