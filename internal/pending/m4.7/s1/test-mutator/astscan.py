#!/usr/bin/env python3
# Scan every test and doc example with clang's text AST dump for: a function
# pointer (or function typedef) declared in the main file, a function designator
# used as a value, a call whose callee does not name a function.  Run from the
# worktree root.  Output: TSV  path \t line \t kind \t detail ; plus a FAILED list.
import multiprocessing as mp
import os
import re
import subprocess
import sys

ROOT = os.getcwd()
DIRS = ["tests", "doc/modules/ROOT/examples", "doc/modules/ROOT/pages"]
NODE = re.compile(r"^([ |`\-]*)([A-Za-z]+(?:Expr|Decl|Operator|Stmt|Literal))\b (0x[0-9a-f]+)?(.*)$")
LOCTOK = re.compile(r"(?:(?<=<)|(?<=, )|(?<=> ))(line:(\d+):(\d+)|col:(\d+)|(?:[^<>,:\s][^<>,]*?):(\d+):(\d+))")
FNPTR = re.compile(r"\((\*+|\^|&|[A-Za-z_:]+::\*)\s*(const|volatile|_Nonnull|\[\w*\]|\s)*\)\s*\(")
FNTYPE = re.compile(r"^[^()']*\((.*)\)(\s*(const|noexcept))*$")
QUOTED = re.compile(r"'([^']*)'")


def files():
    for d in DIRS[:2]:
        for base, _, names in os.walk(d):
            for n in sorted(names):
                if n.endswith((".c", ".cpp")):
                    yield os.path.join(base, n)


def scan(path):
    cpp = path.endswith(".cpp")
    cmd = ["clang-21", "-std=c++20" if cpp else "-std=c23", "-fsyntax-only", "-w",
           "-fno-color-diagnostics", "-ferror-limit=0", "-I", "include",
           "-I", "third_party/vlibc/include", "-Xclang", "-ast-dump", path]
    p = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    out = []
    cur_file, cur_line = None, 0
    stack = []   # (depth, kind, childcount)
    pending = {}
    for raw in p.stdout.splitlines():
        m = NODE.match(raw)
        # track file and line over every location token on the line
        begin = None
        first = True
        lt = raw.find("<")
        if lt >= 0:
            for t in LOCTOK.finditer(raw, lt):
                if t.group(2) is not None:
                    cur_line = int(t.group(2))
                elif t.group(5) is not None:
                    cur_file = t.group(1).rsplit(":", 2)[0]
                    cur_line = int(t.group(5))
                if first:
                    begin = (cur_file, cur_line)
                    first = False
        if not m:
            continue
        prefix, kind, _, rest = m.groups()
        depth = len(prefix)
        while stack and stack[-1][0] >= depth:
            stack.pop()
        parent = stack[-1] if stack else None
        nth = 0
        if parent:
            nth = parent[2][0]
            parent[2][0] += 1
        node = (depth, kind, [0], nth, rest, begin)
        stack.append(node)
        in_main = begin is not None and begin[0] == path
        if not in_main:
            continue
        line = begin[1]
        if kind in ("VarDecl", "ParmVarDecl", "FieldDecl", "TypedefDecl", "TypeAliasDecl", "FunctionDecl",
                    "CXXMethodDecl", "NonTypeTemplateParmDecl"):
            if " implicit " in rest:
                continue
            types = QUOTED.findall(rest)
            names = rest
            if not types:
                continue
            joined = " ".join(types)
            if "cerastes_seq_tag_" in joined or "cerastes_seq_any_" in joined:
                continue
            if FNPTR.search(joined):
                out.append((path, line, "decl-fnptr", f"{kind} {joined}"))
            elif kind in ("TypedefDecl", "TypeAliasDecl") and FNTYPE.match(types[0]):
                out.append((path, line, "decl-fntype", f"{kind} {joined}"))
        elif kind == "DeclRefExpr" and re.search(r"\b(Function|CXXMethod) 0x", rest):
            # walk up: a direct call iff Cast/Paren chain ends as child 0 of a call
            i = len(stack) - 1
            direct = False
            while i > 0:
                par = stack[i - 1]
                child = stack[i]
                if par[1] in ("ImplicitCastExpr", "ParenExpr"):
                    i -= 1
                    continue
                if par[1] in ("CallExpr", "CXXOperatorCallExpr", "CXXMemberCallExpr", "UserDefinedLiteral") and child[3] == 0:
                    direct = True
                if par[1] == "CXXOperatorCallExpr" and child[3] == 0:
                    direct = True
                break
            if not direct:
                nm = re.search(r"\b(?:Function|CXXMethod) 0x[0-9a-f]+ '([^']*)'", rest)
                out.append((path, line, "designator", nm.group(1) if nm else rest))
        elif kind.endswith(("Expr", "Operator")):
            q = " ".join(QUOTED.findall(rest))
            if "cerastes_seq" not in q and FNPTR.search(q) and re.search(r"NullToPointer|IntegralToPointer|<BitCast>|<PointerToIntegral>|<PointerToBoolean>|sizeof|alignof", rest):
                out.append((path, line, "fnptr-expr", f"{kind} {q} {rest[-30:]}"))
        if parent and parent[1] == "CallExpr" and nth == 0 and parent[5] and parent[5][0] == path:
            pending[id(parent)] = True
        # callee check: first child of CallExpr, after Cast/Paren, must name a function
        if stack and len(stack) >= 2:
            j = len(stack) - 2
            chain_ok = True
            k = len(stack) - 1
            while j >= 0 and stack[j][1] in ("ImplicitCastExpr", "ParenExpr"):
                k = j
                j -= 1
            if j >= 0 and stack[j][1] == "CallExpr" and stack[k][3] == 0 and kind not in ("ImplicitCastExpr", "ParenExpr"):
                if kind not in ("DeclRefExpr", "MemberExpr", "UnresolvedLookupExpr", "UnresolvedMemberExpr",
                                "CXXDependentScopeMemberExpr", "DependentScopeDeclRefExpr", "CXXPseudoDestructorExpr",
                                "RecoveryExpr", "SubstNonTypeTemplateParmExpr"):
                    out.append((path, line, "indirect-call", kind))
                elif kind == "DeclRefExpr" and not re.search(r"\b(Function|CXXMethod) 0x", rest):
                    out.append((path, line, "indirect-call", "variable " + rest[-60:]))
                elif kind == "MemberExpr" and FNPTR.search(" ".join(QUOTED.findall(rest))):
                    out.append((path, line, "indirect-call", "member " + rest[-60:]))
    fatal = "fatal error" in p.stderr or not p.stdout
    return path, out, (p.stderr.splitlines()[:2] if fatal else None)


if __name__ == "__main__":
    fs = list(files())
    with mp.Pool(int(sys.argv[1]) if len(sys.argv) > 1 else 4) as pool:
        for path, out, failed in pool.imap(scan, fs, chunksize=8):
            if failed:
                print(f"{path}\t0\tFAILED\t{' | '.join(failed)}")
            for r in out:
                print("\t".join(str(x) for x in r))
    print(f"scanned {len(fs)} files", file=sys.stderr)
