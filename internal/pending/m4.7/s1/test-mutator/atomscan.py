#!/usr/bin/env python3
# (1) contracts that hold an owns/reads atom over a `*x` BESIDE a predicate instance;
# (2) calls that pass `&...` to a function whose requires holds an instance.
import os, re
here = os.path.dirname(os.path.abspath(__file__))
exec(open(os.path.join(here, 'instscan.py')).read().split("for d in DIRS:")[0])
HDR = re.compile(r'\b([A-Za-z_]\w*)\s*\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*((?:CERASTES_\w+\s*\((?:[^()]|\((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*\))*\)\s*|\[\[[^\]]*(?:\][^\]]+)*\]\]\s*)+)')
for d in DIRS:
    for base, _, names in os.walk(d):
        for n in sorted(names):
            if not n.endswith(('.c', '.cpp', '.h')):
                continue
            p = os.path.join(base, n)
            s = strip(open(p, errors='replace').read())
            preds = set(PRED.findall(s))
            if not preds:
                continue
            call = re.compile(r'(?<![\w.>])(' + '|'.join(sorted(map(re.escape, preds), key=len, reverse=True)) + r')\s*\(')
            holders = set()
            for m in HDR.finditer(s):
                name, ann = m.group(1), m.group(3)
                req = ''
                for a in ANNOT.finditer(ann):
                    if re.search(r'(?i)requires|pre', a.group(0)):
                        req += ' && ' + args(ann, a.end())
                ens = ''
                for a in ANNOT.finditer(ann):
                    if re.search(r'(?i)ensures|post', a.group(0)):
                        ens += ' && ' + args(ann, a.end())
                for text, which in ((req, 'requires'), (ens, 'ensures')):
                    if call.search(text):
                        holders.add(name)
                        am = re.search(r'(cerastes_(?:owns|reads|owns_uninit)\w*|cerastes::(?:owns|reads)\w*)\s*\(\s*\*[^)]*\)', text)
                        if am:
                            print(f"{p}\t{line(s, m.start())}\tatom-beside\t{which} {name}: {am.group(0)}")
            for name in holders:
                for m in re.finditer(r'(?<![\w.>])' + re.escape(name) + r'\s*\(', s):
                    a = args(s, m.end())
                    for arg in split(a):
                        if arg.strip().startswith('&') and not arg.strip().startswith('&&'):
                            print(f"{p}\t{line(s, m.start())}\tamp-arg\t{name}({' '.join(a.split())})")
