import json,re,sys,collections
sys.path.insert(0,'.')
from cmp import cls,AE,table,norm
def fam(n,mode):
    c=cls(n,mode)
    if c: return c
    if n.startswith('CERASTES_') or n in ('cerastes_unfolding','VLIBC_STDLIB_H','VLIBC_STRING_H') or n.startswith('__CERASTES'): return 'd:cerastes-own'
    if re.fullmatch(r'_{1,3}[A-Za-z0-9_]*_H_{0,2}|_{1,3}(STD\w+_H)\w*|__?(DEFINED_\w+|\w*SIZE_T\w*|\w*WCHAR_T\w*|\w*PTRDIFF_T\w*|\w*VA_LIST\w*|STD(ARG|DEF|BOOL|NORETURN|ALIGN|CKDINT|ATOMIC)_H\w*|\w*_T_(SIZE|WCHAR|PTRDIFF)_?|noreturn_is_defined|need___va_list|\w*int_\w*_t_h|_GCC_\w*|_ANSI_\w*|_BSD_\w*|_ISO646_H|_NULLPTR_T)',n) or re.fullmatch(r'__STDC_VERSION_\w+_H__|__CLANG_\w+_H|__(INT_)?WCHAR_T_H|_WCHAR_T_H|_SYS_SIZE_T_H|_LIMITS_H___|_FLOAT_H___|_VA_LIST_T_H|__size_t(__)?|__wchar_t__|__va_list__|_SIZET_|_T_\w+|_PTRDIFF_T_\w*|_SIZE_T_\w*|_WCHAR_T_\w*|_VA_LIST_\w*|__SIZE_T(__)?|__WCHAR_T(__)?|__PTRDIFF_T|__MATH_TG_\w+',n): return 'e1:include-guard'
    if re.fullmatch(r'__U?INT\w*?_(FMT\w|C_SUFFIX__|WIDTH__|MAX__|TYPE__|C)\w*|__U?INT(MAX|PTR)_\w+|__(SIZE|PTRDIFF)_FMT\w+|__(WCHAR|WINT|SIG_ATOMIC)_\w+|__(FLT|DBL|LDBL)(\d+X?|_\w+)?_\w+__|__BFLT16_\w+|__DEC\w+__|DEC\w+|(FLT|DBL|LDBL)_(IS_IEC_60559|SNAN)|[A-Z]+_WIDTH|__\w*_WIDTH__|[A-Z]+_(MIN|MAX)|U?(CHAR|SHRT|INT|LONG|LLONG)_(MAX|MIN)|__BITINT_MAXWIDTH__|__DECIMAL_DIG__|__\w+_C(_SUFFIX)?__|__U?INT\w+_C|__CFLOAT\w+|__f(32|64|128)x?|__FLT\w+',n): return 'e2:numeric-format-type'
    if re.fullmatch(r'__TGMATH\w*|__TG_\w+|__tg_\w+|__tgmath\w*|acos\w*|asin\w*|atan\w*|cbrt|ceil|c(arg|imag|onj|proj|real|os\w*)|sin\w*|tan\w*|exp\w*|log\w*|pow\w*|sqrt|fabs|floor|fma\w*|fmax\w*|fmin\w*|fmod|hypot|ilogb|ld?exp|lgamma|ll?(rint|round)|nearbyint|next\w+|nexttoward|remainder|remquo|rint|round\w*|rootn|rsqrt|scalb\w*|trunc|erf\w*|fdim|frexp|fromfp\w*|ufromfp\w*|compoundn|copysign|d(add|div|fma|mul|sqrt|sub)|f(add|div|fma|mul|sqrt|sub)|f?fma|is(greater\w*|less\w*|unordered)|fadd|logb|llogb|atomic_\w+|kill_dependency|ckd_\w+|stdc_\w+|static_assert|thread_local|ATOMIC_\w+|__(CLANG|GCC)_ATOMIC_\w+|__MEMORY_SCOPE\w+|__OPENCL_\w+|__ATOMIC_\w+|__FPCLASS_\w+|__HAVE_(BUILTIN_TGMATH\w*|FLOATN_NOT_TYPEDEF|SPECULATION_SAFE_VALUE)',n): return 'e3:library-function-or-atomic'
    if re.fullmatch(r'__attr\w*|__attribute\w*|__LEAF\w*|__warnattr|__errordecl|__returns_nonnull|__fortified_attr_access|__va_arg_pack\w*|__sigsetjmp_cancel|__seg_\w+|__pacify_\w+|_ElfW\w*|__REPB_PREFIX|_LIBCPP_(ACQUIRE|RELEASE|TRY_ACQUIRE|REQUIRES|SCOPED|CAPABILITY|DISABLE_UBSAN|LIFETIMEBOUND|NAMESPACE_VISIBILITY|NOESCAPE|NO_CFI|NO_DESTROY|PREFERRED|SIGNBIT|STANDALONE|STATICALLY|TYPE_INFO|CONCAT)\w*|__glibc_clang_prereq|__builtin_\w+',n): return 'e4:attribute-or-glibc-private'
    if n.startswith(('_GLIBCXX','_LIBCPP','_LIBCXXABI','__GLIBCXX','__glibcxx_','_PSTL','__GTHREAD','__gthrw','_GLIBXX_','_GXX_','__GXX_','_GTHREAD')) or re.fullmatch(r'_\w+_TCC|_(NEW|TYPEINFO|INITIALIZER_LIST|COMPARE|NODE_HANDLE|EXCEPTION__|NOEXCEPT_?|NULLPTR_T|SCOPED_ALLOCATOR|USES_ALLOCATOR_ARGS|REQUIRES_NOT_OPTIONAL|EXT_\w+|STREAMBUF_TCC)|__(EXCEPTION__|catch|try|throw_exception_again|cxx_atomic_is_lock_free|private_extern__|cloc_defined|N|NO_CTYPE|USE_GNU_GETTEXT|GNU_GETTEXT_SUPPORTED_REVISION|STDC_(CONSTANT|LIMIT)_MACROS|CORRECT_ISO_CPP_\w+)',n): return 'e5:library-internal'
    if re.fullmatch(r'(__)?(is\w+|toascii|_tolower|_toupper)(_l)?|timer(add|clear|cmp|isset|sub)|TIME(SPEC_TO_TIMEVAL|VAL_TO_TIMESPEC)|ITIMER_\w+|NL_(CAT_LOCALE|SETD)|(U?LONG_LONG_M\w+)|LONG_LONG_MIN|FLT_ROUNDS',n): return 'e6:glibc-ctype-time-limits'
    return 'e8:other'
if __name__=='__main__':
    for mode in ('c23','c++20'):
        r=json.load(open(f'four.{mode}.ext.json'))
        by=collections.defaultdict(list)
        for n in r: by[fam(n,mode)].append(n)
        print('==',mode,{k:len(v) for k,v in sorted(by.items())})
        json.dump({k:sorted(v) for k,v in by.items()},open(f'fam.{mode}.json','w'),indent=0)
        for n in sorted(by['e8:other']):
            v=r[n]['vals']; ref='clang' if mode=='c23' else 'clanglc'
            print(f"  {n:38s} ce={str(v['ce'])[:30]!r} cl={str(v[ref])[:30]!r} gcc={str(v['gcc'])[:30]!r}")
