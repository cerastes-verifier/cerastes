import re,os,sys,subprocess
A=sys.argv[1]
H="algorithm any array atomic barrier bit bitset charconv chrono codecvt compare complex concepts condition_variable coroutine deque exception filesystem format forward_list fstream functional future initializer_list iomanip iostream iterator latch limits list locale map memory memory_resource mutex new numbers numeric optional queue random ranges ratio regex scoped_allocator semaphore set shared_mutex source_location span sstream stack stop_token streambuf string string_view system_error thread tuple type_traits typeindex unordered_map unordered_set utility valarray variant vector version cmath cstddef cstdint cstdio cstdlib".split()
for lib,cc in (('libstdc++',['g++-16']),('libc++',['clang++-21','-stdlib=libc++'])):
    src=''.join('#include <%s>\n'%h for h in H)
    t=subprocess.run(cc+['-std=c++20','-E','-P','-x','c++','-'],input=src,capture_output=True,text=True).stdout
    names=set()
    # a template head, balanced, then struct/class/union/using name
    for m in re.finditer(r'\btemplate\s*<',t):
        i=m.end(); d=1
        while d and i<len(t):
            c=t[i]
            if c=='<': d+=1
            elif c=='>' and t[i-1]!='-': d-=1
            elif c in ';{}': break
            i+=1
        rest=t[i:i+400]
        rest=re.sub(r'__attribute__\s*\(\([^;{]*?\)\)|\[\[[^\]]*\]\]|alignas\([^)]*\)','',rest)
        k=re.match(r'\s*(?:requires\b[^;{]*?)?\s*(?:struct|class|union|using|concept)\s+(\w+)\s*[:;{=<]',rest)
        if k: names.add(k[1])
        k=re.match(r'\s*(?:requires\b[^;{]*?)?\s*(?:inline\s+|static\s+)*constexpr\s+[\w:]+\s+(\w+)\s*=',rest)
        if k: names.add(k[1])
    names=sorted(n for n in names if n not in ('final','requires','operator'))
    f=A+'/p/alln_%s.cpp'%lib.replace('+','x')
    open(f,'w').write(src+'#include <cerastes.h>\nusing namespace std;\n'+''.join('bool f_%s(int %s, int n) { return %s < n && n > 0; }\n'%(v,v,v) for v in names))
    open(A+'/tmp/alln_%s.names'%lib,'w').write('\n'.join(names)+'\n'); print(lib,len(names))
