#!/usr/bin/env python3
"""LW2 audit: for each method of a .vpr, the lines whose receiver (`_receiver_of_line`) is a witnessed root and that LOAD a pointer (lint42's `loaded_types`; lint39's regex beside it).
usage (lane audit container): python3 build/audit-LW2/grouploads.py <lint scripts dir> <file.vpr>..."""
import sys, re
sys.dont_write_bytecode = True
sys.path.insert(0, sys.argv[1])
import lint_viper as lv
for f in sys.argv[2:]:
    text = open(f).read()
    src = lv.split_source(text); decls = lv.declarations(src)
    gb = lv.witness_global_types(src, decls)
    for d in decls:
        if d.kind != "method":
            continue
        for ln in range(d.line, (d.end_line or d.line) + 1):
            code = src.code[ln - 1]
            if not code.strip():
                continue
            r = lv._receiver_of_line(code)
            t = lv.witness_type_of(src, decls, gb, d.name, r)
            if t is None:
                continue
            new = lv.loaded_types(code)
            old = set(re.findall(r"\.v_ptr_(struct_[0-9]+_[A-Za-z0-9_]+)", lv._strip_acc_calls(lv.norm_viper(code))))
            if new or old:
                print(f"{f}:{ln}: {d.name} root={r} ({t}) loads42={sorted(new)} loads39={sorted(old)} | {code.strip()[:260]}")
