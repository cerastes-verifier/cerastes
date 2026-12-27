#!/usr/bin/env python3
"""postcheck.py TSV: rechecks tv2.py's TXT lines that need more than the run had: NOTEXT integers (the value must be a
literal token somewhere in libc++ or in the file), and BAD-notliteral on lines with characters outside ASCII (the columns
count characters, not bytes)."""
import collections, glob, re, sys
sys.path.insert(0, __file__.rsplit('/', 1)[0])
import tv2

W = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/'
LIB = '/usr/lib/llvm-21/include/c++/v1'
TOK = re.compile(r"(?<![\w.'])(0[xX][0-9a-fA-F']+|0[bB][01']+|[0-9][0-9']*)([uUlLzZ]*)(?![\w.])")


def literals(path, cache={}):
    if path not in cache:
        vals = set()
        try:
            for m in TOK.finditer(open(path, errors='replace').read()):
                try:
                    lv = tv2.lit_value(m.group(1))
                except ValueError:
                    continue
                if lv:
                    vals.add(lv[1])
        except (OSError, IsADirectoryError):
            pass
        cache[path] = vals
    return cache[path]


libvals = set()
for p in glob.glob(LIB + '/**/*', recursive=True):
    libvals |= literals(p)
vals = collections.Counter()
bad = []
for line in open(sys.argv[1], errors='replace'):
    f = line.rstrip('\n').split('\t')
    if f[0] != 'TXT':
        continue
    path, verdict, ck, val = f[1], f[3], f[5], f[7]
    if verdict == 'NOTEXT' and ck == 'ck_integer':
        v = tv2.num(val)
        where = 'file' if v in literals(path) else ('libc++' if v in libvals else 'NOWHERE')
        vals[(val, where)] += 1
    if verdict.startswith('BAD-notliteral'):
        w = f[9].split(':')
        if len(w) >= 3:
            src = open(path, errors='replace').read().split('\n') if w[0] == path.rsplit('/', 1)[1] else []
            ln, col = int(w[1]), int(w[2])
            ch = src[ln - 1].encode()[col - 1:] if src else b''
            bad.append((path.replace(W, ''), ln, col, val, ch[:12].decode(errors='replace')))
print('NOTEXT integers by (value, where the literal is found):')
for k, n in sorted(vals.items(), key=lambda kv: str(kv[0])):
    print('  ', k, n)
print('BAD-notliteral at a byte column:', len(bad))
for b in sorted(set(bad))[:30]:
    print('  ', b)
