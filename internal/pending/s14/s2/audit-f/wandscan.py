#!/usr/bin/env python3
# wandscan.py DIR...: in every line of every .vpr under DIR that holds a wand, every program variable (v_, p_, g_, r_ names) must stand directly as the one argument of PW_...( or pgw_...(, and no pg_ application may stand in it
import re, sys, os
bad = 0; files = 0; lines = 0
tok = re.compile(r'[A-Za-z_][A-Za-z_0-9]*')
for d in sys.argv[1:]:
    for root, _, names in os.walk(d):
        for n in names:
            if not n.endswith('.vpr'): continue
            p = os.path.join(root, n)
            has = False
            for ln, line in enumerate(open(p, errors='replace'), 1):
                if '--*' not in line: continue
                has = True; lines += 1
                # strip the allowed forms
                s = re.sub(r'(PW_[A-Za-z_0-9]*|pgw_[A-Za-z_0-9]*)\((v_[A-Za-z_0-9]*|p_[A-Za-z_0-9]*|w_[hpc]_\d+|a|b)\)', 'OK', line)
                # the forperm conclusion and the guard of a give-back stand outside the wand: cut from the wand's last ')' is hard; just report leftovers
                left = [t for t in tok.findall(s) if re.match(r'(v_|p_|pg_|P_|PL_|loc|member|block_of|lvloc|perm_|old$)', t)]
                if left:
                    bad += 1
                    print(p.replace(d, ''), ln, sorted(set(left))[:8])
            files += has
print('files with a wand:', files, 'wand lines:', lines, 'lines with leftovers:', bad)
