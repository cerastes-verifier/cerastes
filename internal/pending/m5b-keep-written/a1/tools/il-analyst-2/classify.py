#!/usr/bin/env python3
# Part 2 of T-C: every line of tc-compiler-list.md (A, B, C) and tc-expr-writes.md gets a verdict.
# Verdicts: MOVES (moves the same written thing), VALUE (makes another value: field to 0 by edit Ex),
# LOSE (loses an expression or scope reference: field to 0, M4), NR (not reachable for cerastes).
import re, sys, collections
S = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1'

def rows(path, kind):
    sec = None
    for l in open(path):
        l = l.rstrip('\n')
        if l.startswith('## '):
            sec = l[3:]
            continue
        if not l.startswith('| ') or l.startswith('| site') or l.startswith('|--'):
            continue
        c = [x.strip() for x in l.split('|')[1:-1]]
        if len(c) < 3 or not re.match(r'[\w.]+:\d+', c[0]):
            continue
        yield sec, c

# (file:line) overrides.  value = (verdict, reason)
ov = {}
def add(site_list, verdict, reason):
    for f, ls in site_list:
        for n in ls:
            ov[f'{f}:{n}'] = (verdict, reason)

# ---------------- part A raw copies
add([('expr.c', [5580])], 'VALUE', 'result of __builtin_choose_expr is a copy of the chosen operand: E16')
add([('expr.c', [29991])], 'VALUE', '__real of a real operand copies it (template-argument probe X13: copy, no expression): E16')
add([('expr.c', [31699])], 'MOVES', 'one-argument T(e) hands the operand on; the conversion that follows is explicit and clears in type_change (E2)')
add([('expr.c', [16093])], 'VALUE', '__builtin_addressof of a constant operand: not "&name" (value 3): E16')
add([('expr.c', [28986])], 'MOVES', 'const_cast result; the constant was cast explicitly just before (E2 clears)')
add([('expr.c', [36379, 36405, 36414])], 'MOVES', '?: rescan operands and the error copy; the ?: result is made in do_question_operation (E13)')
add([('expr.c', [46818, 47026, 47049])], 'MOVES', 'postfix loop and scan_expr_full result shuffling')
add([('expr.c', [54990])], 'MOVES', 'operand set from a tpck_param constant (field 0; template only)')
add([('expr.c', [60461])], 'MOVES', 'fold accumulator; a one-element fold hands the element (a pack name, cleared at the name, E10)')
add([('expr.c', [33703, 33710])], 'MOVES', 'comparison rewrite operands; the result is a new computed node')
add([('expr.c', [37508])], 'MOVES', 'saved operand; Microsoft (void)0 quirk, microsoft_mode only (NR for cerastes)')
add([('expr.c', [2072, 12520, 12757, 12762, 12768, 37548, 38293])], 'NR', 'Microsoft property/indexed-property rewrite (ms mode); stock reaches it with --microsoft')
add([('expr.c', [8980, 9106, 9110])], 'MOVES', 'call operand saved / "0(x)" Microsoft ignore_call result (ms mode only); the zero keeps field, harmless or NR')
add([('expr.c', [15488])], 'NR', 'UPC THREADS (upc mode)')
add([('expr.c', [22523])], 'NR', 'stock only (C++/CLI dynamic_cast)')
add([('expr.c', [26366, 27802, 28096, 28172, 29520, 51447])], 'NR', 'C++/CLI only (gcnew, unbox, handle casts, for each)')
add([('exprutil.c', [15258])], 'MOVES', 'scratch copy, negated for the subscript-range warning and never stored')
add([('exprutil.c', [17342])], 'VALUE', '?: result copied from the chosen operand: E13')
add([('exprutil.c', [27770])], 'LOSE', 'raw copy of a template constant that can carry local_expr_ref (template substitution): E17')
add([('exprutil.h', [584])], 'MOVES', 'an_operand::copy_from (rescan), constant copied with all bits')
add([('folding.c', [948])], 'MOVES', 'offset helper copy of an integer-cast pointer; the result is stored by do_padd (E5 clears)')
add([('folding.c', [971])], 'MOVES', 'set_pointer_offset writes the new offset back; do_padd clears after (E5)')
add([('folding.c', [2422])], 'VALUE', 'vector fill from a scalar (vectors refused by cerastes); E2 clears at exit')
add([('il.c', [6292])], 'MOVES', "copy_constant's own body: the M4 guard goes here (E1)")
add([('il.c', [21655, 21659])], 'VALUE', 'raw copy of a ?: arm in template substitution: E17 (M5 ?: and M4)')
add([('il.c', [22767])], 'LOSE', 'raw copy of the other constant before a re-done cast (template): E17')
add([('il.c', [23107])], 'LOSE', 'raw copy of a sizeof-like template constant: scope reference left behind: E17')
add([('interpret.c', [26914])], 'LOSE', 'raw copy into the interpreter; a local_expr_ref would stay set without its entry: E18')
add([('interpret.c', [37363])], 'MOVES', 'element overwritten with the evaluated dynamic init (a computed constant, field 0 by clear_constant)')
add([('decl_spec.c', [6174, 6175, 6178, 6180])], 'MOVES', 'local min/max trackers of the enum range; not IL constants')
add([('decls.c', [14631])], 'MOVES', 'extern "C" linkage string; not a program constant')
add([('lexical.c', [28024])], 'MOVES', 'tpck template-id constant (template only)')
add([('il_to_str.c', [4337, 4355])], 'NR', 'printing only (diagnostics / C generation)')
add([('overload.c', [5623, 5632, 5771, 5809])], 'MOVES', 'enable_if scratch constants, never in the IL')
add([('templates.c', [5281, 5283, 5691, 5693, 11903, 11905, 12060, 12062])], 'MOVES', 'save/restore of the current-token constants around instantiation')

