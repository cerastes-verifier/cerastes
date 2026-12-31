import subprocess, sys, os, itertools, re
from concurrent.futures import ThreadPoolExecutor
G=os.path.dirname(os.path.abspath(__file__))
M="value_type size_type difference_type pointer const_pointer reference const_reference iterator const_iterator reverse_iterator local_iterator const_reverse_iterator key_type const_local_iterator mapped_type node_type allocator_type element_type first_type second_type char_type traits_type container_type".split()
T1="""std::vector<@>
std::deque<@>
std::list<@>
std::forward_list<@>
std::set<@>
std::unordered_set<@>
std::map<@, char>
std::unordered_map<@, char>
std::map<char, @>
std::optional<@>
std::atomic<@>
std::atomic_ref<@>
std::unique_ptr<@>
std::unique_ptr<@[]>
std::shared_ptr<@>
std::weak_ptr<@>
std::span<@>
std::span<@, 3>
std::array<@, 3>
std::allocator<@>
std::allocator_traits<@>
std::allocator_traits<std::allocator<@>>
std::pointer_traits<@>
std::iterator_traits<@>
std::iterator_traits<@*>
std::reverse_iterator<@>
std::reverse_iterator<@*>
std::move_iterator<@>
std::move_iterator<@*>
std::counted_iterator<@>
std::counted_iterator<@*>
std::common_iterator<@, std::unreachable_sentinel_t>
std::iterator_traits<std::common_iterator<@, std::unreachable_sentinel_t>>
std::iterator_traits<std::counted_iterator<@>>
std::iterator_traits<std::move_iterator<@>>
std::iterator_traits<std::reverse_iterator<@>>
std::incrementable_traits<@>
std::indirectly_readable_traits<@>
std::projected<@, std::identity>
std::projected<@, std::hash<int>>
std::projected<@*, std::negate<void>>
std::projected<@*, std::logical_not<void>>
std::projected<@*, std::bit_not<void>>
std::projected<@*, std::hash<@>>
std::iter_value_t<@>
std::basic_string<@>
std::basic_string_view<@>
std::initializer_list<@>
std::stack<@>
std::queue<@>
std::priority_queue<@>
std::stack<int, @>
std::valarray<@>
std::complex<@>
std::pair<@, char>
std::pair<@, @>
std::back_insert_iterator<@>
std::insert_iterator<@>
std::istream_iterator<@>
std::ostream_iterator<@>
std::pmr::polymorphic_allocator<@>
std::reference_wrapper<@>
std::ranges::ref_view<@>
std::sub_match<@>
std::match_results<@>
std::regex_iterator<@>
std::vector<@>::iterator
std::unordered_set<@>::node_type
std::set<@>::node_type
std::map<char, @>::node_type
std::tuple<@, char>
std::variant<@, char>
std::char_traits<@>
std::vector<int, std::pmr::polymorphic_allocator<@>>
std::scoped_allocator<@>""".split("\n")
A="""int
char
bool
long double
SC
SV
SA
SB
UC
E
EC
const int
volatile int
int&
int*
const SC*
SC*
SV*
void
void*
void(int)
void(*)(int)
int SC::*
int[3]
std::nullptr_t
__int128
char8_t
std::string
std::vector<int>
std::vector<bool>
std::vector<bool>::iterator
std::vector<bool>::reference
std::vector<int>::iterator
std::list<SC>::iterator
std::deque<char>::iterator
std::istreambuf_iterator<char>
std::ostream_iterator<int>
std::back_insert_iterator<std::vector<char>>
std::optional<SC>
std::optional<int>
std::unique_ptr<int>
std::shared_ptr<int>
std::atomic<int>
std::allocator<SC>
std::pmr::polymorphic_allocator<int>
std::reference_wrapper<int>
std::string_view
std::span<int>
std::span<int>::iterator
std::pair<const int, SC>
std::tuple<char, SC>
std::map<int, char>::iterator
std::unordered_map<int, SC>::iterator
std::reverse_iterator<const char*>
std::move_iterator<SC*>
std::counted_iterator<char*>
std::chrono::seconds
std::partial_ordering
std::ranges::iota_view<int, int>
std::ranges::empty_view<int>
std::complex<float>""".split("\n")
os.makedirs(G+"/o",exist_ok=True)
CC={"g16":["g++-16"],"c21":["clang++-21"],"cxx":["clang++-21","-stdlib=libc++"],"g15":["g++-15"]}
items=[(i,j) for i in range(len(T1)) for j in range(len(A))]
def expr(i,j): return T1[i].replace("@",A[j])
def src(i,j,cc):
    X=expr(i,j)
    s=('' if cc in('c21','cxx') else '#include "%s/pch/%s/all.h"\n'%(G,cc))+'#include <cstdio>\ntypedef %s X;\n'%X
    s+='template<class T> constexpr long sz() { if constexpr (std::is_void_v<T> || std::is_function_v<T>) return -2; else if constexpr (requires { sizeof(std::pair<short,T>); }) return (long)sizeof(std::pair<short,T>)*1000+(std::is_reference_v<T>?999:(long)sizeof(T)); else return -3; }\n'
    s+='template<class T> void go() {\n'
    for m in M: s+='  if constexpr (requires { typename T::%s; }) std::printf("%s %%ld\\n", sz<typename T::%s>());\n'%(m,m,m)
    s+='}\nint main() { go<X>(); }\n'
    return s
def run(a):
    i,j,cc=a
    b="%s/o/%d_%d_%s"%(G,i,j,cc)
    open(b+".cpp","w").write(src(i,j,cc))
    try: r=subprocess.run(CC[cc]+(["-include-pch","%s/pch/%s/all.h.pch"%(G,cc)] if cc in ("c21","cxx") else [])+["-std=c++20","-w","-O0",b+".cpp","-o",b+".x"],capture_output=True,text=True,timeout=60)
    except subprocess.TimeoutExpired: os.remove(b+".cpp"); return (i,j,cc,None)
    out=None
    if r.returncode==0:
        try: out=dict((l.split()[0],int(l.split()[1])) for l in subprocess.run([b+".x"],capture_output=True,text=True,timeout=10).stdout.splitlines())
        except Exception as e: out=None
        os.remove(b+".x")
    os.remove(b+".cpp")
    return (i,j,cc,out)
if __name__=="__main__":
    import json
    ccs=sys.argv[1].split(",")
    work=[(i,j,c) for c in ccs for (i,j) in items]
    res=[]
    with ThreadPoolExecutor(8) as ex:
        for k,r in enumerate(ex.map(run,work)):
            res.append(r)
            if k%500==0: print(k,flush=True)
    json.dump([(expr(i,j),c,o) for (i,j,c,o) in res],open(G+"/res_%s.json"%sys.argv[1].replace(",","_"),"w"))
    print("done",len(res))
