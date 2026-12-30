"""g++'s view of the rows that clang accepts, and the written type of every alias row by each reference reader."""
import pickle, subprocess, collections, os
import trial
TN = r'''
#include <cstdio>
#include <string>
#include <type_traits>
template <class T> std::string tn()
{
    if constexpr (std::is_reference_v<T>) { return tn<std::remove_reference_t<T>>() + (std::is_lvalue_reference_v<T> ? "&" : "&&"); }
    else if constexpr (std::is_const_v<T> && std::is_volatile_v<T>) { return "const volatile " + tn<std::remove_cv_t<T>>(); }
    else if constexpr (std::is_const_v<T>) { return std::is_pointer_v<T> ? tn<std::remove_const_t<T>>() + " const" : "const " + tn<std::remove_const_t<T>>(); }
    else if constexpr (std::is_volatile_v<T>) { return "volatile " + tn<std::remove_volatile_t<T>>(); }
    else if constexpr (std::is_pointer_v<T>) { return tn<std::remove_pointer_t<T>>() == "?" || std::is_function_v<std::remove_pointer_t<T>> ? "?" : tn<std::remove_pointer_t<T>>() + "*"; }
#define F(X) else if constexpr (std::is_same_v<T, X>) { return #X; }
    F(void) F(bool) F(char) F(signed char) F(unsigned char) F(wchar_t) F(char8_t) F(char16_t) F(char32_t) F(short)
    F(unsigned short) F(int) F(unsigned int) F(long) F(unsigned long) F(long long) F(unsigned long long) F(float) F(double)
    F(long double) F(decltype(nullptr)) F(__int128) F(unsigned __int128)
#undef F
    else if constexpr (std::is_enum_v<T>) { return "enum"; }
    else if constexpr (std::is_class_v<T> || std::is_union_v<T>) { return "class"; }
    else { return "?"; }
}
'''
res = {}
for lib, gxx in (('s16', 'gxx-16'), ('s15', 'gxx-15'), ('libcxx', None)):
    rows = pickle.load(open(f'ok2-{lib}.pkl', 'rb'))
    lines = [trial.line_of(r[2], r[3], n) for n, r in enumerate(rows)]
    gok = None
    if gxx:
        gok = trial.trial(lines, gxx, 'p3')
        bad = [rows[i] for i in range(len(rows)) if i not in gok]
        print(lib, 'clang accepts, g++ rejects:', len(bad), bad[:12])
        with open(f'gxx-rejects-{lib}.txt', 'w') as f:
            f.write(''.join(' '.join(r) + '\n' for r in bad))
    keep = [r for i, r in enumerate(rows) if gok is None or i in gok]
    al = [r for r in keep if r[2] in ('alias', 'malias')]
    reader = 'clang-' + lib
    cmd, allf = trial.LIB[reader]
    path = f'trial/tn-{lib}.cpp'
    with open(path, 'w') as f:
        f.write(open(allf).read() + TN)
        for n, r in enumerate(al):
            f.write(f'void p{n}() {{ std::puts(tn<{r[3]}>().c_str()); }}\n')
        f.write('int main() {\n' + ''.join(f'p{n}();\n' for n in range(len(al))) + '}\n')
    subprocess.run(cmd + ['-w', '-o', f'trial/tn-{lib}', path, '-latomic'], check=True)
    out = subprocess.run([f'./trial/tn-{lib}'], capture_output=True, text=True, check=True).stdout.splitlines()
    types = {r[3]: t for r, t in zip(al, out)}
    pickle.dump((keep, types), open(f'ok3-{lib}.pkl', 'wb'))
    print(lib, len(keep), collections.Counter(types.values()).most_common(30))
