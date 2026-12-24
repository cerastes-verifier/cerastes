import re
def kind(t):
    t=t.strip()
    if not t.startswith('assert '): return None
    if '(perm(PL_' in t: return 'held'
    if '!= block_of(' in t: return 'paysep' if t.count('==>')>1 else 'sep'
    m=re.match(r"assert \((.+?) != null\) ==> (.*)$",t); a,b=m.group(1),m.group(2)
    if re.match(r"\(\(.+ != null\) ==> \(perm\(lvloc\(",b): return 'live'
    if '.tok) != write' in b: return 'pay-tok' if b.count('==>') else 'tok'
    if b.count('==>') and re.match(r"\(\(.+ != null\) ==> ",b): return 'pay-other'
    if re.match(r"\(offset_of\(.+\) == 0\)$",b): return 'offset0'
    if 'lvloc(' in b: return 'lvplace'
    if b.startswith('((len(') or b.startswith('(len('): return 'lens'
    if re.match(r"\(!\(\(perm\(",b): return 'cell'
    if re.match(r"\S+\.d_\w+$",b): return 'flag'
    if re.match(r"\(\S+\.d_\w+ ==>",b): return 'range'
    if re.match(r"\(loc\(member\(.*\.d_\w+ ==>",b): return 'range'
    if re.match(r"loc\(member\(.*\.d_\w+$",b): return 'flag'
    if '|| (' in b and ' != loc(' in b: return 'sibling'
    if b.startswith('(('): return 'wf'
    return 'other'
