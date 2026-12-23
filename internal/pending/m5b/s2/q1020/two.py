#!/usr/bin/env python3
"""Spike for question 1020: are the two readings of a program the same tokens?
usage: two.py [-v] files...   (env from build/env.sh)"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
W = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b'
INC = W + '/build/m5b/s2/orch/inc'
E = os.environ
TOK = re.compile(r'''
  (?P<ws>\s+)
 |(?P<raw>(?:u8|u|U|L)?R"(?P<d>[^()\\\s]{0,16})\(.*?\)(?P=d)")
 |(?P<str>(?:u8|u|U|L)?"(?:[^"\\\n]|\\.)*")
 |(?P<num>\.?[0-9](?:[eEpP][+-]|'[0-9A-Za-z_]|[0-9A-Za-z_.])*)
 |(?P<chr>(?:u8|u|U|L)?'(?:[^'\\\n]|\\.)*')
 |(?P<id>[A-Za-z_$\x80-\U0010ffff][A-Za-z0-9_$\x80-\U0010ffff]*)
 |(?P<p>\[\[|\]\]|%:%:|\.\.\.|->\*|<=>|<<=|>>=|::|\+\+|--|->|\.\*|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\#\#|.)
''', re.X | re.S)

def tokens(text, cxx):
    out, line, name = [], 0, ''
    # line markers and pragmas are whole lines
    for ln in re.split(r'(?m)^', text) if False else [text]:
        pass
    pos = 0
    n = len(text)
    bol = True
    while pos < n:
        if bol:
            m = re.compile(r'[ \t]*#[^\n]*\n?').match(text, pos)
            if m:
                s = m.group(0).strip()
                k = re.match(r'#\s*(?:line\s+)?(\d+)(?:\s+"([^"]*)")?', s)
                if k:
                    line = int(k.group(1)) - 1
                    if k.group(2) is not None: name = k.group(2)
                else:
                    out.append((s, name, line))
                pos = m.end(); line += 1; bol = True
                continue
        m = TOK.match(text, pos)
        s = m.group(0)
        if m.lastgroup != 'ws' and not m.group('ws'):
            out.append((s, name, line)); bol = False
        else:
            if '\n' in s:
                # stop at the first newline so that a directive line is seen
                i = s.index('\n') + 1
                line += 1; pos += i; bol = True
                continue
        line += s.count('\n')
        pos = m.end()
    return out

OPEN = {'(': ')', '[': ']', '{': '}', '[[': ']]'}
def group_end(t, i):
    """index after the group that opens at t[i]"""
    st = []
    while i < len(t):
        s = t[i][0]
        if s in OPEN: st.append(OPEN[s])
        elif s in (')', ']', '}', ']]'):
            if s == ']]' and st and st[-1] == ']':     # a[b[1]]
                if len(st) < 2 or st[-2] != ']': return None
                st.pop(); st.pop()
            elif not st or st[-1] != s: return None
            else: st.pop()
            if not st: return i + 1
        i += 1
    return None

def erase(t):
    """what the header's macros give another compiler: drop the cerastes groups, the lemma's tail, unfolding's first operand"""
    out, i = [], 0
    while i < len(t):
        s = t[i][0]
        if s == '[[' and i + 3 < len(t) and t[i+1][0] == 'cerastes' and t[i+2][0] == '::':
            e = group_end(t, i)
            if e is None: return None
            ghost = t[i+3][0] == 'ghost'
            anchor = len(out) >= 5 and [x[0] for x in out[-2:]] == [')', ';'] and out[-3][0] == '"cerastes lemma"'
            i = e
            if ghost and anchor and i < len(t) and t[i][0] == ';': i += 1
            continue
        if s == '(' and i + 1 < len(t) and t[i+1][0] == 'cerastes_unfolding_':
            e = group_end(t, i + 2)
            if e is None or t[e][0] != ',': return None
            out.append(t[i])          # '('  stays; the first operand and the comma go; then (e) )
            # native: (e)   here: ( u(P) , (e) )
            f = group_end(t, e + 1)
            if f is None or t[f][0] != ')': return None
            out.pop()
            inner = erase(t[e+1:f])
            if inner is None: return None
            out += inner
            i = f + 1
            continue
        out.append(t[i]); i += 1
    return out

def run(f, native, cxx, std):
    inc = E['EDG_CLANG_INCL_SCRAPE'] if cxx else E['EDG_CLANG_CINCL_SCRAPE']
    a = [E['CERASTES_FE'], '--clang_version=' + E['EDG_CLANG_VER_SCRAPE']] + ['--sys_include=' + d for d in inc.split(':') if d]
    a += ['--sys_include=' + INC + ('-native' if native else ''), std, '-E', f]
    p = subprocess.run(a, capture_output=True, timeout=120, cwd=os.path.dirname(os.path.abspath(f)))
    return p.returncode, p.stdout.decode('utf-8', 'surrogateescape'), p.stderr.decode('utf-8', 'replace')

def raw_same(t):  # groups written by hand stand in both readings: erase them in both
    return erase(t)

def one(f):
    cxx = f.endswith('.cpp')
    std = '--c++20' if cxx else '--c23'
    r1, o1, e1 = run(f, False, cxx, std); r2, o2, e2 = run(f, True, cxx, std)
    if r1 or r2: return f, 'pp-error', (e1 or e2)[:200]
    a, b = erase(tokens(o1, cxx)), raw_same(tokens(o2, cxx))
    if a is None or b is None: return f, 'unbalanced', ''
    for x, y in zip(a, b):
        if x[0] != y[0]: return f, 'DIFFER', f'{x} against {y}'
    if len(a) != len(b): return f, 'DIFFER', f'length {len(a)} {len(b)}: {(a+b)[min(len(a),len(b))]}'
    return f, 'same', len(a)

if __name__ == '__main__':
    v = '-v' in sys.argv
    fs = [a for a in sys.argv[1:] if a != '-v']
    if fs and fs[0].startswith('@'): fs = open(fs[0][1:]).read().split()
    from collections import Counter
    c = Counter()
    with ThreadPoolExecutor(8) as ex:
        for f, k, d in ex.map(one, fs):
            c[k] += 1
            if v or k != 'same': print(k, f, d)
    print(dict(c))
