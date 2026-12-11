import sys, os, shutil, subprocess
base = "build/m4.5f3/s2/lint-owner3/mutroot11"
shutil.rmtree(base, ignore_errors=True)
os.makedirs(base)
root = base + "/scripts"
shutil.copytree("scripts", root, ignore=shutil.ignore_patterns("__pycache__"))
for d in ("internal", "tests", "doc", "build_x"):
    if os.path.exists(d):
        os.symlink(os.path.abspath(d), base + "/" + d)
orig = open(f"{root}/lint_viper.py").read()
CLASSES = ["FramingRowCountTests", "ValueClauseLengthTests", "SequenceGetterValueShapeTests", "SequenceApplicationShapeTests", "SequenceValueClauseTests", "SeqGetterTests", "EmittedSequenceGetterTests"]
def run():
    return subprocess.run([sys.executable, os.path.abspath(f"{root}/test_lint_viper.py"), *CLASSES], capture_output=True, text=True, cwd=os.path.abspath(base))
r0 = run()
print("BASELINE", r0.returncode, r0.stderr.strip().split("\n")[-1][:80], flush=True)
muts = [
 ('w: guard copy never skipped', '''                if not guard_copy:
                    contract_guards''', '''                if True:
                    contract_guards'''),
 ('w: any text is a guard copy', '''guard_copy = norm_viper(rest[gm.end():].lstrip()[:x_end - x_start]) == norm_viper(code[x_start:x_end])''', '''guard_copy = True'''),
 ('w: sq_in prefix any', '''if code[:(x_start if under_old else o + 1)].rstrip().endswith("sq_in("):''', '''if True:'''),
 ('w: old start ignored', '''x_start = om.start() if om is not None else o + 1''', '''x_start = o + 1'''),
 ('w: callee any name', '''(?P<pf>pf_[\\w$']*)\\s*\\(", rest)''', '''(?P<pf>[\\w$']*)\\s*\\(", rest)'''),
 ('w: all skipped', '''                if not guard_copy:
                    contract_guards''', '''                if False:
                    contract_guards'''),
 ('v: other operand any', '''if other[0] != "int" or other[1].startswith("-"):''', '''if other[1].startswith("-"):'''),
 ('v: negative ok', '''if other[0] != "int" or other[1].startswith("-"):''', '''if other[0] != "int":'''),
 ('v: no rule', '''    if any(o[0] == "len" for o in (cl[0], cl[2])):''', '''    if False:'''),
 ('g: take positions both', '''"sq_take": ("sq_empty()", (0,), 2)''', '''"sq_take": ("sq_empty()", (0, 1), 2)'''),
 ('g: drop positions both', '''"sq_drop": ("sq_empty()", (0,), 2)''', '''"sq_drop": ("sq_empty()", (0, 1), 2)'''),
 ('g: at positions both', '''"sq_at": ("sq_empty()", (0,), 2)''', '''"sq_at": ("sq_empty()", (0, 1), 2)'''),
 ('g: cat first only', '''"sq_cat": ("sq_empty()", (0, 1), 2)''', '''"sq_cat": ("sq_empty()", (0,), 2)'''),
 ('g: cat second only', '''"sq_cat": ("sq_empty()", (0, 1), 2)''', '''"sq_cat": ("sq_empty()", (1,), 2)'''),
 ('g: one count', '''"sq_one": ("0", (0,), 1)''', '''"sq_one": ("0", (0,), 2)'''),
 ('g: c_div first only', '''"c_div": ("0", (0, 1), 2)''', '''"c_div": ("0", (0,), 2)'''),
 ('g: c_div second only', '''"c_div": ("0", (0, 1), 2)''', '''"c_div": ("0", (1,), 2)'''),
 ('g: c_rem dropped', '''"c_rem": ("0", (0, 1), 2), ''', ''''''),
 ('g: default any', '''ok = default == kind and at in positions''', '''ok = at in positions'''),
 ('g: position any', '''ok = default == kind and at in positions and''', '''ok = default == kind and'''),
 ('g: tail always last', '''{'[)]' if at == count - 1 else '[,]'}''', '''{'[)]'}'''),
 ('g: tail always comma', '''{'[)]' if at == count - 1 else '[,]'}''', '''{'[,]'}'''),
 ('g: tail either', '''{'[)]' if at == count - 1 else '[,]'}''', '''{'[,)]'}'''),
 ('g: comma head dropped', '''elif (head.rstrip().endswith("(") or head.rstrip().endswith(",")) and call in _UNIT_CALLS:''', '''elif head.rstrip().endswith("(") and call in _UNIT_CALLS:'''),
 ('g: call any', '''and call in _UNIT_CALLS:''', '''and True:'''),
 ('g: integer ops +', '''for op in ("+", "-", "*"):''', '''for op in ("-", "*"):'''),
 ('g: integer ops -', '''for op in ("+", "-", "*"):''', '''for op in ("+", "*"):'''),
 ('g: integer ops *', '''for op in ("+", "-", "*"):''', '''for op in ("+", "-"):'''),
 ('g: integer ops /', '''for op in ("+", "-", "*"):''', '''for op in ("+", "-", "*", "/"):'''),
 ('g: c_ ops', '''m = re.match(r"^(c_div|c_rem|c_udiv|c_urem)\\(", t)''', '''m = re.match(r"^(c_[a-z]+)\\(", t)'''),
 ('g: c_ arity', '''return len(args) == 2 and integer(args[0]) and integer(args[1])''', '''return integer(args[0])'''),
 ('g: bool or', '''for op in ("||", "&&"):''', '''for op in ("&&",):'''),
 ('g: bool and', '''for op in ("||", "&&"):''', '''for op in ("||",):'''),
 ('g: bool not', '''        if t.startswith("!"):
            return boolean(t[1:])''', ''''''),
 ('g: cmp ops any', '''return sp is not None and sp[1] in ops and integer(sp[0]) and integer(sp[2])''', '''return sp is not None and integer(sp[0]) and integer(sp[2])'''),
 ('g: cmp operands any', '''return sp is not None and sp[1] in ops and integer(sp[0]) and integer(sp[2])''', '''return sp is not None and sp[1] in ops and integer(sp[0])'''),
 ('g: bool leaf kind', '''return leaf.fullmatch(n) is not None and n.endswith(".v_bool") == boolean''', '''return leaf.fullmatch(n) is not None'''),
 ('g: unit default kind', '''return leaf.fullmatch(lf) is not None and lf.endswith(".v_bool") == boolean and norm_viper(rest[1]) == ("false" if boolean else "0")''', '''return leaf.fullmatch(lf) is not None and lf.endswith(".v_bool") == boolean'''),
 ('g: unit guard', '''or norm_viper(_strip_wrap(parts[0].strip())) != f"{x}!=null":
            return False
        lf =''', '''or False:
            return False
        lf ='''),
 ('g: scalar pointee', '''(?:loc\\(member\\({re.escape(x)},{_NAT}\\),0\\)|{re.escape(x)})\\.v_\\w+''', '''loc\\(member\\({re.escape(x)},{_NAT}\\),0\\)\\.v_\\w+'''),
 ('g: cond when not nullable guards', '''c_ok = (nullable and norm_viper(_strip_wrap(parts[0].strip())) in guards) or boolean(parts[0])''', '''c_ok = norm_viper(_strip_wrap(parts[0].strip())) in guards or boolean(parts[0])'''),
 ('g: cond any', '''c_ok = (nullable and norm_viper(_strip_wrap(parts[0].strip())) in guards) or boolean(parts[0])''', '''c_ok = True'''),
 ('g: int ternary cond any', '''return len(rest) == 2 and ((nullable and norm_viper(_strip_wrap(parts[0].strip())) in guards) or boolean(parts[0])) and integer(rest[0]) and integer(rest[1])''', '''return len(rest) == 2 and integer(rest[0]) and integer(rest[1])'''),
 ('g: int ternary else', '''and integer(rest[0]) and integer(rest[1])''', '''and integer(rest[0])'''),
 ('g: sq_one arg', '''return len(args) == 1 and integer(args[0])''', '''return len(args) == 1'''),
 ('g: value ternary non-nullable', '''            if nullable and len(rest) == 2 and norm_viper(_strip_wrap(parts[0].strip())) == f"{x}!=null" and re.fullmatch''', '''            if len(rest) == 2 and norm_viper(_strip_wrap(parts[0].strip())) == f"{x}!=null" and re.fullmatch'''),
]
for name, old, new in muts:
    if orig.count(old) != 1:
        print("SKIP (pattern count %d): %s" % (orig.count(old), name), flush=True)
        continue
    open(f"{root}/lint_viper.py", "w").write(orig.replace(old, new))
    r = run()
    tail = (r.stderr.strip().split("\n") or [""])[-1]
    print(("KILLED   " if r.returncode else "SURVIVED ") + name + "   " + tail[:60], flush=True)
open(f"{root}/lint_viper.py", "w").write(orig)
