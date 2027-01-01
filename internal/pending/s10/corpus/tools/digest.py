# Reads Safe C hole programs as text and prints a compressed view of each, for indexing by hand.
import sys, os, re, json
H = sys.argv[1]
OUT = sys.argv[2]
QUAL = re.compile(r'\b(_Owned|_Nullable|_Nonnull|__single|__bidi_indexable|__indexable|__unsafe_indexable|_Static|_Exclusive|_Noescape|__noescape|_View|N(?=\s*[\*\)]))\b\s*')
def feats(s):
    f = []
    if re.search(r'pthread|_Thread_local|thrd_|mtx_|__thread\b|dispatch_|\bfork\s*\(|_Shared\b|_Guarded|signal\s*\(|longjmp', s): f.append('thr')
    if re.search(r'_Atomic|stdatomic|atomic_', s): f.append('atom')
    if re.search(r'\b(float|double)\b|_Float|__float|math\.h|complex\.h', s): f.append('flt')
    if re.search(r'\bunion\b', s): f.append('uni')
    if re.search(r'\b(v?[fs]?n?printf|v?[fs]?scanf|wprintf|swprintf|va_start|va_list|va_arg|open|fcntl|ioctl|syslog|execl[pe]?|err|warn)\s*\(|\.\.\.\)', s): f.append('var')
    return f
rows = []
for dp, dn, fn in os.walk(H):
    dn.sort()
    for n in sorted(fn):
        if not n.endswith('.c'):
            continue
        p = os.path.join(dp, n)
        s = open(p, errors='replace').read()
        rel = os.path.relpath(p, H)
        ft = feats(re.sub(r'/\*.*?\*/|//[^\n]*', '', s, flags=re.S))
        com = ' '.join(re.findall(r'/\*(.*?)\*/|//(.*)', s, re.S) and [(''.join(x)).strip() for x in re.findall(r'/\*(.*?)\*/|//([^\n]*)', s, re.S)][:2])
        body = re.sub(r'/\*.*?\*/|//[^\n]*', '', s, flags=re.S)
        body = '\n'.join(l for l in body.split('\n') if l.strip() and not l.lstrip().startswith(('#include', '#define N ')))
        body = QUAL.sub('', body)
        body = re.sub(r'\s+', ' ', body).strip()
        rows.append((rel, ft, re.sub(r'\s+', ' ', com).strip(), body))
json.dump(rows, open(OUT, 'w'))
from collections import Counter
el = [r for r in rows if not r[1]]
print(len(rows), 'eligible', len(el), 'bytes', sum(len(r[3]) + len(r[2]) for r in el))
print(Counter(t for r in rows for t in r[1]))
print(Counter(os.path.dirname(r[0]).split('/')[0] for r in el))
