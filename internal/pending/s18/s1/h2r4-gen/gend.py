# rule (D): one header, one .c file; every pair (header type, primary type) x place x header form x primary form
import os,itertools,sys
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'g'); os.system(f'rm -rf {P}/d; mkdir -p {P}/d')
E='enum e { A = 0, B = 1 };\n'; N='enum n { M = -1, O = 0 };\n'; G='enum g { GA = 0, GB = 1, GZ = 7 };\n'
# (name, prelude in header, header type, primary type, same?)   '@' is the declarator
T=[('ue',E,'unsigned @','enum e @'),('eu',E,'enum e @','unsigned @'),('in',N,'int @','enum n @'),('ni',N,'enum n @','int @'),
('upep',E,'unsigned *@','enum e *@'),('epup',E,'enum e *@','unsigned *@'),('cup',E,'const unsigned *@','const enum e *@'),('uppepp',E,'unsigned **@','enum e **@'),
('uae',E,'unsigned @[]','enum e @[]'),('uae4',E,'unsigned @[4]','enum e *@'),('uam',E,'unsigned @[2][3]','enum e @[2][3]'),('rowue',E,'unsigned (*@)[3]','enum e (*@)[3]'),
('row',E,'int (*@)[]','int (*@)[5]'),('rowr',E,'int (*@)[5]','int (*@)[]'),('rowp',E,'int (**@)[]','int (**@)[5]'),('rrow',E,'int (*@[2])[]','int (*@[2])[5]'),
('fpu',E,'void (*@)(unsigned)','void (*@)(enum e)'),('fpr',E,'unsigned (*@)(void)','enum e (*@)(void)'),('fprow',E,'void (*@)(int (*)[])','void (*@)(int (*)[5])'),
('fpfp',E,'void (*@)(void (*)(unsigned))','void (*@)(void (*)(enum e))'),('fnu',E,'void @(unsigned)','void @(enum e)'),
('tdue','typedef unsigned mode;\n'+E,'mode @','enum e @'),('tdet','typedef enum e2 { A2 = 0, B2 = 1 } mode;\n','unsigned @','mode @'),('tof',E,'typeof(1U) @','typeof(A) @'),('tofe',E+'extern enum e zz;\n','unsigned @','typeof(zz) @'),
('u8',E,'unsigned char @','unsigned @'),('lng',E,'long @','long long @'),('ulsz','#include <stddef.h>\n','unsigned long @','size_t @'),
('volp',E,'volatile unsigned *@','volatile enum e *@'),('atomp',E,'_Atomic unsigned *@','_Atomic enum e *@'),('atomq',E,'unsigned *@','_Atomic unsigned *@'),('atomt',E,'unsigned *@','_Atomic(unsigned) *@'),
('bit',E,'_BitInt(8) @','_BitInt(9) @'),('bitp',E,'_BitInt(8) *@','_BitInt(9) *@'),('chp',E,'char *@','signed char *@'),('constp',E,'int *@','const int *@'),('enum2',E+G,'enum e @','enum g @'),('enum2p',E+G,'enum e *@','enum g *@'),
('stu',E,'struct q { unsigned k; } *@','struct q *@'),('restp',E,'int *@','int *restrict @'),('constv',E,'int @','const int @'),('voidp',E,'void *@','char *@'),('fpn',E,'void (*@)(int)','_Noreturn void (*@)(int)'),
('fpell',E,'void (*@)(int)','void (*@)(int, ...)'),('fpcq',E,'void (*@)(int)','void (*@)(const int)'),('arrq',E,'int @[4]','const int @[4]'),('stat',E,'int @[4]','int @[static 4]'),('vla',E,'int (*@)[5]','int (*@)[*]')]
def d(t,n): return t.replace('@',n)
def fnret(t,n,ps): return t.replace('@',f'{n}({ps})')
req=' CERASTES_REQUIRES(true)'
def body(res): return '{ }' if res=='void' else None
cases=[]
for (n,pre,h,c) in T:
    isarr='@[' in h or '@(' in h
    # place: parameter
    for place in ('p1','p2','fpp'):
        def ps(t,nm='v'):
            return {'p1':d(t,nm),'p2':'int w, '+d(t,nm),'fpp':'void (*cb)('+d(t,'')+')'}[place]
        for ann in ('',req):
            H={'proto':f'void take({ps(h)}){ann};\n','twice':f'void take({ps(h)}){ann};\nvoid take({ps(h)});\n','td':f'typedef void fn({ps(h)});\nfn take{ann};\n','tof':f'void take0({ps(h)});\ntypeof(take0) take{ann};\n'}
            for hf,ht in H.items():
                if hf!='proto' and place!='p1': continue
                C={'def':f'void take({ps(c)}) {{ }}\n','redecl':f'void take({ps(c)});\nvoid take({ps(h)}) {{ }}\n','after':f'void take({ps(h)}) {{ }}\nvoid take({ps(c)});\n',
                   'only':f'void take({ps(c)});\nint main(void) {{ return 0; }}\n','block':f'int main(void) {{ void take({ps(c)}); return 0; }}\n','td':f'typedef void cn({ps(c)});\ncn take;\nvoid take({ps(h)}) {{ }}\n',
                   'static':None}
                for cf,ct in C.items():
                    if ct is None: continue
                    if hf!='proto' and cf not in('def','redecl'): continue
                    cases.append((f'{n}-{place}-{"r" if ann else "n"}-{hf}-{cf}',pre+ht,ct))
    if not isarr:
        for ann in ('',req):
            ht=fnret(h,'get','void')+ann+';\n'
            for cf,ct in (('only',fnret(c,'get','void')+';\nint main(void) { return 0; }\n'),('tdef','typedef '+fnret(c,'cn','void')+';\ncn get;\nint main(void) { return 0; }\n'),('block','int main(void) { '+fnret(c,'get','void')+'; return 0; }\n')):
                cases.append((f'{n}-res-{"r" if ann else "n"}-proto-{cf}',pre+ht,ct))
    # variables
    if '@(' not in h:
        for cf,ct in (('ext','extern '+d(c,'var')+';\nint main(void) { return 0; }\n'),('def',d(c,'var')+';\nint main(void) { return 0; }\n'),('block','int main(void) { extern '+d(c,'var')+'; return 0; }\n')):
            cases.append((f'{n}-var-n-proto-{cf}',pre+'extern '+d(h,'var')+';\n',ct))
# the two-header forms
    if '@(' not in h:
        cases.append((f'{n}-hh',pre+f'void take({d(h,"v")});\nvoid take({d(c,"v")});\n','int main(void) { return 0; }\n'))
for (n,h,c) in cases:
    os.makedirs(f'{P}/d/{n}'); open(f'{P}/d/{n}/h.h','w').write('#include <cerastes.h>\n'+h); open(f'{P}/d/{n}/a.c','w').write('#include "h.h"\n'+c)
print(len(cases))
