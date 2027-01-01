import subprocess, pathlib, re, sys, os, concurrent.futures
W='/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
S = pathlib.Path(W+'/build/s10/eval/A6/pp')
conds = [l for l in (S/'conds.txt').read_text().split('\n') if l.strip()]
GCC=['/opt/homebrew/bin/gcc-16']; CLANG=['/Library/Developer/CommandLineTools/usr/bin/clang','-isysroot','/Library/Developer/CommandLineTools/SDKs/MacOSX27.2.sdk']
(S/'n').mkdir(exist_ok=True)
def nat(i):
    f = S/'n'/f'c{i}.c'
    f.write_text(f'#if {conds[i]}\nR1\n#else\nR0\n#endif\n')
    out = []
    for cc in (GCC, CLANG):
        for std, lang in (('-std=c23','c'), ('-std=c++20','c++')):
            r = subprocess.run(cc+[std,'-x',lang,'-w','-E','-P',str(f)],capture_output=True,text=True)
            out.append('E' if r.returncode else ('1' if 'R1' in r.stdout else '0'))
    return out   # gcc c, gcc c++, clang c, clang c++
with concurrent.futures.ThreadPoolExecutor(6) as ex: res = list(ex.map(nat, range(len(conds))))
env = dict(os.environ, S10_SHARE='A6', S10_RUNS='2')
tool = {}
for mode, col in (('c23', 0), ('c++20', 1)):
    # the tool: one function per condition; an error per line tells the branch
    src = []
    for i, c in enumerate(conds):
        if res[i][col] == 'E' and res[i][col+2] == 'E': src += ['', '', '', '', '']; continue
        src += [f'#if {c}', f'static_assert(0, "T{i}");', '#else', f'static_assert(0, "F{i}");', '#endif']
    f = S/f'tool-{mode}.c'; f.write_text('\n'.join(src)+'\n')
    # chunks: the front end may stop after many errors; run in pieces of 60 conditions
    got = {}
    for k in range(0, len(conds), 60):
        piece = S/f'tool-{mode}-{k}.c'; piece.write_text('\n'.join(src[k*5:(k+60)*5])+'\n')
        r = subprocess.run([W+'/build/s10/s1/tools/memrun', W+'/build/s10/frozen/eval/cerastes','verify',str(piece),'--std='+mode],capture_output=True,text=True,env=env)
        txt = r.stdout + r.stderr
        for m in re.finditer(r'static assertion failed with "([TF])(\d+)"', txt): got[int(m.group(2))] = '1' if m.group(1) == 'T' else '0'
        for m in re.finditer(r'line (\d+): error #([\w-]+): ([^\n]*)', txt):
            i = k + (int(m.group(1)) - 1) // 5
            if m.group(2) != '1574' and i not in got: got[i] = 'E:' + m.group(2)
    tool[mode] = got
for i, c in enumerate(conds):
    g_c, g_x, c_c, c_x = res[i]
    t_c = tool['c23'].get(i, '?'); t_x = tool['c++20'].get(i, '?')
    flag = ''
    if t_c in '01' and (t_c != g_c or t_c != c_c): flag += ' C-DIFF'
    if t_x in '01' and (t_x != g_x or t_x != c_x): flag += ' CXX-DIFF'
    if flag or g_c != c_c or g_x != c_x: print(f'{c:50s} gcc c/c++ {g_c}{g_x} clang {c_c}{c_x} tool {t_c} {t_x}{flag}')
