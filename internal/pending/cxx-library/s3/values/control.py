"""negative control: the front end step must report a value changed by one."""
import sys, subprocess, re
import compare as c
src = open('cmp/fe-s16-gxx16-O0-0.cpp').read().split('\n')
head = [l for l in src if not l.startswith('static_assert(')]
a = [l for l in src if l.startswith('static_assert(')]
pick = a[:3] + [l for l in a if l.startswith('static_assert(sizeof(std::string)')][:1] + a[900:902]
def bump(l):
    return re.sub(r'== (-?\d+)(LL)?, "R', lambda m: f'== {int(m.group(1)) + 1}{m.group(2) or ""}, "R', l)
open('cmp/control.cpp', 'w').write('\n'.join(head + [bump(l) for l in pick]) + '\n')
p = subprocess.run([c.FE] + c.fe_words('libstdc++') + ['--no_code_gen', 'control.cpp'], capture_output=True, text=True, env=c.FE_ENV, cwd='cmp')
print('mutated', len(pick), 'reported', len(re.findall(r'static assertion failed', p.stdout + p.stderr)))
