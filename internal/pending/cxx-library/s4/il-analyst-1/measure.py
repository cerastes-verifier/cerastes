#!/usr/bin/env python3
"""Stage 2: rows of stdlib_values.txt (its own functions), mangled names and class layouts, for switches the screen kept.
   measure.py IN.json OUT.json : IN = [{"reader":..,"label":..,"flags":[..]}]"""
import json, os, re, sys, tempfile, time, concurrent.futures as cf
from pathlib import Path
from common import *
import stdlib_values as sv
import run_tests as rt
env = rt.load_env(); env["LC_ALL"] = "C"
rows = sv.parse_rows(sv.ROWS_FILE.read_text())
TMP = OUT/"tmp"; TMP.mkdir(exist_ok=True)

def library(reader):
    lib, cmd = READERS[reader]
    family, major = lib.rsplit("-",1)
    if cmd[0].startswith("g++"):
        return sv.Library(lib, family, int(major), (), (), cmd[0], False), "g++"
    return sv.Library(lib, family, int(major), (), tuple(cmd[3:]), "", False), "clang"

class R(sv.Readers):
    def __init__(self, flags):
        super().__init__(env, TMP); self.flags = flags
    def command(self, lib, who):
        return super().command(lib, who) + self.flags

def chosen_of(lib):
    return [i for i,v in enumerate(rows) if v.applies(lib.family, lib.major)]

NAMES = ["std::string","std::wstring","std::list<int>","std::vector<int>","std::vector<bool>","std::map<int,int>","std::set<int>",
 "std::unordered_map<int,int>","std::deque<int>","std::array<int,4>","std::span<int>","std::string_view","std::filesystem::path",
 "std::unique_ptr<int>","std::shared_ptr<int>","std::optional<int>","std::variant<int,long>","std::any","std::function<int(int)>",
 "std::locale","std::num_put<char>","std::money_get<char>","std::time_get<char>","std::messages<char>","std::chrono::seconds",
 "std::regex","std::stringstream","std::thread","std::mutex","std::exception_ptr","std::error_code","std::complex<long double>",
 "std::ios_base::failure","std::type_info*","std::valarray<int>","std::future<int>","std::pair<int,int>","std::tuple<int,char>",
 "std::initializer_list<int>","std::condition_variable","std::random_device","std::stop_token","std::vector<int>::iterator",
 "std::string::iterator","std::array<int,4>::iterator","std::span<int>::iterator","std::string_view::iterator"]
HDRS = ("string list vector map set unordered_map deque array span string_view filesystem memory optional variant any functional "
        "locale chrono regex sstream thread mutex exception system_error complex ios typeinfo valarray future utility tuple "
        "initializer_list condition_variable random iterator").split()
MTU = "".join("#include <%s>\n"%h for h in HDRS) + "#if __has_include(<stop_token>)\n#include <stop_token>\n#endif\n"
MTU_B = MTU
def mangled(reader, flags):
    _, cmd = READERS[reader]
    out = {}
    tu = MTU + "".join("#ifndef NOSTOP\nvoid f%d(%s) {}\n#endif\n"%(i,t) for i,t in enumerate(NAMES))
    p = run(cmd+flags+["-S","-o","-"], tu)
    if p.returncode != 0:
        errs=[l for l in p.stderr.split("\n") if "error" in l]
        return {"error": errs[:2]}
    for m in re.finditer(r"^(_Z\w+):", p.stdout, re.M):
        s=m.group(1); mm=re.match(r"_Z(\d+)f",s)
        if mm:
            n=int(mm.group(1)); name=s[2+len(mm.group(1)):][:n]
            if re.fullmatch(r"f\d+",name): out[NAMES[int(name[1:])]] = s
    return out

def layout_unit(lib):
    ch = chosen_of(lib)
    lines = []
    for i in ch:
        if rows[i].kind=="include": lines.append("#include <%s>"%rows[i].text.strip("<>"))
    lines.append("#include <type_traits>")
    for i in ch:
        if rows[i].kind=="decl": lines.append(rows[i].text)
    for i in ch:
        if rows[i].kind=="sizeof": lines.append("static_assert(sizeof(%s)>0);"%rows[i].text)
    return "\n".join(sorted(set(lines), key=lines.index))+"\n"

