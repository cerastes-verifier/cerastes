import subprocess, os, re, concurrent.futures, pathlib, sys
S = pathlib.Path('/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A6/cdiff')
listname = sys.argv[1] if len(sys.argv) > 1 else 'exprs.txt'
tag0 = pathlib.Path(listname).stem
lines = (S/listname).read_text().split('\n')
exprs = [l for l in lines if l.strip() and not l.endswith('\\') and not l.startswith('b"[1]')]
(S/'n').mkdir(exist_ok=True)
GCC='/opt/homebrew/bin/gcc-16'; CLANG='/Library/Developer/CommandLineTools/usr/bin/clang'
SDK='/Library/Developer/CommandLineTools/SDKs/MacOSX27.2.sdk'
def native(i):
    e = exprs[i]
    src = S/'n'/f'{tag0}{i}.c'
    src.write_text('#include "../prelude.h"\n#include <stdio.h>\nint main(void){ printf("%lld\\n", (long long)(' + e + ')); return 0; }\n')
    res = []
    for cc, tag, extra in ((GCC,'gcc',[]),(CLANG,'clang',['-isysroot',SDK])):
        exe = S/'n'/f'{tag0}{i}.{tag}'
        r = subprocess.run([cc,'-std=c23','-w','-o',str(exe),str(src)]+extra,capture_output=True,text=True)
        if r.returncode != 0:
            res.append('BUILD')
            continue
        r = subprocess.run([str(exe)],capture_output=True,text=True,timeout=10)
        res.append(r.stdout.strip())
        os.unlink(exe)
    return res
with concurrent.futures.ThreadPoolExecutor(6) as ex:
    vals = list(ex.map(native, range(len(exprs))))
out = [f'{i}\t{v[0]}\t{v[1]}\t{e}' for i,(e,v) in enumerate(zip(exprs,vals))]
(S/f'{tag0}.native.tsv').write_text('\n'.join(out)+'\n')
diff = [o for o,v in zip(out,vals) if v[0]!=v[1]]
print(len(exprs), 'exprs; gcc!=clang:')
print('\n'.join(diff))
