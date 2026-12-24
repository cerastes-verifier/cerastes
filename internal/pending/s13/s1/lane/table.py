"""(kind, level, where) -> the tests whose single drop of a failing nested row changes the result, and those where it does not (shadowed)."""
import json,re,collections,ast
from pathlib import Path
D=Path(__file__).resolve().parent
killed=collections.defaultdict(set); shadow=collections.defaultdict(set)
for l in open(D/'peel.jsonl'):
    r=json.loads(l)
    for s in r['steps']:
        m=re.match(r"single \('([\w-]+)', (\d+), '(\w+)'",s['what'])
        if not m: continue
        key=(m[1],int(m[2]),m[3])
        (killed if s['result']!='same' else shadow)[key].add(r['test'][9:-2]+('' if s['result']!='new' else ' (new internal)'))
for k in sorted(set(killed)|set(shadow)):
    print(k,'KILLED',sorted(killed[k]),'| shadowed',sorted(shadow[k]))
