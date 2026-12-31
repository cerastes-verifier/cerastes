#!/usr/bin/env python3
"""Every macro name that a header of a library's own directories tests, with its class (step 1)."""
import json, os, re, sys
from pathlib import Path
OUT = Path(__file__).resolve().parent
LIBS = {
  "libstdc++-16": ["/usr/include/c++/16", "/usr/include/x86_64-linux-gnu/c++/16"],
  "libstdc++-15": ["/usr/include/c++/15", "/usr/include/x86_64-linux-gnu/c++/15"],
  "libc++-21": ["/usr/lib/llvm-21/include/c++/v1"],
}
NOTMACRO = {"defined","__has_include","__has_include_next","__has_builtin","__has_feature","__has_extension",
  "__has_attribute","__has_cpp_attribute","__has_c_attribute","__has_declspec_attribute","__has_warning",
  "__is_identifier","__building_module","true","false","and","or","not","sizeof"}
HASOP = re.compile(r"__(?:has_(?:include|include_next|builtin|feature|extension|attribute|cpp_attribute|c_attribute|declspec_attribute|warning)|is_identifier|building_module)\s*\((?:[^()]|\([^()]*\))*\)")
ID = re.compile(r"\b[A-Za-z_]\w*\b")
def logical(text):
    text = text.replace("\\\n", " ")
    out=[]; i=0
    text = re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/',
                  lambda m: m.group(0) if m.group(0)[0] in "\"'" else " ", text, flags=re.S)
    return [l.strip() for l in text.split("\n")]
def directives(path):
    out=[]
    for l in logical(path.read_text(errors="replace")):
        m = re.match(r"#\s*(\w+)\s*(.*)", l)
        if m: out.append((m.group(1), m.group(2).strip()))
    return out
def ids(cond):
    cond = HASOP.sub(" ", cond)
    cond = re.sub(r"\b\d[\w.']*", " ", cond)
    return [n for n in ID.findall(cond) if n not in NOTMACRO]
res={}
for lib, dirs in LIBS.items():
    tested={}; uncond=set(); overridable=set(); compared={}; defined_any=set()
    for d in dirs:
        for root,_,files in os.walk(d):
            for f in sorted(files):
                p=Path(root)/f
                ds=directives(p)
                guard=None
                if len(ds)>=2 and ds[0][0]=="ifndef" and ds[1][0]=="define" and ds[1][1].split()[0]==ds[0][1].split()[0]:
                    guard=ds[0][1].split()[0]
                elif len(ds)>=2 and ds[0][0]=="if" and ds[1][0]=="define" and re.fullmatch(r"!\s*defined\s*\(?\s*%s\s*\)?"%re.escape(ds[1][1].split()[0]), ds[0][1]):
                    guard=ds[1][1].split()[0]
                stack=[]  # each: the set of names this level says are not defined
                for idx,(k,rest) in enumerate(ds):
                    if k in ("if","ifdef","ifndef","elif","elifdef","elifndef"):
                        names = rest.split()[:1] if k in ("ifdef","ifndef","elifdef","elifndef") else ids(rest)
                        if not (idx==0 and guard and names and names[0]==guard):
                            for n in names: tested.setdefault(n, f"{p}:{k} {rest[:80]}")
                        if k in ("if","elif"):
                            for a,b in re.findall(r"\b([A-Za-z_]\w*)\s*(?:==|!=|>=|<=|<|>)\s*([A-Za-z_]\w*|\d+)", HASOP.sub(" ",rest)):
                                compared.setdefault(a,set()).add(b)
                                if not b.isdigit(): compared.setdefault(b,set()).add(a)
                        neg=set()
                        if k=="ifndef": neg={rest.split()[0]}
                        elif k in ("if","elif"): neg=set(re.findall(r"!\s*defined\s*\(?\s*(\w+)",rest))
                        if k in ("if","ifdef","ifndef"):
                            stack.append(None if (idx==0 and guard) else neg)
                        elif stack: stack[-1]=neg
                    elif k=="else":
                        if stack and stack[-1] is not None: stack[-1]=set()
                    elif k=="endif":
                        if stack: stack.pop()
                    elif k=="define":
                        n=re.match(r"\w+",rest).group(0)
                        defined_any.add(n)
                        if all(s is None for s in stack): 
                            if n!=guard: uncond.add(n)
                        elif any(s and n in s for s in stack): overridable.add(n)
    res[lib]={n:{"site":tested[n],"uncond":n in uncond,"overridable":n in overridable,
                 "defined_in_lib":n in defined_any,"compared":sorted(compared.get(n,set()))} for n in sorted(tested)}
    c=res[lib]
    print(lib,"tested",len(c),"uncond",sum(v["uncond"] and not v["overridable"] for v in c.values()),
          "overridable",sum(v["overridable"] for v in c.values()),
          "candidates",sum((not v["uncond"]) or v["overridable"] for v in c.values()))
(OUT/"cand.json").write_text(json.dumps(res,indent=0))
u=set().union(*[set(v) for v in res.values()])
print("union tested", len(u))
