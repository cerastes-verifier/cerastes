"""close.py: writes internal/handoff.md and internal/status.md's new entry from the drafts and close.json (check, checklong, mach_h, mach_s)."""
import json
W='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/'; S=W+'build/m4.7/s5/'
v=json.load(open(S+'close.json'))
h=open(S+'handoff-new2.md').read().replace('@@CHECK@@',v['check_h']).replace('@@MACH@@',v['mach_h'])
d=open(S+'status-draft2.md').read().replace('@@CHECKLONG@@',v['check_s']).replace('@@CHECK@@',v['check_t']).replace('@@MACH@@',v['mach_s'])
assert '@@' not in h and '@@' not in d
open(W+'internal/handoff.md','w').write(h.rstrip()+'\n')
p=W+'internal/status.md'; s=open(p).read(); m='## M4.7, session 5 (2026-12-23)'
if m in s:
    i=s.index(m); j=s.index('\n## ',i+5)+1; s=s[:i]+s[j:]
i=s.index('\n## ')+1; s=s[:i]+d.rstrip()+'\n\n'+s[i:]; open(p,'w').write(s)
print(len(h.splitlines()), len(d.splitlines()))
