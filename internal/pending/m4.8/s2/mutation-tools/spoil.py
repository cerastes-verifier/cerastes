#!/usr/bin/env python3
"""What happens if a row is LOST in a program that breaks it: on the Viper of a `verified` test, spoil the state directly before the row R, so
that R must fail; then drop R (or apply the unit's mutant) and see what still reports.

    spoil.py build      writes vpr/<name>.vpr and plan.json (local, no Silicon)
    spoilrun.py         (in the mutation run's container) writes runs.json
    spoil.py table      reads runs.json and writes pilot.tsv and detail.txt

A result is a statement about the lost row on a spoiled Viper text, never about the tool.

Spoils: `all` takes away everything the row asks about; `part` leaves 1023/1024 of what the row asks, so that the row fails by a small part."""
import collections
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
W = HERE.parents[4]
S = W / 'build/m4.8/s2'
sys.path.insert(0, str(HERE.parent))
sys.path.insert(1, str(W / 'scripts'))
import bymessage as bm  # noqa: E402
import viper_mutate as vm  # noqa: E402

VPR = W / 'build/m4.8/s1/base/vpr'


def less(amount: str) -> str:
    return f'(1023 * {amount}) / 1024'


def drain(place: str, keep: str = '') -> str:
    return f'exhale acc({place}, perm({place}))' if not keep else f'exhale acc({place}, perm({place}) - {less(keep)})'


def shares(place: str, amount: str) -> dict:
    return {'all': [drain(place)], 'part': [drain(place, amount)]}


def range_shares(lit: str, size: int, field: str, amount: str) -> dict:
    head = (f'exhale forall k: Int :: {{ loc(block_of({lit}), k) }} ((offset_of({lit}) <= k) && (k < (offset_of({lit}) + {size}))) ==> '
            f'acc(loc(block_of({lit}), k).{field}, ')
    place = f'loc(block_of({lit}), k).{field}'
    return {'all': [f'{head}perm({place}))'], 'part': [f'{head}perm({place}) - {less(amount)})']}


def slot_share(lit: str, field: str, amount: str) -> list[str]:
    """one slot at a named index (the first), a sliver below what the row asks"""
    place = f'loc(block_of({lit}), offset_of({lit})).{field}'
    return [f'exhale acc({place}, perm({place}) - {less(amount)})']


def through(place: str, keep: str) -> list[str]:
    amount = f'perm({place}) - {less(keep)}' if keep else f'perm({place})'
    return ['var sp_amount: Perm', f'sp_amount := {amount}', f'exhale acc({place}, sp_amount)']


def past(ref: str, offset: str) -> list[str]:
    return [f'{ref} := loc(block_of({ref}), {offset})']


DROP = ('drop',)
FIRST = ('variant', 'conjunct-dropped', 'first conjunct')
WIDEN = ('variant', 'bound-widened', 'right operand')

A, P = 'v_a__0', 'p_pp__0.v_ptr_struct_0_S'
TREE = f'loc(member({A}, 0), 0).v_ptr_struct_0_tree'
STATIC = 'loc(GB_slot__s__0(), 0).d_int'

