#!/usr/bin/env python3
"""LW2 audit: over the witnessed .vpr files given, the lines of a witnessed root's group (`_receiver_of_line` is a root with an entry) whose lint39 load set (any `.v_ptr_struct_` outside
`acc(...)`) holds a type that lint42's `loaded_types` does not, split by whether the line uses the pointer as a block root through a wrapper (`member((`/`block_of((`/`member(old(`).
usage (lane audit container): python3 build/audit-LW2/wrapsurvey.py <dir>..."""
import sys, re, os
sys.dont_write_bytecode = True
sys.path.insert(0, "scripts")
import lint_viper as lv
tot = wrapped = 0
for d in sys.argv[1:]:
    for root, _ds, fs in os.walk(d):
        for fn in fs:
            if not fn.endswith(".vpr"):
                continue
            f = os.path.join(root, fn)
            text = open(f).read()
            if "cerastes:struct-types" not in text:
                continue
            src = lv.split_source(text); decls = lv.declarations(src); gb = lv.witness_global_types(src, decls)
            for dd in decls:
                if dd.kind != "method":
                    continue
                for ln in range(dd.line, (dd.end_line or dd.line) + 1):
                    code = src.code[ln - 1]
                    if ".v_ptr_struct_" not in code:
                        continue
                    r = lv._receiver_of_line(code)
                    if lv.witness_type_of(src, decls, gb, dd.name, r) is None:
                        continue
                    norm = lv._strip_acc_calls(lv.norm_viper(code))
                    old = set(re.findall(r"\.v_ptr_(struct_[0-9]+_[A-Za-z0-9_]+)", norm))
                    lost = old - lv.loaded_types(code)
                    if not lost:
                        continue
                    tot += 1
                    if re.search(r"(?:member|block_of)\((?:\(|old\()", norm):
                        wrapped += 1
                        print(f"WRAPPED {f}:{ln}: {dd.name} root={r} lost={sorted(lost)} | {code.strip()[:220]}")
print(f"lines in witnessed groups whose lint39 load set is larger than lint42's: {tot}; of them with a wrapped block root: {wrapped}")
