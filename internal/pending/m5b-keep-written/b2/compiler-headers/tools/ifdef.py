import subprocess
std=["stddef.h","stdint.h","limits.h","float.h","stdarg.h","stdbool.h","stdalign.h","stdnoreturn.h","iso646.h","stdatomic.h","inttypes.h","stdlib.h","stdio.h","string.h","stdckdint.h"]
import sys,re
def m(c,h):
    t=subprocess.run([c,"-std=c23","-dM","-E","-x","c","-"],input=f"#include <{h}>\n",capture_output=True,text=True).stdout
    return {x.split("(")[0] for x in re.findall(r"^#define (\S+)",t,re.M)}
def b(c): return {x.split("(")[0] for x in re.findall(r"^#define (\S+)",subprocess.run([c,"-std=c23","-dM","-E","-x","c","-"],input="",capture_output=True,text=True).stdout,re.M)}
bg,bc=b("gcc-16"),b("clang-21")
for h in std:
    g,c=m("gcc-16",h)-bg-bc,m("clang-21",h)-bc-bg
    print(h,"clang only:",sorted(c-g)[:14],"gcc only:",sorted(g-c)[:14])
