import subprocess,re,os,sys,collections
S=os.environ['S'];A=os.environ['A']
INC='algorithm functional tuple utility optional variant ranges memory list forward_list map set unordered_map unordered_set future vector string deque queue stack any atomic thread mutex complex chrono format memory_resource sstream fstream iostream regex random filesystem system_error string_view condition_variable shared_mutex locale typeindex bitset valarray'.split()
E=['std::optional<%s>','std::vector<%s>','std::pair<std::string, %s>','std::map<std::string, %s>','std::variant<int, %s>','std::tuple<int, %s>','std::pair<%s, %s>','std::tuple<%s, %s, %s>','std::unique_ptr<%s>','std::shared_ptr<%s>','std::function<void(%s)>','std::unordered_map<int, %s>','std::list<%s>','std::set<%s>','std::deque<%s>','std::optional<std::vector<%s>>','std::vector<std::optional<%s>>','std::map<int, std::optional<%s>>','std::variant<std::monostate, %s, std::string>','std::optional<std::pair<int, %s>>','std::vector<std::pair<%s, %s>>','std::vector<std::tuple<%s, int>>','std::pair<std::optional<%s>, std::optional<%s>>','std::optional<std::tuple<%s, int>>','std::optional<std::unique_ptr<%s>>','std::future<%s>','std::promise<%s>','std::vector<std::vector<%s>>','std::stack<%s>','std::queue<%s>','std::priority_queue<%s>','std::variant<std::vector<%s>, std::string>','std::optional<std::shared_ptr<%s>>','std::map<std::string, std::vector<%s>>','std::pair<const int, %s>','std::vector<%s>::iterator','std::map<int, %s>::iterator','std::unordered_map<std::string, %s>::const_iterator','std::list<%s>::iterator','std::atomic<%s*>','std::reference_wrapper<%s>','std::weak_ptr<%s>','std::allocator<%s>','std::back_insert_iterator<std::vector<%s>>','std::multimap<int, %s>','std::map<int, %s>::node_type']
X=['int','char','std::string','double','std::optional<int>','std::optional<std::string>','std::variant<int, std::string>','std::pair<int, char>','std::pair<int, std::optional<int>>','std::tuple<int, char>','std::vector<int>','std::unique_ptr<int>','std::function<int(int)>','std::string_view','std::error_code','std::filesystem::path','std::map<int, int>','std::chrono::year_month_day','std::any','std::monostate','std::less<int>','std::complex<double>','std::nullopt_t','std::variant<std::monostate, int>','std::error_condition','std::tuple<>']
ONE='std::string std::wstring std::thread std::jthread std::mutex std::recursive_mutex std::timed_mutex std::shared_mutex std::condition_variable std::condition_variable_any std::ifstream std::ofstream std::fstream std::stringstream std::istringstream std::ostringstream std::ostream std::istream std::iostream std::ios std::regex std::smatch std::cmatch std::ssub_match std::sregex_iterator std::random_device std::locale std::filesystem::path std::filesystem::directory_entry std::filesystem::directory_iterator std::filesystem::file_status std::filesystem::space_info std::error_code std::system_error std::runtime_error std::logic_error std::exception std::bad_alloc std::exception_ptr std::type_index std::any std::chrono::year std::chrono::month_day std::chrono::time_zone std::chrono::sys_info std::chrono::local_info std::lock_guard<std::mutex> std::unique_lock<std::mutex> std::scoped_lock<std::mutex> std::scoped_lock<std::mutex,std::mutex> std::shared_lock<std::shared_mutex> std::uniform_int_distribution<int> std::normal_distribution<double> std::atomic<int> std::atomic<bool> std::atomic_flag std::pmr::string std::pmr::vector<int> std::pmr::polymorphic_allocator<int> std::pmr::monotonic_buffer_resource std::pmr::unsynchronized_pool_resource std::pmr::synchronized_pool_resource std::istream_iterator<int> std::ostream_iterator<int> std::istreambuf_iterator<char> std::filebuf std::stringbuf std::strong_ordering std::partial_ordering std::valarray<int> std::slice std::gslice std::bernoulli_distribution std::vector<bool> std::vector<bool>::iterator std::vector<bool>::reference std::unordered_map<std::string,int> std::format_parse_context std::from_chars_result std::to_chars_result std::nullopt_t std::in_place_t std::initializer_list<int> std::span<int> std::stop_token std::stop_source std::ios_base::Init std::stop_callback<std::function<void()>> std::packaged_task<int()> std::shared_future<int> std::discrete_distribution<int> std::formatter<int> std::formatter<std::string> std::ranges::empty_view<int> std::ranges::single_view<int> std::ranges::iota_view<int,int> std::ranges::ref_view<std::vector<int>> std::ranges::in_out_result<int*,int*> std::ranges::min_max_result<int> std::reverse_iterator<int*> std::move_iterator<int*> std::pair<std::string,std::string> std::pair<std::less<int>,int> std::tuple<std::string,int,double> std::tuple<std::allocator<int>,std::allocator<int>> std::tuple<std::monostate,std::monostate> std::hash<std::string> std::less<> std::default_delete<int> std::binary_semaphore'.split()
lib=sys.argv[1]
T=list(dict.fromkeys([e.replace('%s',x) for e in E for x in X]+ONE))
CC=(['clang++-21','-stdlib=libc++'] if lib=='libc++' else ['g++-16','-fmax-errors=0'])
PRE='\n'.join('#include <%s>'%h for h in INC)
live=T
for i in range(8):
    L=PRE.split('\n'); wh={}
    for t in live: L.append('unsigned long f%d() { return sizeof(%s); }'%(len(L),t)); wh[len(L)]=t
    p=subprocess.run(CC+(['-ferror-limit=0'] if lib=='libc++' else [])+['-std=c++20','-w','-fsyntax-only','-x','c++','-'],input='\n'.join(L)+'\n',capture_output=True,text=True)
    bad={wh.get(int(m.group(1))) for m in re.finditer(r'<stdin>:(\d+):',p.stderr)}
    if p.returncode==0: break
    live=[t for t in live if t not in bad]