# (unit number of the report, uid, test, mode, R's Viper line, lost by, spoils, lines of the head replaced, what is spoiled)
ENTRIES = [
    (1, '043b1290a7d0', 'tests/memory/fnptr_ct_static_handed.c', 'c23', 109, DROP, shares(STATIC, 'write'), {},
     'the init-flag share of the static local'),
    (2, '264bc970c0da', 'tests/memory/struct_pointer_cell.c', 'c23', 70, FIRST,
     {'all': past(P, f'len(block_of({P})) + 1')}, {}, 'the returned field pointer: past one past the end'),
    (3, '2e950db17a0a', 'tests/memory/range_call_borrowed.c', 'c23', 60, FIRST,
     {'all': []}, {'requires 0 <= p_n__1': ''}, 'a formal: no statement can change it; the `requires 0 <= n` taken out, so 0 <= n is not known'),
    (4, '33446b87d714', 'tests/memory/const_conv_lit_cast_char.c', 'c23', 74, DROP, {'all': through('lvloc(block_of(LIT_1())).lv', ''), 'part': through('lvloc(block_of(LIT_1())).lv', '(write / 2)')}, {},
     'the liveness share of the literal'),
    (5, '3571c825e694', 'tests/memory/lit_equal3_offsets.c', 'c++20', 362, DROP, range_shares('LIT_1()', 6, 'd_schar', '(write / 5)'), {},
     'the init-flag shares of the literal'),
    (6, '379fc12003bb', 'tests/memory/range_callee_keeps.c', 'c23', 59, DROP, {'all': [f'v_p__0 := null']}, {}, 'the pointer: null'),
    (7, '4eb1676ac432', 'tests/memory/pred_walk_reopened_empty.c', 'c23', 121, DROP, {'all': [drain('P_nodes__1(v_n__1)')]}, {},
     'the predicate instance'),
    (8, '5fe3f1f47dd8', 'tests/memory/heldgroup_lend_two_literals.c', 'c23', 150, DROP, range_shares('LIT_2()', 4, 'v_schar', '(write / 3)'), {},
     'the value shares of the literal'),
    (9, '6ec499dc362e', 'tests/memory/cell_conditional_target.c', 'c23', 90, DROP, {'all': ['v_s__7 := t__1']}, {}, 'the pointer: the other object'),
    (10, '72b5058364f1', 'tests/memory/init_noreturn.c', 'c23', 56, WIDEN, {'all': past('v_x__1', '(-1)')}, {}, 'the pointer: offset -1'),
    (11, '823e311681ec', 'tests/memory/lit_empty.c', 'c++20', 166, DROP, range_shares('LIT_1()', 1, 'd_schar', '(write / 3)'), {},
     'the init-flag shares of the literal'),
    (12, '97bd99d387f9', 'tests/memory/pred_rec_null_instances.c', 'c23', 57, FIRST, {'all': past('res', 'len(block_of(res)) + 1')}, {},
     'the returned pointer: past one past the end'),
    (15, 'b9abd147b5fa', 'tests/memory/struct_array_loop_moved_member.c', 'c23', 110, FIRST, {'all': past('v_c__1', '(-1)')}, {},
     'the pointer: offset -1'),
    (16, 'c489b45eaa5d', 'tests/memory/const_conv_lit_cast_char.c', 'c23', 73, DROP, range_shares('LIT_1()', 4, 'd_schar', '(write / 2)'), {},
     'the init-flag shares of the literal'),
    (17, 'c61cce3f9d6e', 'tests/memory/own_tree_loop_two_instances.c', 'c23', 59, DROP,
     {'all': [f'if ({A} != null) {{ {drain(TREE)} }}'], 'part': [f'if ({A} != null) {{ {drain(TREE, "write")} }}']}, {},
     "the value share of the tree node's first field"),
    (18, 'cfa4e5b25fd9', 'tests/memory/own_tree_loop_two_instances.c', 'c23', 186, DROP, shares(f'PL_tree__0({A})', 'write'), {},
     'the predicate instance'),
    (19, 'd5595cd4dc26', 'tests/memory/const_mem_lend_named.c', 'c23', 105, DROP, {'all': past(A, f'len(block_of({A})) + 1')}, {},
     'the pointer: past one past the end'),
]

# rows that no state can make fail: no run
TRUE_BY_EVALUATION = [
    (13, 'a5afafca4daa', 'the row reads `!(x == null) ==> (x != null)`'),
    (14, 'a931eec61f60', 'the row reads `perm(lv) >= (a < perm(lv) ? a : perm(lv)) / 2`: the right side is at most perm(lv) / 2'),
]


# the slivers of one slot, for the literals' quantified rows (beside the whole range, measured first)
SLOTS = {5: slot_share('LIT_1()', 'd_schar', '(write / 5)'), 8: slot_share('LIT_2()', 'v_schar', '(write / 3)'),
         11: slot_share('LIT_1()', 'd_schar', '(write / 3)'), 16: slot_share('LIT_1()', 'd_schar', '(write / 2)')}

