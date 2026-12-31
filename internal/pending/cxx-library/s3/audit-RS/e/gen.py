import subprocess,re,sys,os
S=os.environ['S']
A=['std::formatter<int>','std::formatter<char>','std::formatter<double>','std::formatter<bool>','std::formatter<const char*>','std::formatter<std::string>','std::formatter<void*>','std::format_args','std::formatter<std::chrono::seconds>','std::basic_format_parse_context<char>','std::formatter<std::thread::id>','std::chrono::weekday_indexed','std::filesystem::directory_entry','std::filesystem::path','std::regex','std::chrono::sys_info','std::error_code']
W=['std::ranges::in_found_result<%s>','std::ranges::in_out_result<%s, char>','std::ranges::in_out_result<%s, short>','std::ranges::in_out_result<%s, int>','std::ranges::in_in_out_result<%s, char, char>','std::ranges::in_out_result<char, %s>','std::tuple<%s, char>','std::pair<%s, char>','std::optional<%s>','std::ranges::in_found_result<std::ranges::in_found_result<%s>>','std::ranges::in_found_result<std::tuple<%s, char>>','std::ranges::in_found_result<std::optional<%s>>']
T=A+[w%a for a in A for w in W]
PRE='\n'.join('#include <%s>'%h for h in 'algorithm tuple utility optional format chrono thread string filesystem regex system_error'.split())
def comp(cc,tag):
    live=T
    for _ in range(9):
        L=(PRE+'\n#include <cstdio>\nint main(){').split('\n'); wh={}
        for t in live: L.append('std::printf("%%zu\\n", sizeof(%s));'%t); wh[len(L)]=t
        open('g_%s.cpp'%tag,'w').write('\n'.join(L)+'\n}\n')
        p=subprocess.run(cc+['-std=c++20','-w','g_%s.cpp'%tag,'-o','g_'+tag],capture_output=True,text=True)
        if p.returncode==0: return dict(zip(live,subprocess.run(['./g_'+tag],capture_output=True,text=True).stdout.split()))
        bad={wh[int(m)] for m in re.findall(r'g_%s\.cpp:(\d+):'%tag,p.stderr) if int(m) in wh}
        if not bad: print(tag,p.stderr[:300]); return {}
        live=[t for t in live if t not in bad]
V={'g16':comp(['g++-16'],'g16'),'cl':comp(['clang++-21'],'cl'),'clx':comp(['clang++-21','-stdlib=libc++'],'clx')}
for t in T:
    if t in V['g16'] and t in V['cl'] and V['g16'][t]!=V['cl'][t]: print('COMPILERS DIFFER',t,V['g16'][t],V['cl'][t])
for lib,ref in (('libstdc++','cl'),('libc++','clx')):
    for kind in 'sq':
        L=('#include <cerastes.h>\n'+PRE).split('\n'); wh={}
        for i,t in enumerate(V[ref]): L.append('static_assert(sizeof(%s) == %s, "");'%(t,V[ref][t]) if kind=='s' else 'unsigned long f%d() { return sizeof(%s); }'%(i,t)); wh[len(L)]=t
        f='h_%s_%s.cpp'%(kind,ref); open(f,'w').write('\n'.join(L)+'\n')
        p=subprocess.run([S+'/frozen/s2/cerastes','verify','--stdlib='+lib,'--cerastes_verify_selftest=silicon_timeout',f],capture_output=True,text=True); O=p.stdout+p.stderr
        g={}
        for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(f),O): g.setdefault(int(m.group(1)),m.group(2))
        if kind=='s': bad={wh[l]:x for l,x in g.items() if l in wh and 'static assertion' in x}
        else:
            print(lib,'measured',len(wh),'front end differs from clang',len(bad),'refused',len([1 for l in g if l in wh]),[x for x in g.values() if '#cerastes' not in x][:1])
            for l,t in wh.items():
                if t in bad: print('  FE DIFFERS',t,'g++',V['g16'].get(t),'clang',V[ref][t],'|',(g.get(l) or 'ACCEPTED')[:130])
                elif t in V['g16'] and lib=='libstdc++' and V['g16'][t]!=V['cl'][t]: print('  DIFFER',t,(g.get(l) or 'ACCEPTED')[:130])
