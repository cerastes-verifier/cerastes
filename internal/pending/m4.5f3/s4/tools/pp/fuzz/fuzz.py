#!/usr/bin/env python3
import random, subprocess, re, sys, os
ROOT = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3"
D = ROOT + "/build/m4.5f3/s3/edg-backend-p/fuzz"
seed = int(sys.argv[1]); count = int(sys.argv[2])
random.seed(seed)
C = "__COUNTER__"
atoms = [C, C, C, " ", " ", "\n", "\n", '"', "'", "\\\n", "\\ \n", "\\", "//", "/*", "*/", "/", "*",
         'R"x(', ')x"', 'R"(', ')"', "L", "u8", "u", "U", "LR", "uR", "u8R",
         "#if 0\n", "#else\n", "#endif\n", "#define A " + C + "\n", "#define B(x) x " + C + "\n", "A", "B(1)", "B(A)",
         "1'0", "0x1e+", "1e", "+", "-", ".", "0", "9", "#include <", ">", "<", "#include \"", "%:", "#", "##",
         "(", ")", ";", "__has_include(", "__has_include(<", "\r\n", "\r", "\t", "\\u005f", "$", "_", "__", "COUNTER",
         "__COUN", "TER__", "#define CAT(a,b) a##b\n", "CAT(__COUN,TER__)", "#undef A\n", "#ifdef A\n", "#if 1\n", "#error ", "#pragma "]
bad = 0; live = 0
for k in range(count):
    n = random.randint(1, 14)
    soup = "".join(random.choice(atoms) for _ in range(n))
    for mode in ("c23", "c++20"):
        text = soup + "\nint final_counter = " + C + ";\n"
        ext = ".c" if mode == "c23" else ".cpp"
        f = f"{D}/case{ext}"
        open(f, "wb").write(text.encode())
        r = subprocess.run([ROOT + "/scripts/cpfe.sh", "--" + mode, "-E", f], capture_output=True, text=True, errors="replace", cwd=ROOT)
        m = re.search(r"final_counter\s*=\s*(\d+)", r.stdout)
        if not m or int(m.group(1)) == 0:
            continue
        live += 1
        s = subprocess.run([D + "/scan_main", "cxx" if mode == "c++20" else "c", f], capture_output=True, text=True)
        cnt = int(s.stdout.strip())
        if cnt < 2:
            bad += 1
            keep = f"{D}/miss_{seed}_{k}_{mode}{ext}"
            open(keep, "wb").write(text.encode())
            print("MISS", mode, "EDG counter", m.group(1), "scanner", cnt, keep)
print("done seed", seed, "misses", bad, "live cases", live)
