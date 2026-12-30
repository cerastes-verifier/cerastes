import sys,re
C=sys.argv[1]
def load(n): return open(C+'/'+n+'.vpr').read().rstrip('\n').split('\n')
def out(n,l): open(C+'/'+n+'.vpr','w').write('\n'.join(l)+'\n')
def merged(lines,M=8):
    res=[]; seen=set()
    for l in lines:
        m=re.match(r'^  ensures forall k: Int :: \{ loc\(member\(loc\(block_of\(r\), k\), (\d)\), 0\) \} \(\(0 <= k\) && \(k < n\)\) ==> (acc\(loc\(member\(loc\(block_of\(r\), k\), \d\), 0\)\.(v_int|d_int)\)|\(!loc\(member\(loc\(block_of\(r\), k\), \d\), 0\)\.d_int\))$',l)
        if m:
            kind=('acc_'+m[3]) if m[3] else 'nd'
            if kind not in seen:
                seen.add(kind)
                body={'acc_v_int':'acc(loc(member(loc(block_of(r), k), m), 0).v_int)','acc_d_int':'acc(loc(member(loc(block_of(r), k), m), 0).d_int)','nd':'(!loc(member(loc(block_of(r), k), m), 0).d_int)'}[kind]
                res.append(f'  ensures forall k: Int, m: Int :: {{ loc(member(loc(block_of(r), k), m), 0) }} ((0 <= k) && (k < n) && (0 <= m) && (m < {M})) ==> {body}')
            continue
        m=re.match(r'^(  (?:assert|exhale) )forall k: Int :: \{ loc\(member\(loc\(block_of\(v_v__0\), k\), (\d)\), 0\) \} \(\(0 <= k\) && \(k < 2\)\) ==> acc\(loc\(member\(loc\(block_of\(v_v__0\), k\), \d\), 0\)\.(v_int|d_int)\)$',l)
        if m:
            if m[2]=='0':
                res.append(f'{m[1]}forall k: Int, m: Int :: {{ loc(member(loc(block_of(v_v__0), k), m), 0) }} ((0 <= k) && (k < 2) && (0 <= m) && (m < {M})) ==> acc(loc(member(loc(block_of(v_v__0), k), m), 0).{m[3]})')
            continue
        res.append(l)
    return res
if __name__=='__main__':
    for a,b in [(x.split(':')) for x in sys.argv[2:]]:
        out(b,merged(load(a)))