# ---------------- part B copy_constant calls
add([('expr.c', [21646, 53036])], 'NR', 'C++26 reflection')
add([('exprutil.c', [6132, 6905])], 'MOVES', 'operand constant to IL: M9 compare goes here (E20)')
add([('exprutil.c', [10674])], 'MOVES', 'cast_operand_full working copy: implicit carry here (E3); explicit casts cleared by type_change (E2)')
add([('exprutil.c', [8288])], 'MOVES', 'copy_constant_for_operand: the copy that every make_constant_operand uses')
add([('exprutil.c', [10068])], 'MOVES', 'cast_node copies, then folds the cast through type_change (E2 clears explicit ones)')
add([('exprutil.c', [18062])], 'VALUE', 'var_constant_value_full: the value of a named variable: E11')
add([('exprutil.c', [18544])], 'NR', 'UPC')
add([('exprutil.c', [22940, 22982])], 'VALUE', 'glvalue conversion copies the addressed constant, then casts: E12')
add([('exprutil.c', [23153])], 'LOSE', 'glvalue conversion drops the expression: E12/E15')
add([('folding.c', [1241, 1447])], 'VALUE', 'derived-to-base / base-to-derived cast of an address: E6')
add([('folding.c', [1834, 1926])], 'VALUE', 'pointer-to-member base cast: E6')
add([('folding.c', [1667, 2013, 2028, 2088])], 'VALUE', 'pointer/ptm conversion used by type_change_constant_full: E2 (explicit) and E7')
add([('folding.c', [2299])], 'MOVES', 'same-type conversion: keeps the field only if implicit (E2: explicit -> 0)')
add([('folding.c', [2374, 2385])], 'NR', 'C++/CLI boxing')
add([('folding.c', [2448])], 'VALUE', 'vector conversion (refused by cerastes): E2')
add([('folding.c', [2849])], 'MOVES', 'result of the conversion copied back: E2 is placed just before this line')
add([('folding.c', [3464])], 'VALUE', 'vector unary basis: E4 (end of unary_operation)')
add([('folding.c', [3643])], 'VALUE', 'unary plus copies the operand: E4')
add([('folding.c', [4266, 4268, 4273, 4275, 4835, 4837, 4842, 4844])], 'VALUE', 'GNU minimum/maximum returns an operand: E4 (binary_operation exit)')
add([('folding.c', [5479])], 'VALUE', 'pointer arithmetic: E5')
add([('folding.c', [5579])], 'VALUE', '"char*" minus zero: E5')
add([('folding.c', [6015])], 'NR', 'UPC')
add([('folding.c', [6638])], 'VALUE', 'comma returns the second operand: E4')
add([('folding.c', [6853])], 'VALUE', 'field selection on a constant address: E6')
add([('folding.c', [7158, 7311, 7418, 7619, 7657, 7672])], 'MOVES', 'address constant moved while a glvalue/pointer constant is built (the address operators, casts and arithmetic clear at their own sites; 7619 reads a variable: E11)')
add([('folding.c', [7381])], 'VALUE', 'explicit/implicit pointer cast of an address: E7')
add([('folding.c', [7463, 7779])], 'MOVES', 'tagging a template-dependent constant')
add([('folding.c', [11878, 11909, 11916, 11965, 12068])], 'VALUE', 'builtin fold (abs, fabs, ceil ...) copies its argument and may change it: E8 (one clear after 12068)')
add([('folding.c', [12538, 12104, 12625])], 'VALUE', 'element or member read from a constant: E9')
add([('folding.c', [12104])], 'MOVES', 'copy for constexpr evaluation (the interpreter keeps values as bytes)')
add([('interpret.c', [36101])], 'VALUE', 'the interpreter rebuilds an address constant from a stored one: E18')
add([('interpret.c', [36922, 37147, 37497])], 'MOVES', 'interpreter copies a constant node / assertion / dynamic-init constant unchanged (a literal node is the literal; names are cleared at the source)')
add([('interpret.c', [16010, 16330, 19976])], 'NR', 'C++26 reflection')
add([('il.c', [19505, 20040, 21631, 21632, 21633, 21688, 21707, 22812, 22963, 23379, 23384, 23433, 23453, 23464])], 'MOVES', 'template substitution copies; arithmetic on them goes through unary/binary_operation and type_change (E2, E4)')
add([('il.c', [21829])], 'VALUE', 'named variable value in template substitution: E11 (var_constant_value)')
add([('il.c', [6829, 6837, 6842, 6860, 6869, 6917, 6973, 6983, 7034, 7044, 7071, 7147, 7160])], 'MOVES', 'deep copy of the constant tree (field copied per node; the E1 guard drops it where the node had an expression)')
add([('il.c', [24199])], 'MOVES', 'copy of an expression tree with its constants')

