import sys, os, shutil, subprocess, re
base = "build/m4.5f3/s1/lint-owner/mutroot2"
shutil.rmtree(base, ignore_errors=True)
os.makedirs(base)
root = base + "/scripts"
shutil.copytree("scripts", root, ignore=shutil.ignore_patterns("__pycache__"))
for d in ("internal", "tests", "doc", "build_x"):
    if os.path.exists(d):
        os.symlink(os.path.abspath(d), base + "/" + d)
orig = open(f"{root}/lint_viper.py").read()
def run():
    return subprocess.run([sys.executable, os.path.abspath(f"{root}/test_lint_viper.py"), "SequenceTests"], capture_output=True, text=True, cwd=os.path.abspath(base))
r0 = run()
print("BASELINE", r0.returncode, r0.stderr.strip().split("\n")[-1][:80], flush=True)
muts=[
 ('wf range: any name', r'''            if name not in seqs:''', r'''            if False:'''),
 ('wf range: no standard', r'''            elif (int(lo), int(hi)) not in VIEW_STANDARD_RANGES:
                add(line, f"`method {d.name}`: the element range''', r'''            elif False:
                add(line, f"`method {d.name}`: the element range'''),
 ('wf range: no own line', r'''                if want not in have:''', r'''                if False:'''),
 ('wf range: ordinary ok', r'''            elif info is None:
                add(line, f"`method {d.name}`: `requires sq_in''', r'''            elif False:
                add(line, f"`method {d.name}`: `requires sq_in'''),
 ('pf_signature formal no Seq', r'''m = re.match(rf"^\s*({IDENT})\s*:\s*(Seq\[Int\]|[A-Za-z]+)\s*$", part)  # record 0074''', r'''m = re.match(rf"^\s*({IDENT})\s*:\s*([A-Za-z]+)\s*$", part)  # record 0074'''),
 ('pf_signature ret no Seq', r'''rm = re.match(r"\s*:\s*(Seq\[Int\]|[A-Za-z]+)", after[end + 1:])''', r'''rm = re.match(r"\s*:\s*([A-Za-z]+)", after[end + 1:])'''),
 ('GHOST ret no Seq', r'''(?P<ret>Int|Bool|Ref|Seq\[Int\])''', r'''(?P<ret>Int|Bool|Ref)'''),
 ('HVA_PARAM no Seq', r'''{IDENT}\s*:\s*(?:Int|Bool|Ref|Seq\[Int\])\s*$")''', r'''{IDENT}\s*:\s*(?:Int|Bool|Ref)\s*$")'''),
 ('hvq may return Seq', r'''elif m and m.group("ret") != "Seq[Int]" and all(''', r'''elif m and all('''),
 ('no echo detection', r'''echo = any(j != k and norm_viper(a[2]) in norm_viper(",".join(b[1])) for j, b in enumerate(outer))''', r'''echo = False'''),
 ('nested of Int allowed', r'''            if info.ret != "Seq[Int]":
                return "a fact is about one application (one callee, one list of arguments)"  # an application''', r'''            if False:
                return "a fact is about one application (one callee, one list of arguments)"  # an application'''),
 ('fact: no standard range', r'''if (int(lo), int(hi)) not in VIEW_STANDARD_RANGES:''', r'''if False:'''),
 ('fact: no ensures line', r'''if norm_viper(f"sq_in(result, {lo}, {hi})") not in {norm_viper(c) for c in info.ensures}:''', r'''if False:'''),
 ('fact: any first arg', r'''if len(args) != 3 or norm_viper(args[0]) != norm_viper(app):''', r'''if len(args) != 3:'''),
 ('fact: guarded ok', r'''if info.ret == "Seq[Int]" and guard is None:''', r'''if info.ret == "Seq[Int]":'''),
 ('wf formals ghost any type', r'''or typ not in ("Int", "Bool", "Ref") or (possible''', r'''or (possible'''),
 ('wf formal regex no Seq (function path)', r'''        for part in method_formals(src, d):
            m = re.match(rf"^\s*({IDENT})\s*:\s*(Seq\[Int\]|[A-Za-z]+)\s*$", part)
            formals.append''', r'''        for part in method_formals(src, d):
            m = re.match(rf"^\s*({IDENT})\s*:\s*([A-Za-z]+)\s*$", part)
            formals.append'''),
 ('block: unknown names allowed', r'''if m.group() not in SQ_NAMES or not applied''', r'''if not applied'''),
 ('block: any application ok when no block', r'''            elif not sq_decls:''', r'''            elif False:'''),
 ('block: no decl keyword check', r'''or (word is not None and word.group(1) in SQ_DECL_KEYWORDS):''', r''':'''),
 ('block: no dot check', r'''or code[:m.start()].endswith(".") ''', r''' '''),
 ('block: late decl ok', r'''                if d.line > mask[1]:''', r'''                if False:'''),
 ('no seq-without-block check', r'''        if not has_block:
            add(lineno, "a sequence type''', r'''        if False:
            add(lineno, "a sequence type'''),
 ('no ]', r'''if "[" in rest or "]" in rest:''', r'''if "[" in rest:'''),
 ('|| not removed', r'''flat = rest.replace("||", "")''', r'''flat = rest'''),
 ('no ++', r'''(("++", "`++` (a sequence concatenation)"), ''', r'''('''),
 ('no ..', r'''("..", "`..` (a sequence range)"), ''', r''''''),
 ('no |', r''', ("|", "`|` (a sequence length)")):''', r'''):'''),
 ('no Seq word', r'''    if SEQ_WORD_RE.search(rest):''', r'''    if False:'''),
 ('wf head: any returns', r'''SEQ_WF_HEAD_RE = re.compile(rf"^method\s+(?:{PF_NAME}|{PG_NAME})__wf\({SEQ_FORMALS}\)\s*$")''', r'''SEQ_WF_HEAD_RE = re.compile(rf"^method\s+(?:{PF_NAME}|{PG_NAME})__wf\({SEQ_FORMALS}\).*$")'''),
 ('function head: any tail', r'''SEQ_FUNCTION_HEAD_RE = re.compile(rf"^function\s+(?:{PF_NAME}|{PG_NAME})\({SEQ_FORMALS}\)\s*:\s*{_SEQ_T}\s*$")''', r'''SEQ_FUNCTION_HEAD_RE = re.compile(rf"^function\s+(?:{PF_NAME}|{PG_NAME})\({SEQ_FORMALS}\)\s*:\s*{_SEQ_T}.*$")'''),

 ('ghost head any', r'''SEQ_GHOST_HEAD_RE = re.compile(rf"^\s*function\s+hva_[\w$']*\(''', r'''SEQ_GHOST_HEAD_RE = re.compile(rf"^\s*function\s+[\w$']*\('''),
 ('mask only when ok', r'''            mask = (first, max(d.end_line or d.line for d in sq_decls))''', r'''            mask = None'''),
 ('window compare lax', r'''ok = tuple(window) == SQ_PRELUDE_LINES''', r'''ok = [w.strip() for w in window] == [l.strip() for l in SQ_PRELUDE_LINES]'''),
 ('comments stay', r'''            src.comments[k] = ""
        decls = declarations(src)''', r'''        decls = declarations(src)'''),
]

