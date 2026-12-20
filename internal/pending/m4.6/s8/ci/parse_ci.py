import re, sys, collections
pat = re.compile(r'^check \(([^)]*)\)\t[^\t]*\t\S+ ?(.*)$')
cur = {}
fails = collections.defaultdict(list)  # test -> [(job, reasons)]
for line in open(sys.argv[1], errors='replace'):
    m = pat.match(line.rstrip('\n'))
    if not m: continue
    job, text = m.groups()
    if text.startswith('FAIL  '):
        cur[job] = (text[6:], [])
        fails[text[6:]].append((job, cur[job][1]))
    elif text.startswith('      ') and job in cur and cur[job]:
        cur[job][1].append(text.strip())
    else:
        cur[job] = None
want = sys.argv[2] if len(sys.argv) > 2 else ''
for t in sorted(fails):
    if want and want not in t: continue
    print('==', t)
    seen = collections.defaultdict(list)
    for job, rs in fails[t]:
        key = ' || '.join(r[:230] for r in rs[:4])
        seen[key].append(job.replace('check (','').replace(')',''))
    for k, js in seen.items():
        print('   [%s]' % ', '.join(sorted(set(js))))
        print('      ', k)