# the operation a row belongs to: (first line, last line) of the rows before it that are dropped together (every user row in that span; `same`:
# only those of R's (file, C line, column)), and the line before which the operation stands (`assert false` goes there)
# statements set before an earlier line, part of the spoil: the tree held unfolded, so that the branch that folds it back runs (null control too)
BEFORE = {17: (53, [f'unfold acc(PL_tree__0({A}), write)'])}
# lines of a row that is written as `if (!cond) { assert false }`: dropped with the rows of the operation
BLOCKS = {15: (113, 118)}
OPS = {1: (105, 115, 116, False, 'the call of the implementation'), 2: (64, 76, 77, False, 'the return'), 3: (60, 63, 64, False, 'the return'),
       4: (72, 74, 75, False, 'the return'), 5: (361, 373, 374, False, 'the return'), 6: (59, 73, 74, False, 'the call of `give`'),
       7: (119, 123, None, False, 'the end of the loop body (invariant preserved)'), 8: (147, 161, 162, False, 'the return'),
       9: (90, 90, 93, False, 'the store'), 10: (55, 64, 65, False, 'the call of `bail`'), 11: (165, 168, 169, False, 'the return'),
       12: (57, 61, 62, False, 'the return'), 15: (108, 118, 119, False, 'the loop entry'), 16: (72, 74, 75, False, 'the return'),
       17: (55, 116, 117, True, 'the loop entry'), 18: (129, 192, 193, True, 'the end of the loop body (invariant preserved)'),
       19: (95, 120, 121, False, 'the call of `bump`')}
# nothing native behind by kind (forming an address, unsequenced): not spoiled further
NOT_SPOILED = {6: 'forming `&p[i]` with `p` null', 9: 'unsequenced modification and access'}


def user_lines(e) -> dict[int, set]:
    out: dict[int, set] = {}
    for raw in (VPR / f'{e[2]}.{e[3]}.vpr.map').read_text().split('\n'):
        f = raw.split('\t')
        if raw and f[2] != 'internal':
            out.setdefault(int(f[0]), set()).add((f[3], f[4], f[5]))
    return out


def operation_rows(e, lines: list[str]) -> list[int]:
    unit, n = e[0], e[4]
    lo, hi, _op, same, _what = OPS[unit]
    at = user_lines(e)
    rows = [i for i in range(lo, hi + 1) if i in at and lines[i - 1].lstrip().startswith('assert ') and (not same or at[i] & at[n])]
    assert n in rows, (unit, n, rows)
    return rows


def operation_line(e, lines: list[str]) -> int:
    unit, n = e[0], e[4]
    op = OPS[unit][2]
    if op is not None:
        return op
    depth = 0
    for i in range(n, len(lines) + 1):
        for c in lines[i - 1]:
            depth += c == '{'
            depth -= c == '}'
            if depth < 0:
                return i
    raise AssertionError(unit)


# read from the runs by hand (the reason of each B report), per pilot unit
NATIVE = 'native behind'
VERDICTS = {
    1: (NATIVE, 'the precondition of the called implementation names the static local\'s flag; sliver and whole share'),
    2: (NATIVE, 'the method\'s `ensures` names the pointer\'s offsets'),
    3: (NATIVE, 'the method\'s `ensures 0 <= n`; a formal, spoiled by taking its `requires` out: not a mechanical spoil'),
    4: (NATIVE, 'the method\'s `ensures` names the literal\'s liveness share; sliver and whole share'),
    5: (NATIVE, 'folded with 11 and 16; one slot, sliver: `ensures`. The whole-range spoils are NOT MEASURED (limit), as is `lost alone`'),
    6: ('needs a test', 'forming an address: not a spoil to rely on (a call\'s precondition reports, about the formed pointer, not `p != null`)'),
    7: (NATIVE, 'Silicon\'s precondition of the pure function at the loop\'s `decreases` line names the instance (not the `invariant` line)'),
    8: (NATIVE, 'the method\'s `ensures` names the literal\'s value shares; one slot and whole range'),
    9: ('needs a test', 'unsequenced: with the row lost the spoiled text VERIFIES'),
    10: (NATIVE, 'the callee\'s precondition names the offset condition'),
    11: (NATIVE, 'folded with 5 and 16; the method\'s `ensures` names the flag share; sliver and whole'),
    12: ('internal row only', 'only an `internal` assert of the encoder (\'the pointer a function returns\') reports; without it no native clause does'),
    13: ('C cannot reach', 'true by evaluation'),
    14: ('C cannot reach', 'true by evaluation (this form of the row)'),
    15: (NATIVE, 'the loop\'s `invariant` (on entry) names the offsets; the row\'s own `if` blocks dropped with it'),
    16: (NATIVE, 'folded with 5 and 11; the method\'s `ensures` names the flag share; sliver and whole'),
    17: (NATIVE, 'the `fold` of the tree names the field; in a verified program the branch is dead, so the tree is unfolded first'),
    18: (NATIVE, 'the `invariant` (preserved) names the instance; sliver and whole'),
    19: ('not shown', 'the callee\'s precondition reports a permission of the pointee (lost with the moved pointer), not the offset condition R asks'),
}