muts += [
 ('S2: no mention rule', r'''                if SQ_IDENT_RE.search(text) is not None or any(''', r'''                if False and any('''),
 ('S2: sq_ identifier only', r'''SQ_IDENT_RE.search(text) is not None or any(re.search(rf"(?<![\w$']){re.escape(name)}(?![\w$'])", text) for name in seqs)''', r'''SQ_IDENT_RE.search(text) is not None'''),
 ('S2: formal mention only', r'''SQ_IDENT_RE.search(text) is not None or any(re.search(''', r'''False or any(re.search('''),
 ('S2: hva_ line skipped no more', r'''if kw != "requires" or (hva_applied is not None and hva_applied.search(text) is not None):''', r'''if kw != "requires":'''),
 ('S2: ensures too', r'''if kw != "requires" or (hva_applied is not None and hva_applied.search(text) is not None):''', r'''if hva_applied is not None and hva_applied.search(text) is not None:'''),
 ('S1: no membership rule', r'''    if len(SEQ_IN_WORD_RE.findall(code)) != len(SEQ_BINDER_WORD_RE.findall(code)):''', r'''    if False:'''),
 ('S1: in only (no let count)', r'''    if len(SEQ_IN_WORD_RE.findall(code)) != len(SEQ_BINDER_WORD_RE.findall(code)):''', r'''    if len(SEQ_IN_WORD_RE.findall(code)) > 0:'''),
 ('S1: more in than binders only', r'''    if len(SEQ_IN_WORD_RE.findall(code)) != len(SEQ_BINDER_WORD_RE.findall(code)):''', r'''    if len(SEQ_IN_WORD_RE.findall(code)) < len(SEQ_BINDER_WORD_RE.findall(code)):'''),
 ('S1: unfolding not counted', r'''(?:let|unfolding)(?![\w$'])''', r'''(?:let)(?![\w$'])'''),
 ('S1: let not counted', r'''(?:let|unfolding)(?![\w$'])''', r'''(?:unfolding)(?![\w$'])'''),
 ('S1: gate call dropped', r'''        if (why := seq_membership_problem(code)) is not None:''', r'''        if False:'''),
 ('S1: gate only in the else of the bracket test', r'''        if (why := seq_membership_problem(code)) is not None:''', r'''        if not ("[" in rest) and (why := seq_membership_problem(code)) is not None:'''),
]

