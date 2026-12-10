#!/usr/bin/env python3
"""Expand `define` macros of a .vsrc file into plain Viper (the emitted style has none).
Expression macro:  define NAME(a, b) <expr on one line>
Statement macro:   define NAME(a, b) {      (lines)      }   (closing brace alone, column 0); a call stands alone on a line.
`include FILE` lines are replaced by the (unexpanded) text of FILE first."""
import re, sys, os

def split_args(s):
    args, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{': depth += 1
        if ch in ')]}': depth -= 1
        if ch == ',' and depth == 0:
            args.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip() != '' or args:
        args.append(cur.strip())
    return args

def load(path, seen=()):
    out = []
    base = os.path.dirname(path)
    for line in open(path).read().split('\n'):
        m = re.match(r'^include (\S+)$', line)
        if m:
            out += load(os.path.join(base, m.group(1)))
        else:
            out.append(line)
    return out

def main(src, dst):
    lines = load(src)
    exprs, stmts, body = {}, {}, []
    i = 0
    while i < len(lines):
        l = lines[i]
        m = re.match(r'^define (\w+)\(([^)]*)\) \{$', l)
        if m:
            name, params = m.group(1), [p.strip() for p in m.group(2).split(',') if p.strip()]
            blk = []
            i += 1
            while lines[i] != '}':
                blk.append(lines[i]); i += 1
            stmts[name] = (params, blk)
            i += 1
            continue
        m = re.match(r'^define (\w+)\(([^)]*)\) (.*)$', l)
        if m:
            name, params = m.group(1), [p.strip() for p in m.group(2).split(',') if p.strip()]
            exprs[name] = (params, m.group(3))
            i += 1
            continue
        m = re.match(r'^define (\w+) (.*)$', l)
        if m:
            exprs[m.group(1)] = ([], m.group(2))
            i += 1
            continue
        body.append(l)
        i += 1
    def subst(text, name, params, repl):
        # replace every call NAME(args) in text
        out, pos = '', 0
        pat = re.compile(r'(?<![\w$])' + name + r'(\(|(?![\w(]))')
        while True:
            m = pat.search(text, pos)
            if not m:
                out += text[pos:]
                break
            out += text[pos:m.start()]
            if m.group(1) == '(':
                j, depth = m.end(), 1
                while depth:
                    if text[j] == '(': depth += 1
                    elif text[j] == ')': depth -= 1
                    j += 1
                args = split_args(text[m.end():j-1])
                if len(args) != len(params):
                    raise SystemExit("macro %s: %d args, wants %d: %s" % (name, len(args), len(params), text[m.start():j]))
                r = repl
                for p, a in zip(params, args):
                    r = re.sub(r'(?<![\w$])' + re.escape(p) + r'(?![\w$])', lambda _m, a=a: a, r)
                out += r
                pos = j
            else:
                out += repl
                pos = m.end()
        return out
    def expand_line(l):
        for _ in range(50):
            changed = False
            for name, (params, e) in exprs.items():
                n = subst(l, name, params, e)
                if n != l:
                    l, changed = n, True
            if not changed:
                break
        return l
    res = []
    def emit(l, depth=0):
        m = re.match(r'^(\s*)(\w+)\((.*)\)\s*$', l)
        if m and m.group(2) in stmts:
            ind, name = m.group(1), m.group(2)
            params, blk = stmts[name]
            args = split_args(m.group(3))
            if len(args) != len(params):
                raise SystemExit("stmt macro %s: wrong args: %s" % (name, l))
            for b in blk:
                r = b
                for p, a in zip(params, args):
                    r = re.sub(r'(?<![\w$])' + re.escape(p) + r'(?![\w$])', lambda _m, a=a: a, r)
                emit(ind + r, depth + 1)
            return
        res.append(expand_line(l))
    for l in body:
        emit(l)
    open(dst, 'w').write('\n'.join(res))

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
