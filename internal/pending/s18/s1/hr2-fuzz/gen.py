import os
P='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/auditor-hr2/k/'
def w(n,b):
    open(P+n,'wb').write(b if isinstance(b,bytes) else b.encode())
w('hd.h','#ifndef HD_H\n#define HD_H\n#define N 3\n#pragma push_macro("N")\n#undef N\n#define N 4\n#endif\n')
w('hi.h','#ifndef HI_H\n#define HI_H\nint cap(void) CERASTES_ENSURES(r, r == N);\n#endif\n')
top=b'#include <cerastes.h>\n#include "hd.h"\n'
end=b'#include "hi.h"\nint cap(void) { return 3; }\n'
D=b'pragma pop_macro("N")\n'
F={
 'ctl':b'#'+D, 'none':b'',
 'nul':b'\0#'+D, 'nul_in':b'#\0'+D, 'nul_prev':b'/* a */ \0 #'+D,
 'ff':b'\f#'+D,'vt':b'\v#'+D,'cr':b'\r#'+D,'cr_cmt':b'// x\r#'+D,'cr_def':b'#define ZQ 1\r#'+D,'crcr':b'// x\r\r\n#'+D,
 'crbs':b'// x \\\r#'+D,'bs_cr_nl':b'// x \\\r\r\n#'+D,'bs_nul':b'// x \\\0\n#'+D,'bs_blank':b'// x \\ \n#'+D,'bs_tab':b'// x \\\t\n#'+D,'bs_ff':b'// x \\\f\n#'+D,'bs_vt':b'// x \\\v\n#'+D,
 'bs_nbsp':b'// x \\\xc2\xa0\n#'+D,'bsbs':b'// x \\\\\n#'+D,
 'tri_nl':b'// x ??/\n#'+D,'tri_hash':b'??='+D,'dig':b'%:'+D,'dig_sp':b'%\\\n:'+D,
 'tri_cmt':b'/* x *??/\n/ #'+D,'bs_cmt':b'/* x *\\\n/ #'+D,'bs_cmt_blank':b'/* x *\\ \n/ #'+D,'bs_cmt_ff':b'/* x *\\\f\n/ #'+D,'bs_cmt_vt':b'/* x *\\\v\n/ #'+D,'bs_cmt_cr':b'/* x *\\\r\n/ #'+D,'bs_cmt_crcr':b'/* x *\\\r\r\n/ #'+D,
 'bs_open_blank':b'/\\ \n* x\n#'+D+b'// */\n','bs_open_ff':b'/\\\f\n* x\n#'+D+b'// */\n','bs_open_vt':b'/\\\v\n* x\n#'+D+b'// */\n','bs_open_crcr':b'/\\\r\r\n* x\n#'+D+b'// */\n','bs_open_nl':b'/\\\n* x\n#'+D+b'// */\n','tri_open':b'/??/\n* x\n#'+D+b'// */\n',
 'def_bs_open_blank':b'#define ZQ /\\ \n* x\n#'+D+b'// */\n','def_bs_open_vt':b'#define ZQ /\\\v\n* x\n#'+D+b'// */\n','def_bs_open_ff':b'#define ZQ /\\\f\n* x\n#'+D+b'// */\n','def_bs_open_crcr':b'#define ZQ /\\\r\r\n* x\n#'+D+b'// */\n',
 'def_tri_open':b'#define ZQ /??/\n* x\n#'+D+b'// */\n',
 'ls':b'// x\xe2\x80\xa8#'+D,'nel':b'// x\xc2\x85#'+D,'nbsp':b'\xc2\xa0#'+D,'zwsp':b'\xe2\x80\x8b#'+D,'bom_mid':b'\xef\xbb\xbf#'+D,'nel1':b'\x85#'+D,'ctrlz':b'\x1a#'+D,'bs1':b'\x08#'+D,'del':b'\x7f#'+D,'esc':b'\x1b#'+D,'bel':b'\x07#'+D,
 'ucn_hash':b'\\u0023'+D,'ucn_pragma':b'#\\u0070ragma pop_macro("N")\n','ucn_br':b'#\\u{70}ragma pop_macro("N")\n','ucn_N':b'#\\N{LATIN SMALL LETTER P}ragma pop_macro("N")\n',
 'splice_name':b'#pra\\\ngma pop_macro("N")\n','splice_name_blank':b'#pra\\ \ngma pop_macro("N")\n',
 'cmt_before':b'/* a */#'+D,'cmt_ml':b'/* a\n*/#'+D,'cmt_mid':b'#/* a\n*/'+D,
 'def_str':b'#define ZQ "/*"\n#'+D+b'// */\n','def_chr':b"#define ZQ '/*'\n#"+D+b'// */\n','def_esc':b'#define ZQ "\\"/*"\n#'+D+b'// */\n','def_L':b'#define ZQ L"/*"\n#'+D+b'// */\n','def_u8':b'#define ZQ u8"/*"\n#'+D+b'// */\n','def_chrq':b"#define ZQ '\"' /* ' \n */\n#"+D,
 'def_raw':b'#define ZQ R"(/*)"\n#'+D+b'// */\n','def_rawq':b'#define ZQ R"("/*)"\n#'+D+b'// */\n','def_u8R':b'#define ZQ u8R"("/*)"\n#'+D+b'// */\n','def_ucR':b'#define ZQ \\u0052"("/*)"\n#'+D+b'// */\n','def_spR':b'#define ZQ R\\\n"("/*)"\n#'+D+b'// */\n','def_xR':b'#define ZQ xR"("/*)"\n#'+D+b'// */\n','def_1R':b'#define ZQ 1R"("/*)"\n#'+D+b'// */\n','def_pR':b'#define ZQ .1e+R"("/*)"\n#'+D+b'// */\n','def_dR':b'#define ZQ $R"("/*)"\n#'+D+b'// */\n','def_uniR':b'#define ZQ \xc3\xa9R"("/*)"\n#'+D+b'// */\n',
 'def_rawd':b'#define ZQ R"a("/*)a"\n#'+D+b'// */\n','def_rawd17':b'#define ZQ R"aaaaaaaaaaaaaaaaa("/*)aaaaaaaaaaaaaaaaa"\n#'+D+b'// */\n','def_rawd16':b'#define ZQ R"aaaaaaaaaaaaaaaa("/*)aaaaaaaaaaaaaaaa"\n#'+D+b'// */\n','def_rawat':b'#define ZQ R"@("/*)@"\n#'+D+b'// */\n','def_rawdol':b'#define ZQ R"$("/*)$"\n#'+D+b'// */\n','def_rawhi':b'#define ZQ R"\xc3\xa9("/*)\xc3\xa9"\n#'+D+b'// */\n','def_rawbt':b'#define ZQ R"`("/*)`"\n#'+D+b'// */\n','def_rawff':b'#define ZQ R"\f("/*)\f"\n#'+D+b'// */\n','def_rawq2':b'#define ZQ R"\'("/*)\'"\n#'+D+b'// */\n','def_rawqq':b'#define ZQ R"" "/*"\n#'+D+b'// */\n',
 'def_rawnl':b'#define ZQ R"(\n#'+D+b')"\n','def_rawnlx':b'#define ZQ R"(a\\\n)" /*)"\n#'+D+b'// */\n','def_rawtri':b'#define ZQ R"(??/\n)"/*)"\n#'+D+b'// */\n','raw_live_if0':b'#if 0\nR"(\n#endif\n#'+D+b'#if 0\n)"\n#endif\n',
 'if0_chr':b"#if 0\n'\"' /*'\n#endif\n#"+D+b'// */\n','if0_str':b'#if 0\n"/*"\n#endif\n#'+D+b'// */\n','if0_rawq':b'#if 0\nR"("/*)"\n#endif\n#'+D+b'#if 0\n// */\n#endif\n','if0_num':b"#if 0\n1'/*'\n#endif\n#"+D+b'// */\n','if0_num2':b"#if 0\n1'a'/*\n#endif\n#"+D+b'// */\n','if0_num3':b"#if 0\n1'0'/*'\n#endif\n#"+D+b'// */\n',
 'def_num':b"#define ZQ 1'0'/*'\n#"+D+b'// */\n','def_num_':b"#define ZQ 1'_'/*'\n#"+D+b'// */\n','def_num_a':b"#define ZQ 1'a'/*'\n#"+D+b'// */\n','def_num_dot':b"#define ZQ .1'0'/*'\n#"+D+b'// */\n','def_num_e':b"#define ZQ 1e+'0'/*'\n#"+D+b'// */\n','def_num_x':b"#define ZQ 0x'0'/*'\n#"+D+b'// */\n',
 'if_has':b'#if __has_include(<x"/*>)\n#endif\n#'+D+b'// */\n','if_has2':b'#if __has_include("x\\"/*")\n#endif\n#'+D+b'// */\n','ifdef_x':b'#ifdef ZQ "/*\n#endif\n#'+D+b'// */\n','else_x':b"#if 1\n#else '/*\n#endif\n#"+D+b'// */\n','endif_q':b"#if 1\n#endif '/*'\n#"+D+b'// */\n','null_x':b"# '/*'\n#"+D+b'// */\n','ident':b'#ident "/*"\n#'+D+b'// */\n','region':b"#pragma region '/*'\n#"+D+b'// */\n','diag':b'#pragma GCC diagnostic ignored "-W/*"\n#'+D+b'// */\n',
 'pr_semi':b'#pragma once\n#'+D,'uprag':b'_Pragma("pop_macro(\\"N\\")")\n','uprag2':b'__pragma(pop_macro("N"))\n','uprag_def':b'#if 1 _Pragma("pop_macro(\\"N\\")")\n#endif\n','impl':b'#include "hd.h" \\\n#'+D,
 'inc_after':b'#include "hd.h" // x \\ \n#'+D,'inc_after_vt':b'#include "hd.h" // x \\\v\n#'+D,
}
for k,b in F.items():
    for e in ('c','cpp'):
        w('k_'+k+'.'+e, top+b+end)
