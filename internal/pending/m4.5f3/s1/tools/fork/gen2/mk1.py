import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from lib import build
DNA = r'attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here'
NOENT = r'attribute\s+does\s+not\s+apply\s+to\s+any\s+entity'
EXP = r'expected\s+a\s+declaration'
def cases(c):
    v = '' if not c else 'void'
    P = '(void)' if c else '()'
    return [
 ('The kept tokens of the argument are not an argument: on a declaration.', '[[edg::r_ghost(int g)]] int y1; // E:' + DNA),
 ('On a class.', 'struct [[edg::r_ghost(int g)]] S2 { }; // E:' + DNA),
 ('On a class definition in front of the declaration.', '[[edg::r_ghost(int g)]] struct S3 { }; // E:' + NOENT),
 ('On a parameter.', 'void f4(int x, [[edg::r_ghost(int g)]] int p); // E:' + DNA),
 ('On a function.', '[[edg::r_ghost(void lem() { })]] void f5(void); // E:' + DNA),
 ('After the parameter list of a function.', 'void f6(void) [[edg::r_ghost(int g)]]; // E:' + DNA),
 ('On a statement that is not a null statement.', 'void f7(int x) {\n  [[edg::r_ghost(x = 1)]] x = 2; // E:' + DNA + '\n}'),
 ('On a typedef.', '[[edg::r_ghost(typedef int T)]] typedef int U8; // E:' + DNA),
 ('The tokens stop at the right parenthesis that closes the argument list, whatever nests in them.', '[[edg::r_ghost(f(a, (b)) [c] {d; (e)})]] int y9; // E:' + DNA + '\nint ok9;'),
 ('No tokens.', '[[edg::r_ghost()]] int y10; // E:' + EXP),
 ]
build('GH-spec-only-signature', '.sft.cpp', '--c++20', cases(False),
      '[GH #?] The signature code D of a registered attribute: the argument is spec-only code, kept as tokens',
      ['// A registered attribute whose signature is "(D)" (the test attribute edg::r_ghost) keeps the tokens of its',
       '// argument.  Nothing scans them yet where the attribute is on a declaration, a class, a parameter, a function',
       '// or a statement that is not a null statement: the attribute does not apply there.  Every case has its own',
       '// diagnostic at its own line.'])
build('GH-spec-only-signature-c', '.sft.c', '--c23', cases(True),
      '[GH #?] The signature code D of a registered attribute in C: the argument is spec-only code',
      ['// The same as GH-spec-only-signature in C23.'])
