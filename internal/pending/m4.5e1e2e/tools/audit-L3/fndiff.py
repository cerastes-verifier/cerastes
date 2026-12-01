# usage: python3 -B fndiff.py <old lint_viper.py> <new lint_viper.py>: functions whose body differs (ast), new/removed functions, module-level assignments that differ, and the call sites of new names
import ast, sys, re
old_p, new_p = sys.argv[1], sys.argv[2]
def table(p):
    src = open(p).read()
    tree = ast.parse(src)
    fns, mods = {}, {}
    def walk(node, prefix=""):
        for n in node.body:
            if isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef)):
                name = prefix + n.name
                # body with nested function bodies included; docstring excluded from the comparison key 'code', kept in 'full'
                body = n.body
                doc = ast.get_docstring(n)
                nodoc = body[1:] if doc is not None else body
                fns[name] = (ast.dump(ast.Module(body=nodoc, type_ignores=[])), ast.dump(n.args), n.lineno, n.end_lineno, doc)
                walk(n, name + ".")
            elif isinstance(n, ast.ClassDef):
                walk(n, prefix + n.name + ".")
            elif prefix == "" and isinstance(n, (ast.Assign, ast.AnnAssign)):
                tg = n.targets if isinstance(n, ast.Assign) else [n.target]
                for t in tg:
                    if isinstance(t, ast.Name):
                        mods[t.id] = (ast.dump(n.value) if n.value is not None else None, n.lineno)
    walk(tree)
    return src, fns, mods
osrc, ofn, omod = table(old_p)
nsrc, nfn, nmod = table(new_p)
print("== functions with a changed body or signature")
for name in sorted(nfn, key=lambda x: nfn[x][2]):
    if name in ofn:
        cb = ofn[name][0] != nfn[name][0]; ca = ofn[name][1] != nfn[name][1]; cd = ofn[name][4] != nfn[name][4]
        if cb or ca:
            print(f"CHANGED {name}  new {nfn[name][2]}-{nfn[name][3]}  old {ofn[name][2]}-{ofn[name][3]}  body={cb} args={ca} doc={cd}")
        elif cd:
            print(f"DOCONLY {name}  new {nfn[name][2]}")
print("== new functions")
newnames = []
for name in sorted(nfn, key=lambda x: nfn[x][2]):
    if name not in ofn:
        print(f"NEW {name}  {nfn[name][2]}-{nfn[name][3]}")
        newnames.append(name.split(".")[-1])
print("== removed functions")
for name in ofn:
    if name not in nfn:
        print(f"REMOVED {name} old {ofn[name][2]}")
print("== module-level assignments new or changed")
for name in sorted(nmod, key=lambda x: nmod[x][1]):
    if name not in omod:
        print(f"NEWVAR {name} {nmod[name][1]}"); newnames.append(name)
    elif omod[name][0] != nmod[name][0]:
        print(f"CHGVAR {name} new {nmod[name][1]} old {omod[name][1]}")
for name in omod:
    if name not in nmod:
        print(f"DELVAR {name} old {omod[name][1]}")
print("== uses of new names (line: enclosing function)")
lines = nsrc.split("\n")
spans = sorted(((v[2], v[3], k) for k, v in nfn.items()))
def encl(ln):
    best = "<module>"
    for a, b, k in spans:
        if a <= ln <= b:
            best = k
    return best
for name in newnames:
    for i, l in enumerate(lines, 1):
        if re.search(rf"(?<![\w.]){re.escape(name)}\b", l) and not re.match(rf"\s*def {re.escape(name)}\b", l):
            print(f"USE {name} {i} in {encl(i)}")
