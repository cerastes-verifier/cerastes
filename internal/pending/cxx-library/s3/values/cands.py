#!/usr/bin/env python3
"""Candidate expressions of every exported name, per library; written to cands-<lib>.tsv as
<name> <header> <form> <expr>   with form in size / alias / enumv / value."""
import pickle, re, sys
import exports

LISTS = ["int", "char", "std::string", "int, int", "int, char", "std::string, int", "int, 3", "3", "int*", "", "double",
         "int, std::allocator<int>", "std::pair<int, char>", "std::tuple<int, char>", "0, std::tuple<int, char>",
         "std::variant<int, char>", "0, std::variant<int, char>", "0, std::pair<int, char>", "int, std::milli",
         "1, 1000", "long, std::ratio<1, 1000>", "std::chrono::system_clock",
         "std::chrono::system_clock, std::chrono::seconds", "std::chrono::seconds", "void()", "int(int)", "8", "65",
         "int, std::less<int>", "int, std::extents<int, 2, 3>", "int, 2, 3", "int*, int*", "std::vector<int>",
         "std::vector<int>::iterator", "std::string::iterator", "int(&)[3]", "std::less<int>",
         "std::vector<int>&", "std::string_view", "std::mt19937", "std::uint_fast32_t, 32, 624, 397, 31, 0x9908b0df, 11, 0xffffffff, 7, 0x9d2c5680, 15, 0xefc60000, 18, 1812433253",
         "std::mt19937, 624, 32", "std::uint32_t, 24, 10, 24", "std::ranlux24_base, 223, 23", "std::minstd_rand, 256",
         "int, std::ranges::dangling", "std::span<int>"]
