import sys,re
C=sys.argv[1]
src=open(C+'/w8_writes_only.vpr').read().split('\n')
def out(name,lines): open(C+'/'+name+'.vpr','w').write('\n'.join(lines)+'\n')
idx=next(i for i,l in enumerate(src) if l=='  res := 0')
gt=next(i for i,l in enumerate(src) if l.strip()=='goto l_end')
# wo_noexit: drop the exit block (assert/exhale of the local's permissions), both copies
out('wo_noexit',[l for i,l in enumerate(src) if not (i>idx and (l.strip().startswith('exhale ') or l.strip().startswith('assert forall') or l.strip().startswith('assert perm')) )])
# wo_nowrite: alloc and exit, no writes
out('wo_nowrite',[l for l in src if not re.match(r'\s+t__\d+\.(v_int|d_int) :=|\s+t__\d+ :=|\s+assert !\(\(',l) ])
# wo_noperm: writes without the permission checks before them
out('wo_noperm',[l for l in src if not l.strip().startswith('assert !((perm(')])
# wo_nobounds: without the bounds asserts before the writes
out('wo_nobounds',[l for l in src if not l.strip().startswith('assert !(((offset_of')])
# wo_noafter: exit block's asserts of permission dropped, exhales kept
out('wo_exhaleonly',[l for i,l in enumerate(src) if not (i>idx and (l.strip().startswith('assert forall') or l.strip().startswith('assert perm')))])
# wo_nod: the alloc's d_int==false facts dropped
out('wo_nod',[l for l in src if not ('ensures forall' in l and '(!loc(' in l and '.d_int)' in l)])
# wo_nodfield: the writes' flag stores dropped
out('wo_nodw',[l for l in src if not re.match(r'\s+t__\d+\.d_int :=',l)])