muts += [
 ('A2r: skip any hva_ word', r'''(hva_applied is not None and hva_applied.search(text) is not None)''', r'''re.search(r"(?<![\w$'])hva_", text) is not None'''),
 ('A2r: skip any ghost function (hvq_ too)', r'''hva_names = sorted(g for g in ghost_function_types(src, decls) if g.startswith("hva_"))''', r'''hva_names = sorted(g for g in ghost_function_types(src, decls))'''),
 ('A2r: application without paren', r'''+ r")\s*\(") if hva_names else None
    for d in decls:
        if d.kind != "method" or not d.name.endswith("__wf"):''', r'''+ r")") if hva_names else None
    for d in decls:
        if d.kind != "method" or not d.name.endswith("__wf"):'''),
 ('A2r: formal-name rule not called', r'''    lint_hva_formal_names(src, decls, add)
''', r'''    pass
'''),
 ('A2r: names: functions not read', r'''if d.kind not in ("function", "method", "predicate"):''', r'''if d.kind not in ("method", "predicate"):'''),
 ('A2r: names: methods not read', r'''if d.kind not in ("function", "method", "predicate"):''', r'''if d.kind not in ("function", "predicate"):'''),
 ('A2r: names: predicates not read', r'''if d.kind not in ("function", "method", "predicate"):''', r'''if d.kind not in ("function", "method"):'''),
 ('A2r: names: results not read', r'''            names += [name for name, _type in method_results(src, d)]''', r'''            pass'''),
 ('A2r: names: any hva substring', r'''if name.startswith("hva_"):''', r'''if name.startswith("hva_") and False:'''),
 ('A2r: names: prefix loosened to hva_ word end', r'''if name.startswith("hva_"):''', r'''if name.startswith("hva_") and name.endswith("_pre"):'''),
]
res = []
for name, old, new in muts:
    if orig.count(old) != 1 and not (name.startswith("fact: no standard") and orig.count(old) == 2):
        print("SKIP (pattern count %d): %s" % (orig.count(old), name), flush=True)
        continue
    open(f"{root}/lint_viper.py", "w").write(orig.replace(old, new))
    r = run()
    tail = (r.stderr.strip().split("\n") or [""])[-1]
    print(("KILLED   " if r.returncode else "SURVIVED ") + name + "   " + tail[:60], flush=True)
open(f"{root}/lint_viper.py", "w").write(orig)