print(lib,'asked',len(T),'compile',len(live))
from concurrent.futures import ThreadPoolExecutor
def q(k):
    ch=live[k:k+85]; L=['#include <cerastes.h>']+PRE.split('\n'); wh={}
    for t in ch: L.append('unsigned long f%d() { return sizeof(%s); }'%(len(L),t)); wh[len(L)]=t
    f=A+'/e%s%d.cpp'%('x' if lib=='libc++' else 's',k); open(f,'w').write('\n'.join(L)+'\n')
    p=subprocess.run([S+'/frozen/'+(sys.argv[2] if len(sys.argv)>2 else 'j3')+'/cerastes','verify','--stdlib='+lib,'--cerastes_verify_selftest=silicon_timeout',f],capture_output=True,text=True); t=p.stdout+p.stderr
    os.unlink(f); r={}
    for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*(?:\n[ \t]+[^\n]*)*)'%re.escape(f),t):
        if int(m.group(1)) in wh: r.setdefault(wh[int(m.group(1))],' '.join(m.group(2).split()))
    if 'error limit' in t or not ('did not finish' in t or '#cerastes' in t): print('BAD',k,t[-300:])
    return r
R={}
with ThreadPoolExecutor(5) as ex:
    for r in ex.map(q,range(0,len(live),85)): R.update(r)
c=collections.Counter('(f)' if 'compute differently' in x else re.sub('`[^`]*`','..',x)[:140] for x in R.values()); print('refused',len(R)); [print(v,k) for k,v in c.most_common()]
for t,x in R.items():
    if 'compute differently' in x: print('  ',t)
print('other:'); [print('  ',t) for t,x in R.items() if 'compute differently' not in x]