def layouts(reader, flags):
    lib_, cmd = READERS[reader]
    lib,_ = library(reader)
    tu = layout_unit(lib)
    d = Path(tempfile.mkdtemp(dir=TMP))
    out = {}
    try:
        if cmd[0].startswith("g++"):
            p = run(cmd+flags+["-fsyntax-only","-fdump-lang-class=%s"%(d/"c.txt")], tu, cwd=str(d))
            if p.returncode != 0: return {"error":[l for l in p.stderr.split("\n") if "error" in l][:2]}
            name=None
            for l in (d/"c.txt").read_text().split("\n"):
                if l.startswith("Class ") : name=l[6:]
                m=re.match(r"\s+size=(\d+) align=(\d+)",l)
                if m and name: out[name]="size=%s align=%s"%m.groups(); name=None
        else:
            p = run(cmd+flags+["-fsyntax-only","-Xclang","-fdump-record-layouts-complete"], tu, cwd=str(d))
            if p.returncode != 0: return {"error":[l for l in p.stderr.split("\n") if "error" in l][:2]}
            for block in p.stdout.split("*** Dumping AST Record Layout")[1:]:
                ls=[l for l in block.split("\n") if "|" in l]
                if not ls: continue
                name=ls[0].split("|",1)[1].strip()
                name=re.sub(r"\(.* at [^)]*\)","(unnamed)",name)
                fields=" ".join(l.split("|")[0].strip()+":"+re.sub(r" at /[^)]*","",l.split("|",1)[1].strip()) for l in ls[1:])
                out[name]=fields
    finally:
        import shutil; shutil.rmtree(d, ignore_errors=True)
    return out

base_cache = {}
def baseline(reader):
    lib, who = library(reader)
    ch = chosen_of(lib)
    res=[]
    with cf.ThreadPoolExecutor(10) as pool:
        fs=[pool.submit(sv.print_values, R([]), lib, who, "-O0", rows, rr, part) for rr,part in sv.units_of(rows, ch)]
        m = sv.merge([f.result() for f in fs])
    return m

def rows_pass(reader, flags, base):
    lib, who = library(reader)
    ch = chosen_of(lib)
    dropped=set(base.broken)
    changed=[]; broken={}; errors=[]
    def one(u):
        rr,part=u
        return u, sv.read_assertions(R(flags), lib, who, sv.assert_unit(rows, rr, part, base.values, dropped))
    for (rr,part), res in map(one, sv.units_of(rows, ch)):
        changed += [i for i,ok in res.verdicts.items() if not ok]
        broken.update(res.broken); errors += res.errors[:1]
    newv={}
    if changed:
        for rr,part in sv.units_of(rows, ch):
            mine=[i for i in part if i in changed][:40]
            if mine:
                r=sv.print_values(R(flags), lib, who, "-O0", rows, rr, mine); newv.update(r.values)
    return {"nchanged":len(changed), "changed":[(rows[i].name(), base.values.get(i), newv.get(i)) for i in sorted(changed)][:40],
            "nbroken":len(broken), "broken":[(rows[i].name(), broken[i][:120]) for i in sorted(broken)][:8],
            "errors":[e[:200] for e in errors[:4]], "nerrors":len(errors)}

if __name__ == "__main__":
    todo = json.loads(Path(sys.argv[1]).read_text())
    out_path = Path(sys.argv[2])
    readers = sorted({t["reader"] for t in todo})
    base={}; bm={}; bl={}
    for r in readers:
        t0=time.time()
        base[r]=baseline(r); bm[r]=mangled(r,[]); bl[r]=layouts(r,[])
        print(r,"baseline values",len(base[r].values),"broken",len(base[r].broken),"errors",base[r].errors[:2],"mangled",len(bm[r]),"layouts",len(bl[r]),"secs",int(time.time()-t0),flush=True)
    def one(t):
        r=t["reader"]; f=t["flags"]
        rec=dict(t)
        rec["rows"]=rows_pass(r,f,base[r])
        m=mangled(r,f)
        if "error" in m: rec["mangled"]={"error":m["error"]}
        else:
            d=[(k,bm[r].get(k),m.get(k)) for k in NAMES if bm[r].get(k)!=m.get(k)]
            rec["mangled"]={"n":len(d),"diff":d[:6]}
        l=layouts(r,f)
        if "error" in l: rec["layouts"]={"error":l["error"]}
        else:
            ch=[k for k in bl[r] if k in l and bl[r][k]!=l[k]]
            gone=[k for k in bl[r] if k not in l]; new=[k for k in l if k not in bl[r]]
            std=lambda k: "std::" in k or "gnu_cxx" in k
            rec["layouts"]={"nchanged":len(ch),"changed":[(k,bl[r][k][:100],l[k][:100]) for k in ch[:6]],"ngone":len(gone),"nnew":len(new),"gone":gone[:4],"new":new[:4]}
        return rec
    out=[]
    with cf.ThreadPoolExecutor(10) as pool:
        for n,rec in enumerate(pool.map(one,todo),1):
            out.append(rec)
            if n%10==0 or n==len(todo):
                out_path.write_text(json.dumps(out)); print(n,"of",len(todo),flush=True)