ALL = {
    "std::numeric_limits": ["int", "char", "bool", "wchar_t", "char8_t", "char16_t", "char32_t", "signed char",
                            "unsigned char", "short", "unsigned short", "unsigned", "long", "unsigned long",
                            "long long", "unsigned long long", "float", "double", "long double"],
    "std::char_traits": ["char", "wchar_t", "char8_t", "char16_t", "char32_t"],
    "std::basic_string": ["char", "wchar_t", "char8_t", "char16_t", "char32_t"],
    "std::basic_string_view": ["char", "wchar_t", "char8_t", "char16_t", "char32_t"],
    "std::atomic": ["int", "char", "bool", "long long", "int*", "double", "std::shared_ptr<int>"],
    "std::complex": ["float", "double", "long double"],
    "std::bitset": ["1", "8", "32", "33", "64", "65", "129"],
    "std::array": ["int, 3", "char, 5", "long, 0", "std::string, 2"],
    "std::tuple": ["", "int", "int, char", "char, int, char", "std::string, char", "int, double, char, short"],
    "std::pair": ["int, int", "char, long", "std::string, int", "int, char"],
    "std::variant": ["int, char", "int", "std::string, double"],
    "std::optional": ["int", "char", "std::string", "double", "std::pair<int, char>"],
    "std::vector": ["int", "bool", "std::string", "char"],
    "std::duration": [],
}
ALL.update({'std::basic_common_reference': ['int, long, std::remove_cv, std::remove_cv'], 'std::basic_format_arg': ['std::format_context', 'std::wformat_context'], 'std::basic_format_context': ['char*, char'], 'std::bool_constant': ['true', 'false'], 'std::codecvt': ['char, char, std::mbstate_t', 'wchar_t, char, std::mbstate_t'], 'std::codecvt_byname': ['char, char, std::mbstate_t', 'wchar_t, char, std::mbstate_t'], 'std::codecvt_utf16': ['char16_t', 'char32_t'], 'std::codecvt_utf8': ['wchar_t', 'char32_t'], 'std::codecvt_utf8_utf16': ['wchar_t', 'char16_t'], 'std::common_iterator': ['std::counted_iterator<int*>, std::default_sentinel_t'], 'std::conditional': ['true, int, char'], 'std::conditional_t': ['true, int, char', 'false, int, std::string'], 'std::enable_if_t': ['true, int', 'true, std::string'], 'std::independent_bits_engine': ['std::mt19937, 16, std::uint32_t'], 'std::linear_congruential_engine': ['std::uint_fast32_t, 48271, 0, 2147483647'], 'std::negation': ['std::true_type'], 'std::projected': ['int*, std::identity'], 'std::ranges::binary_transform_result': ['int*, int*, int*', 'char*, int*, long*'], 'std::ranges::common_view': ['std::ranges::iota_view<int, long>'], 'std::ranges::drop_while_view': ['std::ranges::ref_view<std::vector<int>>, bool(*)(int)'], 'std::ranges::take_while_view': ['std::ranges::ref_view<std::vector<int>>, bool(*)(int)'], 'std::ranges::filter_view': ['std::ranges::ref_view<std::vector<int>>, bool(*)(int)'], 'std::ranges::transform_view': ['std::ranges::ref_view<std::vector<int>>, int(*)(int)', 'std::ranges::ref_view<std::vector<int>>, std::identity'], 'std::ranges::elements_view': ['std::ranges::ref_view<std::vector<std::pair<int, int>>>, 0'], 'std::ranges::keys_view': ['std::ranges::ref_view<std::vector<std::pair<int, int>>>'], 'std::ranges::values_view': ['std::ranges::ref_view<std::vector<std::pair<int, int>>>'], 'std::ranges::join_view': ['std::ranges::owning_view<std::vector<std::string>>'], 'std::ranges::split_view': ['std::string_view, std::string_view'], 'std::ranges::lazy_split_view': ['std::string_view, std::string_view'], 'std::ranges::in_in_out_result': ['int*, char*, long*', 'char, int, char'], 'std::ranges::in_out_out_result': ['int*, char*, long*', 'char, int, char'], 'std::ranges::merge_result': ['int*, char*, long*'], 'std::ranges::partition_copy_result': ['int*, char*, long*'], 'std::ranges::set_intersection_result': ['int*, char*, long*'], 'std::ranges::set_symmetric_difference_result': ['int*, char*, long*'], 'std::ranges::set_union_result': ['int*, char*, long*'], 'std::underlying_type_t': ['std::byte', 'std::errc'], 'std::void_t': [], 'std::wbuffer_convert': ['std::codecvt_utf8<wchar_t>'], 'std::wstring_convert': ['std::codecvt_utf8<wchar_t>'], 'std::ratio_add': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_divide': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_multiply': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_subtract': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_equal': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_greater': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_greater_equal': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_less': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_less_equal': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>'], 'std::ratio_not_equal': ['std::milli, std::kilo', 'std::ratio<1, 3>, std::ratio<2, 3>']})
WIDE = {"std::basic_ios", "std::basic_ostream", "std::basic_istream", "std::basic_streambuf", "std::basic_stringstream",
        "std::basic_ifstream", "std::basic_ofstream", "std::basic_fstream", "std::basic_filebuf", "std::basic_regex",
        "std::basic_stringbuf", "std::basic_istringstream", "std::basic_ostringstream", "std::basic_iostream"}

def resolve(d, q, depth=0):
    """[(kind, info, qname-of-declaration)] of q, following using-declarations"""
    out = []
    for k, i in d.get(q, []):
        if k == 'UsingDecl' and depth < 5:
            t = i['target'].lstrip(':')
            if t != q:
                got = resolve(d, t, depth + 1)
                if not got:
                    got = resolve(d, t.split('::')[-1], depth + 1)
                out += got
        elif k != 'Using':
            out.append((k, i, q))
    return out

def base_record(d, spec, scope):
    name = spec.split('<')[0].strip()
    name = re.sub(r'^(?:class|struct|typename)\s+', '', name)
    name = name.replace('__cxx11::', '').replace('__1::', '')
    parts = scope.split('::')
    for n in range(len(parts), -1, -1):
        q = '::'.join(parts[:n] + [name])
        for k, i, qq in resolve(d, q):
            if k in ('CXXRecordDecl', 'ClassTemplateDecl'):
                return i, qq
    return None

def members(d, info, q, seen=None):
    seen = seen or set()
    if id(info) in seen:
        return {}
    seen.add(id(info))
    res = {}
    for b in info.get('bases', []):
        r = base_record(d, b, q.rsplit('::', 1)[0])
        if r:
            res.update(members(d, r[0], r[1], seen))
    for n, k in info.get('members', {}).items():
        if not n.startswith('_'):
            res[n] = (k, info, q)
    return res

def type_record(d, t, scope):
    """the record an alias's written type names"""
    return base_record(d, re.sub(r'^(?:const|volatile)\s+', '', t), scope)

def main(lib):
    d = pickle.load(open(f'decls-{lib}.pkl', 'rb'))
    out = []
    def emit(name, header, form, expr):
        out.append((name, header, form, expr))

    def members_of(name, header, expr, info, q):
        for m, (k, owner, oq) in sorted(members(d, info, q).items()):
            e = f"{expr}::{m}"
            if k in ('alias', 'using'):
                emit(name, header, 'alias', e)
                if m == 'period':
                    emit(name, header, 'value', e + '::num')
                    emit(name, header, 'value', e + '::den')
                if m == 'duration':
                    emit(name, header, 'alias', e + '::rep')
                    emit(name, header, 'value', e + '::period::den')
            if k in ('enum',):
                emit(name, header, 'alias', e)
                for mq, lst in d.items():
                    if mq == f"{oq}::{m}":
                        for kk, ii in lst:
                            if kk == 'EnumDecl':
                                for en in ii['enumerators']:
                                    emit(name, header, 'value', f"{expr}::{m}::{en}")
            if k in ('var', 'using'):
                emit(name, header, 'value', e)

    for header, name, target in exports.main(lib):
        for kind, info, q in resolve(d, name):
            if kind == 'CXXRecordDecl':
                if info.get('def'):
                    emit(name, header, 'size', name)
                    members_of(name, header, name, info, q)
            elif kind in ('ClassTemplateDecl', 'TypeAliasTemplateDecl'):
                lists = ALL.get(name, LISTS)
                if name in WIDE:
                    lists = ["char", "wchar_t"]
                for a in lists:
                    emit(name, header, 'tmpl', f"{name}<{a}>")
                if kind == 'ClassTemplateDecl':
                    for a in lists:
                        for m, (k, owner, oq) in sorted(members(d, info, q).items()):
                            e = f"{name}<{a}>::{m}"
                            if k in ('alias', 'using'):
                                emit(name, header, 'malias', e)
                                if m == 'period':
                                    emit(name, header, 'mvalue', e + '::num')
                                    emit(name, header, 'mvalue', e + '::den')
                            if k == 'enum':
                                emit(name, header, 'malias', e)
                            if k in ('var', 'using'):
                                emit(name, header, 'mvalue', e)
            elif kind in ('TypedefDecl', 'TypeAliasDecl'):
                emit(name, header, 'alias', name)
                r = type_record(d, info['type'], q.rsplit('::', 1)[0])
                if r:
                    members_of(name, header, name, r[0], r[1])
            elif kind == 'EnumDecl':
                emit(name, header, 'alias', name)
                for en in info['enumerators']:
                    emit(name, header, 'value', f"{name}::{en}")
            elif kind == 'VarDecl':
                if info.get('constexpr'):
                    emit(name, header, 'value', name)
            elif kind == 'VarTemplateDecl':
                for a in LISTS:
                    emit(name, header, 'tmplv', f"{name}<{a}>")
    seen, res = set(), []
    for r in out:
        if (r[2], r[3]) not in seen:
            seen.add((r[2], r[3]))
            res.append(r)
    with open(f'cands-{lib}.tsv', 'w') as f:
        for r in res:
            f.write('\t'.join(r) + '\n')
    from collections import Counter
    print(lib, len(res), Counter(r[2] for r in res))

if __name__ == '__main__':
    for lib in ('s16', 's15', 'libcxx'):
        main(lib)
