#!/usr/bin/env python3
"""(header, qualified name) of every name the library's module export list gives (libstdc++ bits/std.cc,
libc++ std/*.inc); a name is taken from its using-declaration in the list."""
import re, sys, glob, os

def scan(text, header, out):
    stack = []          # namespace names, '' for the brace of anything else
    pending = None
    for raw in text.splitlines():
        h = re.match(r'\s*//\s*(?:[\d.]+\s+)?<([\w.]+)>', raw)
        if h:
            header = h.group(1)
        line = re.sub(r'//.*', '', raw)
        if line.lstrip().startswith('#'):
            continue
        for tok in re.finditer(r'(?:inline\s+)?namespace\s+([\w:]+)|\{|\}|using\s+(?!namespace\b)(::)?([\w:]+)\s*;', line):
            t = tok.group(0)
            if tok.group(1):
                pending = (tok.group(1), t.startswith('inline'))
            elif t == '{':
                stack.append(pending if pending else ('', False))
                pending = None
            elif t == '}':
                if stack:
                    stack.pop()
            else:
                target = tok.group(3)
                ns = '::'.join(n for n, inl in stack if n and not inl)
                name = target.split('::')[-1]
                if ns:
                    out.append((header, ns + '::' + name, target))

def main(lib):
    out = []
    if lib == 'libcxx':
        for f in sorted(glob.glob('/usr/lib/llvm-21/share/libc++/v1/std/*.inc')):
            scan(open(f).read(), os.path.basename(f)[:-4], out)
    else:
        scan(open(f'/usr/include/c++/{lib[1:]}/bits/std.cc').read(), 'bits/stdc++.h', out)
    seen, res = set(), []
    for h, q, t in out:
        if (h, q) not in seen:
            seen.add((h, q))
            res.append((h, q, t))
    return res

if __name__ == '__main__':
    for lib in ('s16', 's15', 'libcxx'):
        r = main(lib)
        print(lib, len(r), len({q for _, q, _ in r}), r[:3])
        print({h for h, _, _ in r} if lib == 's16' else '')
