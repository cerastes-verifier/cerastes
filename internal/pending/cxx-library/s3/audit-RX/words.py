import sys,string
P=sys.argv[1]
W=list(string.ascii_uppercase)+["T1","T2","U1","Key","Value","Type","Node","Item","Entry","Point","Color","State","Buffer","Args","Ret","Res","Fn","Func","Alloc","It","Iter","Idx","Size","Pair","List","Map","Set","Rep","Period","Tag","Kind","key_type","node","item","entry","point","color","state","buffer","list_node","tree","edge","graph","vertex","shape","circle","token","parser","lexer","config","options","result","status","message","packet","header","record","field","row","column","matrix","vec","vec2","vec3","rect","person","employee","account","order","product","user","task","job","event","timer","clock","date","time_of_day","range","interval","span_t","slice","handle","file","path","error","code","data","id","name","size","value","count","type","sample","symbol","index","position","length","first","second","begin","end","max","min","left","right","next","prev","pointer","reference","element","container","iterator","allocator","deleter","hash","equal","less","swap","move","copy","fill","sort","find","filter","transform","reverse","rotate","unique","merge","plus","minus","bit","byte","word","half","char_t","string","text","line","page","block","chunk","segment","region","arena","pool","queue","stack","table","cell","grid","tile","pixel","image","sound","player","enemy","weapon","score","level","game","move_t","board","piece","card","deck","hand","suit","rank","seed","engine","year","month","day","hour","minute","second_t","zone","money","price","cost","sum","mean","total","average"]
seen=[]; [seen.append(w) for w in W if w not in seen]
for tag,use in(("own","app::%s"),("un","%s")):
    with open(f'{P}/w_{tag}.cpp','w') as f:
        f.write('#include <functional>\n#include <map>\n#include <memory>\n#include <string>\n#include <utility>\n#include <vector>\n#include <cerastes.h>\nnamespace app {\n'+'\n'.join(f'struct {w} {{ int x; }};' for w in seen)+'\n')
        if tag=="own": f.write('}\n')
        for i,w in enumerate(seen): f.write(f'typedef std::pair<int, {use%w}> tt{i}; /*N {w}*/\n')
        if tag=="un": f.write('}\n')
        f.write('int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }\n')
print(len(seen))
