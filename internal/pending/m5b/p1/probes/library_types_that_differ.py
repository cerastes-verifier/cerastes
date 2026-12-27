# sizes of the enumerations and typedefs of namespace std, libc++ against libstdc++
import re,subprocess,glob
R='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-r7/'
hd=[l for l in open(R+'allh.cpp') if l.startswith('#include <') and 'cerastes' not in l]
T='''std::memory_order std::byte std::errc std::io_errc std::future_errc std::future_status std::launch std::cv_status std::align_val_t std::float_round_style std::float_denorm_style std::chars_format std::filesystem::perm_options std::filesystem::perms std::filesystem::copy_options std::filesystem::directory_options std::filesystem::file_type std::filesystem::path::format std::regex_constants::syntax_option_type std::regex_constants::match_flag_type std::regex_constants::error_type std::ios_base::fmtflags std::ios_base::openmode std::ios_base::iostate std::ios_base::seekdir std::ios_base::event std::streamoff std::streamsize std::strong_ordering* std::ctype_base::mask std::codecvt_base::result std::money_base::part std::time_base::dateorder std::locale::category std::messages_base::catalog std::random_device::result_type std::mt19937::result_type std::minstd_rand::result_type std::default_random_engine::result_type std::knuth_b::result_type std::ranlux24_base::result_type std::thread::native_handle_type std::mutex::native_handle_type std::condition_variable::native_handle_type std::chrono::system_clock::rep std::chrono::hours::rep std::chrono::years::rep std::chrono::days::rep std::uncaught_exceptions std::int_fast8_t std::int_fast16_t std::int_fast32_t std::max_align_t std::wint_t std::wctype_t std::wctrans_t std::fpos_t std::mbstate_t std::jmp_buf std::sig_atomic_t std::fenv_t std::fexcept_t std::float_t std::double_t std::lconv std::va_list std::ranges::subrange_kind std::string::iterator std::atomic_signed_lock_free::value_type std::atomic_unsigned_lock_free::value_type std::pmr::string::size_type std::new_handler std::terminate_handler std::imaxdiv_t std::cmp_cat std::format_error* std::chrono::choose std::stop_token* std::variant_size<std::variant<int>>::value_type std::regex_traits<char>::char_class_type std::regex::flag_type'''.split()
def run(cc,ts):
    s=''.join(hd)+'#include <cstdio>\nint main(){'+''.join('std::printf("%s %%zu\\n",sizeof(%s));\n'%(t,t) for t in ts)+'}\n'
    open(R+'en.cpp','w').write(s)
    r=subprocess.run(cc+['-std=c++20','-w','-ferror-limit=0' if 'clang' in cc[0] else '-fmax-errors=0',R+'en.cpp','-o',R+'en.x'],capture_output=True,text=True)
    if r.returncode:
        bad=set(int(x) for x in re.findall(r'en\.cpp:(\d+):\d+: error',r.stderr)); return None,bad,r.stderr[:300]
    return dict(l.split() for l in subprocess.run([R+'en.x'],capture_output=True,text=True).stdout.splitlines()),None,''
def good(cc):
    ts=T
    for _ in range(4):
        d,bad,err=run(cc,ts)
        if d is not None: return d
        base=len(hd)+2; nt=[t for i,t in enumerate(ts) if i+base not in bad]
        if len(nt)==len(ts): print(cc,err); return {}
        ts=nt
    return {}
a=good(['clang++-21','-stdlib=libc++']); b=good(['g++-16'])
print(len(a),len(b)); print('differ:',{t:(a[t],b[t]) for t in a if t in b and a[t]!=b[t]}); print('only one:',set(a)^set(b))
