#!/usr/bin/env python3
"""torows.py TSV...: assigns every constant of T-V to a row of T-O (tables/to.md) by its shape, and prints per row the
constants, the files and examples; a constant that no rule matches is printed as UNASSIGNED."""
import collections, re, sys

LIT = re.compile(r'^(lit-int|lit-float|lit-char|lit-bool|lit-str|lit-null|paren-lit)$')


def row_of(f):
    ck, ty, flags, pos, hold, ops, tc, text = f[3], f[4], f[5].split(','), f[6], f[7], f[8], f[9], f[10]
    if ck == 'ck_template_param':
        return 'TMPL (prototype instantiation; templates are not verified)'
    if ck == 'ck_string':
        if 'not-a-literal' in flags:
            if 'init(' in hold:
                return 'R-FNAME (function-name variable)'
            if hold == 'address-target':
                return 'R-BFILE (address target of a source-position builtin)'
            return 'UNASSIGNED string not-a-literal ' + hold
        if hold == 'static-assert.string_literal':
            return 'R-SAMSG (static_assert message)'
        if hold == 'attribute-arg':
            return 'R-ATTRSTR (attribute string argument)'
        return 'R-STR (string literal)'
    if ck == 'ck_aggregate':
        return 'R-AGG (container)'
    if ck == 'ck_designator':
        return 'R-DESIG'
    if ck == 'ck_dynamic_init':
        return 'R-DYN (run-time element)'
    if ck == 'ck_init_repeat':
        return 'R-REPEAT'
    if ck == 'ck_address':
        return 'R-ADDR (bare address constant)'
    if ck == 'ck_ptr_to_member':
        return 'R-PTM'
    if ck not in ('ck_integer', 'ck_float'):
        return 'UNASSIGNED ' + ck
    if pos == 'sys+macro' and hold.startswith('exception-specification'):
        return 'R-SYSNX (noexcept(true) of a system header, not a verified position)'
    if 'implicit_aggr_element' in flags and 'zero' in flags:
        return 'R-OMITTED (omitted member, no initializer)'
    if 'explicit_cast_applied' in flags and 'zero' in flags and ck == 'ck_integer' and pos.startswith('own') \
            and text.endswith('}'):
        return 'R-VALCAST (int{}, E{}: a value initialization spelled as a cast)'
    if 'nullptr_keyword' in flags:
        return 'R-NULLPTR'
    if 'null_keyword' in flags:
        return 'R-NULL (__null)'
    if 'is_named_constant_definition' in flags:
        if 'has_init' not in flags:
            return 'R-ENUMIMPL (enumerator without initializer)'
        if pos.endswith('-noend'):
            return 'R-ENUMCONV (literal of another type, converted)'
        return 'R-ENUMEXPL (enumerator defined by one literal)'
    if 'named' in flags:
        return 'R-NAMEUSE (an enumerator as a whole initializer or case label: a bare copy that carries its name)'
    if pos.startswith('none'):
        if hold == 'element':
            if 'zero' in flags:
                return 'R-OMITTED (omitted member, no initializer)' if 'implicit_aggr_element' in flags else \
                    'R-VALINITELEM ({} of a member in a braced list)'
            return 'R-FOLDELEM (element of a folded aggregate that has an expression)'
        if 'zero' in flags and ('init(dynamic-init)' in hold or hold == 'init(variable)'):
            return 'R-VALINIT ({} of a scalar)'
        if 'zero' in flags and 'statement.expr' in ops and ',' not in ops and 'explicit_cast_applied' not in flags:
            return 'R-MAINRET (the return added to main)'
        if 'zero' in flags and 'explicit_cast_applied' in flags:
            return 'R-VALCAST (int{}, E{}: a value initialization spelled as a cast)'
        if 'eok_padd' in ops and 'zero' not in flags:
            return 'R-RFOR (end of a range-based for over an array)'
        if 'zero' in flags:
            return 'R-VALINIT ({} of a scalar)'
        return 'UNASSIGNED integer none %s %s %s' % (hold, ops, ','.join(flags))
    if hold == 'static-assert.condition':
        return 'R-SACOND (static_assert condition, C)'
    if hold == 'no-referrer':
        return 'R-ORPHAN (held by nothing)'
    if pos.startswith('own') or pos.startswith('sys'):
        return 'R-MACLIT (literal through a macro)' if '+macro' in pos else 'R-LIT (written literal)'
    return 'UNASSIGNED ' + ck + ' ' + pos


def main():
    rows = collections.OrderedDict()
    for fn in sys.argv[1:]:
        for line in open(fn, errors='replace'):
            f = line.rstrip('\n').split('\t')
            if f[0] != 'K':
                continue
            r = row_of(f)
            e = rows.setdefault(r, {'n': 0, 'files': set(), 'ex': [], 'text': collections.Counter()})
            e['n'] += 1
            e['files'].add(f[1])
            e['text'][f[9]] += 1
            name = f[1].split('/tests/')[-1].split('/doc/')[-1]
            if len(e['ex']) < 2 and not any(x.split(':')[0] == name for x in e['ex']):
                e['ex'].append('%s:%s' % (name, f[12].split(':')[1] if ':' in f[12] else '?'))
    print('| row | constants | files | source-text classes | examples |')
    print('|---|---|---|---|---|')
    for r, e in sorted(rows.items()):
        print('| %s | %d | %d | %s | %s |' % (r, e['n'], len(e['files']),
                                           ' '.join('%s:%d' % x for x in e['text'].most_common(4)), '; '.join(e['ex'])))


if __name__ == '__main__':
    main()