def text_of(e) -> list[str]:
    return (VPR / f'{e[2]}.{e[3]}.vpr').read_text().split('\n')


def head_edits(lines: list[str], line: int, edits: dict) -> list[str]:
    """The lines of the method's head that hold exactly a key of `edits` are replaced (a comment: the numbering stays)."""
    out = list(lines)
    head = max(i for i in range(line) if lines[i].startswith('method'))
    for text, new in edits.items():
        at = [i for i in range(head, line) if lines[i].strip() == text]
        assert len(at) == 1, (text, at)
        out[at[0]] = '  // spoil: ' + text if not new else '  ' + new
    return out


def lost_line(lines: list[str], n: int, how) -> str:
    if how[0] == 'drop':
        return '  // dropped'
    ind, kw, body = vm.CHECK_LINE_RE.match(lines[n - 1]).groups()
    found = [new for cls, desc, new in vm.body_variants(body, ind, kw) if cls == how[1] and how[2] in desc]
    assert found, (n, how)
    return found[0]


def build() -> int:
    out = HERE / 'vpr'
    out.mkdir(exist_ok=True)
    plan = []
    for e in ENTRIES:
        unit, uid, test, mode, n, how, spoils, edits, what = e
        lines = text_of(e)
        rows = operation_rows(e, lines)
        lo, hi = OPS[unit][0], OPS[unit][1]
        block = list(range(BLOCKS[unit][0], BLOCKS[unit][1] + 1)) if unit in BLOCKS else []
        # every `assert` of the span, the internal ones too
        bare = [i for i in range(lo, hi + 1) if lines[i - 1].lstrip().startswith('assert ')]
        before = BEFORE.get(unit)

        def add(name, body, stmts, pre, **more):
            """`body`: the text with the numbering of the unspoiled one; `stmts`: set before R; the tags name each new line's old one."""
            text, tags = [], []
            for i, x in enumerate(body, start=1):
                ind = x[:len(x) - len(x.lstrip())]
                extra = []
                if pre and before and i == before[0]:
                    extra += [(t, 'spoil') for t in before[1]]
                if i == n:
                    extra += [(t, 'false' if t == 'assert false' else 'spoil') for t in stmts]
                for t, tag in extra:
                    text.append(ind + t)
                    tags.append(tag)
                text.append(x)
                tags.append(i)
            (out / f'{name}.vpr').write_text('\n'.join(text))
            plan.append({'name': name, 'unit': unit, 'line': n, 'tags': tags, **more})

        def dropped(body, which):
            return ['  // dropped' if i + 1 in which else x for i, x in enumerate(body)]

        kinds = dict(spoils)
        if unit in SLOTS:
            kinds['slot'] = SLOTS[unit]
        for kind, stmts in kinds.items():
            spoiled = head_edits(lines, n, edits) if edits else list(lines)
            with_row = list(spoiled)
            with_row[n - 1] = lost_line(spoiled, n, how)
            none_of = dropped(spoiled, rows + block)
            add(f'u{unit:02d}-{kind}-control', spoiled, stmts, True, kind=kind, arm='control')
            add(f'u{unit:02d}-{kind}-lost', with_row, stmts, True, kind=kind, arm='lost')
            add(f'u{unit:02d}-{kind}-backstop', none_of, stmts, True, kind=kind, arm='backstop')
            add(f'u{unit:02d}-{kind}-live', none_of, stmts + ['assert false'], True, kind=kind, arm='live')
            add(f'u{unit:02d}-{kind}-bare', dropped(spoiled, bare + block), stmts, True, kind=kind, arm='bare')
        add(f'u{unit:02d}-null', dropped(lines, rows + block), [], True, kind='', arm='null')
        add(f'u{unit:02d}-base', list(lines), [], False, kind='', arm='base')
    (HERE / 'plan.json').write_text(json.dumps(plan))
    print(f'{len(plan)} texts')
    return 0


