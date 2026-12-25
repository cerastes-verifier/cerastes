import sys,re,pathlib
A=pathlib.Path(__file__).parent
tag=sys.argv[1]; pre=sys.argv[2]
for f in sorted((A/'out').glob(f'{tag}.{pre}*.rc')):
    t=f.with_suffix('.txt').read_text(); rc=f.read_text().strip()
    ls=[l for l in t.splitlines() if re.search(r'(error|warning|remark)',l) ]
    print(f.name[len(tag)+1:-3], 'rc',rc, '|', ' || '.join(re.sub(r'^.*?line (\d+): ',r'L\1 ',l)[:230] for l in ls[:3]) or t.strip()[:160].replace('\n',' / '))
