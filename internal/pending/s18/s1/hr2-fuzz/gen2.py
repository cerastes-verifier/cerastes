P='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/auditor-hr2/c/'
def w(n,b): open(P+n,'wb').write(b if isinstance(b,bytes) else b.encode())
C='int cap(void) CERASTES_ENSURES(r, r == N);'
w('hd.h','#ifndef HD_H\n#define HD_H\n#define N 3\n#endif\n')
w('hi.h','#ifndef HI_H\n#define HI_H\n'+C+'\n#endif\n')
w('hi_nonl.h',C); w('hi_ng.h',C+'\n'); w('empty.h',''); w('cmt.h','/* c */'); w('onlydef.h','#define OD 1')
w('hz.h','#ifndef HZ_H\n#define HZ_H\nint zed(void);\n#endif\n')
w('wrap_i.h','#include "hi.h"\n'); w('wrap_i_nonl.h','#include "hi.h"'); w('wrap_z_i.h','#include "hz.h"\n#include "hi.h"\n')
w('once.h','#pragma once\n'+C+'\n'); w('two.h','#ifdef TWO_H\n'+C+'\n#endif\n#define TWO_H\n')
w('gi.h','#ifndef GI_H\n#define GI_H\n'+C+'\n#else\nint dap(void) CERASTES_ENSURES(r, r == N);\n#endif\n')
T='#include <cerastes.h>\n#include "hd.h"\n'; U='#undef N\n#define N 4\n'; B='int cap(void) { return 4; }\n'
R={ # must be refused
'nonl':T+U+'#include "hi_nonl.h"\n'+B,'wrap':T+U+'#include "wrap_i.h"\n'+B,'wrapnonl':T+U+'#include "wrap_i_nonl.h"\n'+B,
'empty_last':T+U+'#include "hi.h"\n#include "empty.h"\n'+B,'cmt_last':T+U+'#include "hi.h"\n#include "cmt.h"\n'+B,
'between_empty':T+U+'#include "hi.h"\n#define ZZ 1\n#include "empty.h"\n'+B,
'reopen':T+'#include "hi_ng.h"\n'+U+'#include "hi_ng.h"\n'+B,'two':T+'#include "two.h"\n'+U+'#include "two.h"\n'+B,
'gi2':T+'#include "gi.h"\n'+U+'#include "gi.h"\nint dap(void){return 4;}\nint cap(void) { return 3; }\n',
'unguard':T+'#include "hi.h"\n#undef HI_H\n'+U+'#include "hi.h"\n'+B,
'cond':T+'#if 1\n'+U+'#include "hi.h"\n#else\n#include "hz.h"\n#endif\n'+B,'cond0':T+'#if 0\n#include "hz.h"\n#else\n'+U+'#include "hi.h"\n#endif\n'+B,
'condsk':T+'#if 1\n#include "hz.h"\n#endif\n'+U+'#ifndef HI_H\n#include "hi.h"\n#endif\n'+B,
'join_cmt':T+U+'#include "hz.h" /* a\n*/ #include "hi.h"\n'+B,'join_cmt2':T+U+'/* a\n*/ #include "hi.h"\n'+B,'join_bs':T+U+'#include "hz.h" \\\n#include "hi.h"\n'+B,'join_bs2':T+U+'/* a */ \\\n#include \\\n"hi.h"\n'+B,
'comp':T+U+'#define HH "hi.h"\n#include HH\n'+B,'comp2':T+U+'#define HH \\\n "hi.h"\n#include \\\n HH\n'+B,
'nl_end':T+U+'#include "hi.h"','sys_after':T+U+'#include "hi.h"\n#include <stddef.h>\n'+B,
'skipinc_below':T+U+'#include "hi.h"\n#include "hd.h"\n'+B,'inc_twice_line':T+U+'#include "wrap_z_i.h"\n#include "hz.h"\n'+B,
'crlf':(T+U+'#include "hi.h"\n'+B).replace('\n','\r\n'),'live':T+'int q;\n#include "hi.h"\nint cap(void) { return 3; }\n',
}
G='int cap(void) { return 3; }\n'
O={ # ordinary, should be accepted
'plain':T+'#include "hi.h"\n'+G,'nonl':T+'#include "hi_nonl.h"\n'+G,'nonl_file':T+'#include "hi.h"\nint cap(void) { return 3; }','crlf':(T+'#include "hi.h"\n#define A 1\n'+G).replace('\n','\r\n'),
'crlf2':(T+'// it\'s\n#if 1 \\\n && 1\n#endif\n#include "hi.h" // don\'t\n'+G).replace('\n','\r\n'),
'last_is_eof':T+G.replace('int cap(void) ','int dap(void)')+'','inc_only':T+'#include "hz.h"','below':T+'#include "hi.h"\n#undef N\n#define N 4\n'+G,
'guarded_again':T+'#include "hi.h"\n#undef N\n#include "hd.h"\n#define N 4\n#include "hi.h"\n'+G,
'once_again':T+'#include "once.h"\n#define N2 4\n#undef N\n#include "once.h"\n'+G,
'apos':T+'// it\'s "a\n/* don\'t */\n#if 0\n#error "isn\'t"\n#endif\n#include "hi.h"\n'+G,'err_apos':T+'#if 0\n#error can\'t\n#endif\n#include "hi.h"\n'+G,'if0_text':T+'#if 0\nit\'s\n#endif\n#include "hi.h"\n'+G,
'chars':T+"#define Q1 '\\''\n#define Q2 '\"'\n#define Q3 '\\\\'\n#define Q4 \"'\"\n#define Q5 L'x'\n#define Q6 '/'\n#include \"hi.h\"\n"+G,
'seps':T+"#define BIG 1'000'000\n#define HEXA 0xAB'CD\n#define BINA 0b1'0\n#if 1'000 == 1000\n#endif\n#include \"hi.h\"\n"+G,
'utf':T+'// é ’ “\n#define S1 "é\'s"\n#include "hi.h"\n'+G,'bom':b'\xef\xbb\xbf'+(T+'#define A1 1\n#include "hi.h"\n'+G).encode(),
'tabs':T+'#\tdefine\tA1\t1\n#\tinclude\t"hi.h"\t\n'+G,'indent':T+'#ifndef A1\n#  define A1 1\n#endif\n#  include "hi.h"\n'+G,'mlcmt':T+'/*\n * it\'s #include "x"\n * #define N 4\n */\n#include "hi.h" /* the\n#*/'+'\n'+G,
'mlmacro':T+'#define DO(x) \\\n do { \\\n  (void)(x); \\\n } while (0)\n#include "hi.h"\n'+G,'cmt_def':T+'#define A1 1 /* a\n b\n c */\n#define A2 2 // x\n#include "hi.h"\n'+G,'cmt_name':T+'#define /* x\n */ A1 1\n#include "hi.h"\n'+G,'cmt_undefbelow':T+'#include "hi.h"\n#undef /* \n */ N\n'+G,
'dollar':T+'#define A$1 1\n#include "hi.h"\n'+G,'ucn_def':T+'#define \u00e9x 1\n#include "hi.h"\n'+G,'fn':T+'#define FF(a,b) a\n#define GG() 1\n#if FF(1,2) && GG()\n#endif\n#include "hi.h"\n'+G,
'ifdefs':T+'#if defined(__linux__) && !defined(ZK)\n#include "hz.h"\n#elif 0\n#include "nope.h"\n#else\n#include "hi.h"\n#endif\n#include "hi.h"\n'+G,
'redef':T+'#define A1 1\n#define A1 1\n#include "hi.h"\n'+G,'defcrsplice':(T+'#define A1 \\\n 1\n#include "hi.h"\n'+G).replace('\n','\r\n'),
'warn':T+'#if 0\n#warning don\'t\n#endif\n#include "hi.h"\n'+G,'diag':T+'#pragma GCC diagnostic push\n#pragma GCC diagnostic ignored "-Wunused"\n#include "hi.h"\n#pragma GCC diagnostic pop\n'+G,'once':'#pragma once\n'+T+'#include "hi.h"\n'+G,'empty_last':T+'#include "hi.h"\n#include "empty.h"\n'+G,'cmt_last':T+'#include "hi.h"\n#include "cmt.h"\n'+G,'def_last':T+'#include "hi.h"\n#include "onlydef.h"\n'+G,'wrapnonl':T+'#include "wrap_i_nonl.h"\n'+G,'same_line_cmt':T+'/* a */ #include /* b */ "hi.h" /* c */ // d\n'+G,
}
for k,b in R.items():
    for e in('c','cpp'): w('R_'+k+'.'+e,b)
for k,b in O.items():
    for e in('c','cpp'): w('O_'+k+'.'+e,b)