def table() -> int:
    runs = json.loads((HERE / 'runs.json').read_text())
    plan = {p['name']: p for p in json.loads((HERE / 'plan.json').read_text())}
    maps = bm.Maps(VPR)
    origins = bm.read_origins(S / 'origin/origins.tsv', {(e[2], e[3]) for e in ENTRIES})
    entry = {e[0]: e for e in ENTRIES}
    detail = []

    def reports(name) -> list:
        """[(Viper line of the unspoiled text, what it is, Silicon's text)] of one run; line 0: a spoil statement, -1: the `assert false`."""
        p, run = plan[name], runs[name]
        e = entry[p['unit']]
        lines, rows = text_of(e), maps.rows(e[2], e[3])
        out = []
        for x in run['errors']:
            tag = p['tags'][x['line'] - 1]
            message = re.sub(r' \([^()]*@\d+\.\d+(--\d+\.\d+)?\)', '', x['message'])
            if tag == 'false':
                out.append((-1, 'the `assert false`', message))
                continue
            if tag == 'spoil':
                out.append((0, 'the spoil statement itself', message))
                continue
            n = tag
            vid = vm.viper_id_of(x['message'])
            hit = [m for m in rows.get(n, []) if m.viper_id == vid] or rows.get(n, [])
            statement = lines[n - 1].strip()
            word = statement.split(' ', 1)[0]
            call = re.match(r'(?:[\w, ]+:= )?(\w+)\(', statement)
            if call and word not in ('assert', 'exhale', 'inhale', 'ensures', 'requires', 'invariant', 'fold', 'unfold'):
                word = 'call of ' + call.group(1)
            origin = origins.get((e[2], e[3], n), ('',))[0].replace('lower.cpp:', '')
            user = [m for m in hit if m.category != 'internal']
            what = f'row {origin} {user[0].category}' if user else f'native `{word}`'
            out.append((n, what, message))
            detail.append(f"{name} V{n}: {x['message'][:300]}\n    {statement[:300]}")
        return sorted(set(out))

    def ran(name) -> str:
        r = runs[name]
        return 'NOT MEASURED' if r['problem'] and not r['errors'] else ('V' if r['verified'] else 'N')

    def brief(found, clip=170) -> str:
        return ' ++ '.join(f'V{n} {what}: {message[:clip]}' for n, what, message in found) or '-'

    units = {line.split('\t')[0]: line.split('\t') for line in (S / 'lane-m/peel2/pilot/peel-units.tsv').read_text().split('\n') if line}
    head = ['unit', 'folded', 'uid', 'origin', 'class', 'test V', 'operation', 'what is spoiled', 'spoil', 'A control', 'lost alone',
            'B all rows of the operation dropped', 'B live (assert false)', 'C null', 'lost alone: what reports', 'B: what reports',
            'B with the internal asserts dropped too', 'what reports', 'verdict', 'what stands behind']
    out = []
    folded = {5: '31204', 11: '31204', 16: '31204'}
    for e in ENTRIES:
        unit, uid, test, mode, n, _how, spoils, _edits, what = e
        u = units[uid]
        kinds = list(spoils) + (['slot'] if unit in SLOTS else [])
        null = ran(f'u{unit:02d}-null')
        for kind in kinds:
            name = f'u{unit:02d}-{kind}-'
            control = reports(name + 'control')
            a = 'R reports' if any(v == n for v, _w, _m in control) else ran(name + 'control') + ', R does not report'
            lost, back, live = ran(name + 'lost'), ran(name + 'backstop'), reports(name + 'live')
            out.append([str(unit), folded.get(unit, str(unit)), uid, u[1], u[2], f'{test}.{mode} V{n}', OPS[unit][4], what, kind, a, lost, back,
                        'reported' if any(v == -1 for v, _w, _m in live) else 'NOT reported', 'verifies' if null == 'V' else null,
                        brief(reports(name + 'lost')), brief(reports(name + 'backstop')), ran(name + 'bare'), brief(reports(name + 'bare'))])
    out.sort(key=lambda r: (int(r[0]), r[8]))
    for unit, uid, why in TRUE_BY_EVALUATION:
        u = units[uid]
        out.append([str(unit), str(unit), uid, u[1], u[2], '-', '-', why, '-', 'cannot fail'] + ['-'] * 8)
    for r in out:
        r += list(VERDICTS[int(r[0])])
    (HERE / 'pilot.tsv').write_text(''.join('\t'.join(r) + '\n' for r in [head] + out))
    (HERE / 'detail.txt').write_text('\n'.join(detail) + '\n')
    one = {folded.get(u, str(u)): v for u, (v, _why) in VERDICTS.items()}
    print(f'folded units {len(one)}: {dict(collections.Counter(one.values()))}')
    for r in out:
        print(r[0], r[8], '| A', r[9], '| lost', r[10], '| B', r[11], '| live', r[12], '| C', r[13], '| bare', r[16])
    return 0


if __name__ == '__main__':
    sys.exit({'build': build, 'table': table}[sys.argv[1]]())
