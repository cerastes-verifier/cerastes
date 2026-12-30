#!/usr/bin/env python3
"""Runs every spoil/vpr/*.vpr with the mutation run's tool and cache, 4 at once; writes spoil/runs.json.  In the container: /lane/spoil/."""
import concurrent.futures
import dataclasses
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
LANE = HERE.parent
sys.path.insert(0, str(LANE / 'tree' / 'scripts'))
sys.path.insert(1, str(LANE))
import run as lane  # noqa: E402

lane.GATE.limit = 4
env = lane.vm.silicon_env()
lane.rt.install_stop_handlers()


def one(p):
    # the quantified spoil of a range is slow on a loaded machine
    r = lane.cached_run(p, env, 900 if p.stem.startswith('u05-slot') else 300)
    return p.stem, {'verified': r.verified, 'problem': r.problem, 'wall': r.wall, 'errors': [dataclasses.asdict(e) for e in r.errors]}


with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
    out = dict(pool.map(one, sorted((HERE / 'vpr').glob('*.vpr'))))
(HERE / 'runs.json').write_text(json.dumps(out))
print(f'{len(out)} runs done')
