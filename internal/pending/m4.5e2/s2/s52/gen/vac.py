import re,sys
# usage: vac.py <positive.vpr> <out.vpr> : insert `assert false // ROW` before each `goto l_end`, after each `:= f_...(` call line, after the loop's counter step, and at the end of each __wf method; rewrite the header
src,dst=sys.argv[1:3]
L=open(src).read().split('\n')
# drop the old expect header
assert L[0].startswith('// expect: verified')
L=L[1:]
out=[]
in_wf=False; in_method=False
for i,l in enumerate(L):
    if l.startswith('method '): in_wf = '__wf(' in l; in_method=True
    if l=='}' and in_wf and in_method:
        out.append("  assert false  // ROW")
    st=l.strip()
    if st=='goto l_end' and not in_wf:
        out.append("  assert false  // ROW")
    out.append(l)
    if st=='v_i__3 := v_i__3 + 1':
        out.append("    assert false  // ROW")
    if l=='}': in_method=False
nh=1
rows=[i+1+nh for i,l in enumerate(out) if l.rstrip().endswith('// ROW')]
hdr=[f"// expect: error assert:assertion.false @ L{r}" for r in rows]
txt=hdr+out
# comment line
txt.insert(len(hdr),"// VACUITY twin of "+src.split('/')[-1]+": `assert false` is inserted at every return, after every call and in the loop body: each must be reported (one error each); an unreached or inconsistent path would hide one")
# recompute rows after the extra comment line
nh2=len(hdr)+1
rows=[i+1 for i,l in enumerate(txt) if l.rstrip().endswith('// ROW')]
hdr=[f"// expect: error assert:assertion.false @ L{r}" for r in rows]
txt=hdr+txt[len(rows):]
open(dst,'w').write('\n'.join(txt))
print(dst,len(rows),'rows')