# ---------------- part C second level: lines whose source is not just "the constant I was given"
add([('expr.c', [5447])], 'VALUE', 'folded builtin call result: E8')
add([('expr.c', [10380])], 'MOVES', 'template argument constant back into an operand (template)')
add([('expr.c', [20343])], 'VALUE', "_Generic: the chosen association's constant: E16")
add([('expr.c', [30237])], 'VALUE', 'statement expression folded to a constant: E16')
add([('expr.c', [30397])], 'MOVES', 'GNU-mode compound literal as constant (E16 optional clear; same value)')
add([('expr.c', [37509])], 'VALUE', '(void)0 rewritten to the 0 operand (Microsoft only): E16')
add([('expr.c', [12601, 12613, 12734])], 'NR', 'Microsoft property increment')
add([('expr.c', [21691, 41974, 42241, 42256, 52979, 31668])], 'NR', 'C++26 reflection / splicer (41974: scan_identifier of a reflection constant is unread; verify)')
add([('expr.c', [43005, 43246])], 'MOVES', 'function-name / xprefix strings built from const_for_curr_token: E21 must not set the field on the global')
add([('expr.c', [45873, 45893, 45964])], 'MOVES', 'BIRTH of value 1: E21 (+ positions for strings, E20)')
add([('expr.c', [45231, 44986, 44994])], 'MOVES', 'user-defined-literal operands: no mark (M2; refused)')
pass
add([('expr.c', [29919])], 'MOVES', 'make_zero_operand: field 0 (birth of nullptr/__null sets it at 45917/45938 after the call)')
add([('expr.c', [53288])], 'MOVES', 'g++-quirk default argument: same written literal; M9 would clear it (operand repositioned; gpp_mode only)')
add([('exprutil.c', [8749])], 'VALUE', 'named constant (enumerator, template or member constant) to operand: E10')
add([('exprutil.c', [10802])], 'MOVES', 'cast_operand_full result (E3 carry, E2 explicit)')
add([('exprutil.c', [11036])], 'MOVES', 'base-class cast result (cleared in fold_base_class_cast, E6)')
add([('exprutil.c', [16951])], 'MOVES', 'unary result (cleared by E4)')
add([('exprutil.c', [23422])], 'MOVES', 'named value into operand (cleared by E11)')
add([('overload.c', [3256])], 'MOVES', 'named value into operand (cleared by E11)')
add([('overload.c', [12784])], 'MOVES', 'constant under an unneeded selector (s.X): already cleared at the name/value read (E10/E11)')

