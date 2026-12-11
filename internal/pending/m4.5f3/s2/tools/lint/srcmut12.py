import sys, os, shutil, subprocess
base = "build/m4.5f3/s2/lint-owner3/mutroot12"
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
 ('w: callee any name', """if gm is not None and PF_NAME_RE.match(gm.group("pf")) is not None:""", """if gm is not None:"""),
 ('g: c_div first only', '''"c_div": ("0", (0, 1), 2)''', '''"c_div": ("0", (0,), 2)'''),
 ('g: tail either', """{'[)]' if at == count - 1 else '[,]'}""", """{'[,)]'}"""),
 ('g: c_ arity', """return reads and len(args) == 2 and integer(args[0]) and integer(args[1])""", """return reads and integer(args[0])"""),
 ('g: arithmetic reads a leaf', """return reads and all(q.strip() and integer(q) for q in ps)""", """return all(q.strip() and integer(q) for q in ps)"""),
 ('g: c_ reads a leaf', """return reads and len(args) == 2""", """return len(args) == 2"""),
 ('g: bool leaf kind', """return leaf.fullmatch(n) is not None and n.endswith(".v_bool") == boolean""", """return leaf.fullmatch(n) is not None"""),
 ('g: unit guard', """or norm_viper(_strip_wrap(parts[0].strip())) != f"{x}!=null":
            return False
        lf =""", """or False:
            return False
        lf ="""),
 ('g: value ternary non-nullable', """            if nullable and len(rest) == 2 and norm_viper(_strip_wrap(parts[0].strip())) == f"{x}!=null" and re.fullmatch""", """            if len(rest) == 2 and norm_viper(_strip_wrap(parts[0].strip())) == f"{x}!=null" and re.fullmatch"""),
 ('g: true literal condition', """        if leaf_value(t, True):
            return True
""", """        if n in ("true", "false") or leaf_value(t, True):
            return True
"""),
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
