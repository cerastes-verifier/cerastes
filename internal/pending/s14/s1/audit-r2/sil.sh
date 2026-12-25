#!/usr/bin/env bash
# sil.sh <file.vpr> <map>: a direct Silicon run, then its errors through the map: category @ line
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1
. $S/k2-wt/build/env.sh
f=$(readlink -f "$1"); d=$S/audit-r2/run/$(basename "$f").d; mkdir -p "$d"; cd "$d" || exit 9
$S/tools/memrun timeout -k 5 300 "$CERASTES_JAVA" -Xss128m -jar "$SILICON_JAR" --z3Exe "$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 --exhaleMode=2 "$f" > out.txt 2>&1
python3 - "$f" "$2" out.txt <<'P'
import sys,re
f,m,o=sys.argv[1:]
M={}
for l in open(m):
    p=l.rstrip('\n').split('\t')
    if len(p)>=5: M.setdefault(p[0],[]).append(p)
t=open(o).read(); res=[]
for x in re.finditer(r'\[\d+\] (.*?)\(([^()@]*\.vpr)?@(\d+)\.\d+',t):
    ln=x.group(3); e=M.get(ln,[])
    res.append((e[0][2]+' @ L'+e[0][4]) if e else 'vpr '+ln+': '+x.group(1)[:80])
if not res and 'successful' not in t and 'No errors' not in t: res=['?? '+t[-300:]]
print('   %-52s %s'%(f.split('/')[-1], ', '.join(sorted(set(res))) or 'VERIFIED'))
P