def verdict(sec, c):
    site, func, kind = c[0], c[1], c[2]
    key = re.match(r'([\w.]+:\d+)', site).group(1)
    f = key.split(':')[0]
    stock = '[stock only]' in site or '[stock only]' in kind
    if key in ov:
        v, r = ov[key]
        return v, r, stock
    if stock and f in ('c_gen_be.c', 'cp_gen_be.c', 'lower_il.c', 'lower_init.c', 'lower_c99.c', 'lower_eh.c', 'inline.c', 'il_to_str.c', 'scope_stk.c'):
        return 'NR', 'back ends / lowering / inlining: compiled only in the stock build (stock reaches it)', stock
    if stock:
        return 'NR', 'compiled only in the stock build (stock reaches it)', stock
    if f == 'il_to_str.c':
        return 'NR', 'printing only (diagnostics / C generation)', stock
    if sec.startswith('A.'):
        return 'MOVES', 'an operand saved, restored or handed to the next stage, constant copied with all bits', stock
    if sec.startswith('B.'):
        if f == 'lexical.c' or f == 'lexical.h' or f == 'symbol_tbl.c':
            return 'MOVES', 'token cache / literal-operator lookup copies; token constants carry no field (birth is in the scanner)', stock
        return 'MOVES', 'copy of a constant unchanged (the E1 guard clears if the source had an expression or a scope reference)', stock
    return 'MOVES', 'hands on the constant it is given (all bits); no value is made here', stock

def emit(path, title, secs=None):
    out = collections.OrderedDict()
    n = 0
    for sec, c in rows(path, None):
        if secs and not any(sec.startswith(s) for s in secs):
            continue
        v, r, stock = verdict(sec, c)
        site = re.match(r'([\w.]+:\d+)', c[0]).group(1)
        f, line = site.split(':')
        key = (sec[0], v, r, f, c[1])
        out.setdefault(key, []).append(line)
        n += 1
    return out, n

if __name__ == '__main__':
    out, n = emit(f'{S}/tables/tc-compiler-list.md', 'compiler list', secs=['A.', 'B.', 'C.'])
    print(f'<!-- {n} compiler-list lines -->')
    cnt = collections.Counter()
    for (sec, v, r, f, fn), ls in out.items():
        cnt[(sec, v)] += len(ls)
    print('Counts: ' + '; '.join(f'{s} {v}: {c}' for (s, v), c in sorted(cnt.items())))
    for sec in 'ABC':
        for v in ('VALUE', 'LOSE', 'NR', 'MOVES'):
            items = [(k, ls) for k, ls in out.items() if k[0] == sec and k[1] == v]
            if not items:
                continue
            print(f'\n#### Part {sec}: {v}')
            byreason = collections.OrderedDict()
            for (s, v_, r, f, fn), ls in items:
                byreason.setdefault(r, []).append(f'{f}:{",".join(ls)} ({fn})')
            for r, places in byreason.items():
                print(f'- **{r}** -- ' + '; '.join(places))
    # sanity: overrides that matched nothing
    seen = set()
    for sec, c in rows(f'{S}/tables/tc-compiler-list.md', None):
        seen.add(re.match(r'([\w.]+:\d+)', c[0]).group(1))
    miss = [k for k in ov if k not in seen]
    print(f'\n<!-- overrides matching no list line: {miss} -->', file=sys.stderr)
