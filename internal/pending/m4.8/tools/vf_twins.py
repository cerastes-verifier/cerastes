#!/usr/bin/env python3
"""Each must-fail twin's edit made on a copy of VeriFast's original, and VeriFast run on it.

    vf_twins.py [--dry] [TWIN ...]      writes <out>/twins.json and <out>/twins.log

An entry of SPEC is either ("none", reason) or (ops, extra):
    ops    ("sub", n, old, new[, tw])  on original line n, the text `old` becomes `new`
           ("del", n)                  original line n is removed
           ("ins", n, text, tw)        a line after original line n, the counterpart of twin line tw
    extra  at=      the counterpart of the twin's failing line, where the line map gives none
           ovf=True run with the overflow check on
           asis=    a note: what differs between the two edits
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import vf_differential as vf
from linemaps import read_map, original_of, PORTS
import difflib

GHOST = {"list": "glist", "nil": "gnil", "cons": "gcons", "length": "glength",
         "foreach": "gforeach"}


def s(n, old, new, tw=None):
    return ("sub", n, old, new, tw)


def d(*lines):
    return [("del", n) for n in lines]


def i(n, text, tw):
    return ("ins", n, text, tw)


def E(ops, **extra):
    return (ops, extra)


def none(reason):
    return ("none", reason)


CERASTES_BOUND = "the edit removes or changes a bound cerastes's port added (the count is a C int here, a mathematical integer in VeriFast)"
MEASURE = "VeriFast's original states no measure: termination is not checked there"
HELPER = "the edit is in a pure helper that stands for the original's built-in sequence equality"

SPEC = {
    "memcmp_invariant_no_result": E([s(7, " &*& result == 0", "")]),
    "account_dispose_leak": E(d(28), at=29),
    "byref_drop_keeps_freed_link": E(d(82, 84)),
    "byref_drop_no_free": E(d(83)),
    "byref_filter_null_callback": E([s(67, " &*& is_int_predicate(p) == true", "")], at=72),
    "byref_stack_filter_no_fold": E(d(101)),
    "call_in_struct_init_check": E([s(19, "p.y == 2", "p.y == 1", 22)]),
    "carrays_vf_fail": E([s(35, " //~ should_fail", ""), s(42, " //~ should_fail", "")], at=35, asis="already in the original (its `~should_fail` function); run without -allow_should_fail"),
    "carrays_vf_fail2": E(d(31, 32, 33, 34, 35, 36) + [s(42, " //~ should_fail", "")], at=42, asis="already in the original; the first failing function removed, run without -allow_should_fail"),
    "cell_leaked": E(d(84), at=87),
    "cell_main_check_wrong": E([s(81, "tmp == 10", "tmp == 5", 92)]),
    "cell_missing_fold": E(d(29)),
    "cell_swap_nothing": E(d(54, 55, 56, 57)),
    "cell_swap_one_side": E([s(56, "cell_set(c1, tmp2)", "cell_set(c1, tmp1)", 70)]),
    "cell_use_after_dispose": E([i(84, "  cell_set(c1, 1);", 96)]),
    "cell_wrong_ensures_value": E([s(14, "cell(result, 0)", "cell(result, 1)")]),
    "deposit_check_wrong": E([s(53, "b == 15", "b == 16", 55)]),
    "functions_index_out_of_list": E([s(196, "list_ith(l, 1)", "list_ith(l, 2)", 169)]),
    "functions_maprec_loses_tail": E([i(170, "    n->next = 0;", 158)]),
    "global_points_to_syntax_bound": none("the edit removes `<= INT_MAX - 5` bounds the port added for its overflow check; the original has none"),
    "global_points_to_syntax_check": E([s(47, "global3 == 30", "global3 == 31", 48)]),
    "global_points_to_syntax_post": E([s(20, "global2 + 5", "global2 + 4", 22)]),
    "globals_check": E([s(26, "x0 == 0", "x0 == 1", 20)]),
    "globals_heap_leak": E(d(35), at=38),
    "globals_post": E([s(16, "y + 1", "y + 2", 14)]),
    "globals_struct_unowned": E([s(12, " &*& ctr->f |-> ?v", ""), s(13, " &*& ctr->f |-> v + 1", "")], at=17,
                                asis="only the dropped ownership of ctr->f; the twin also drops x"),
    "globals_unowned_call": E([i(18, "void helper()", 17), i(18, "    //@ requires true;", None),
                               i(18, "    //@ ensures true;", None), i(18, "{", None), i(18, "    m();", 19),
                               i(18, "}", None)]),
    "issue310_post": E([s(7, "d - 1", "d - 2")]),
    "malloc_block_free_local": E([i(13, "    free(myAccount);", 18)]),
    "malloc_block_read_first": E([i(12, "    int b = myAccount->balance;", 15), s(15, "return 0;", "return b;", 17)]),
    "memcmp_ensures_not_one": E([s(3, "(cs1 == cs2);", "(cs1 == cs2) &*& result != 1;")]),
    "memcmp_equal_no_compare": none(HELPER),
    "memcmp_equal_wider_call": none(HELPER),
    "memcmp_vacuity": E([i(21, "    //@ assert false;", 43)]),
    "memcpy1_body_wrong_value": E([s(31, "src[i]", "'x'", 39)], at=23),
    "memcpy_body_wrong_value": E([s(14, "src[i]", "'x'", 24)], at=6),
    "memcpy_ensures_no_forall": E([s(3, "chars(dest, count, cs)", "chars(dest, count, _)")]),
    "memcpy_test_null_zero_count": E([i(40, "    memcpy(0, 0, 0);", 47)]),
    "memcpy_test_short_dest": E([s(40, "buffer2[7]", "buffer2[6]", 46)], at=41),
    "memcpy_test_vacuity": E([i(42, "    //@ assert false;", 49)]),
    "memcpy_test_wrong_value": E([s(42, "'!'", "'?'", 48)]),
    "popn_invariant_without_instance": E([s(101, "stack(stack, count - n)", "stack(stack, _)"),
                                          s(105, "stack(stack, count - i) &*& i <= n", "i <= n")], at=107),
    "popn_n_above_count": E(d(137, 138) + [i(136, "    stack_popn(s, 3);", 165)]),
    "popn_vacuous_end": E([i(109, "    //@ assert false;", 141)]),
    "push_all_get_count_wrong_result": E([s(104, "return i;", "return i - 1;", 76)]),
    "push_all_no_bound": none(CERASTES_BOUND),
    "push_all_no_keeps": none("CERASTES_KEEPS has no counterpart: the original uses lemmas over lseg"),
    "push_all_wrong_count": E([s(126, "count0 + count", "count0 + count + 1")]),
    "reverse_dispose_nonempty": E([s(149, "stack(stack, ints_nil)", "stack(stack, _)"),
                                   s(152, "stack(stack, ints_nil)", "stack(stack, _)")], at=153),
    "reverse_invariant_swapped": E([s(132, "ints_append(ints_reverse(values2), values1)",
                                      "ints_append(values1, ints_reverse(values2))")], at=132),
    "reverse_main_wrong_check": E([s(165, "result1 == 20", "result1 == 10", 134)]),
    "reverse_measure_grows": none(MEASURE),
    "reverse_not_reversed": E([s(124, "ints_reverse(values)", "values")]),
    "reverse_push_wrong_value": E([s(62, "n->value = value;", "n->value = 0;", 66)]),
    "stack_dispose_nonempty": E([s(63, "stack(stack, 0)", "stack(stack, _)"),
                                 s(66, "stack(stack, 0)", "stack(stack, _)")], at=67),
    "stack_pop_empty": E([s(49, "0 < count", "0 <= count")], at=55),
    "stack_pop_leaked_node": E(d(57)),
    "stack_pop_wrong_count": E([s(50, "count - 1", "count")] + d(*range(71, 83))),
    "stack_push_missing_fold": E(d(44)),
    "stack_push_no_bound": none(CERASTES_BOUND),
    "stack_use_after_dispose": E([i(80, "    stack_pop(s);", 110)]),
    "strlen_bound_dropped": E([], ovf=True, at=6, asis="the original has no bound: it is the original with the overflow check on"),
    "strlen_ensures_no_sign": none("the edit drops `0 <= r` before the cast `(size_t)r`, a clause the port added"),
    "strlen_ensures_off_by_one": E([s(3, "result == length(cs);", "result == length(cs) + 1;"),
                                    s(23, "n == 13", "n == 14", 28)], at=15),
    "strlen_invariant_strict": none("the original's loop contract states no bound of i"),
    "strlen_main_no_terminator": E([s(22, 'int n = strlen("Hello, world!");', "char a[3] = {'a', 'b', 'c'};", 27),
                                    i(22, "    int n = strlen(a);", 28), s(23, "n == 13", "n == 3", 29)]),
    "strlen_main_vacuity": E([i(23, "    //@ assert false;", 29)]),
    "strlen_main_wrong_length": E([s(23, "n == 13", "n == 12", 28)]),
    "struct_assignment_precondition": E([s(112, "{ 20, 30 }", "{ 30, 20 }", 22)]),
    "sum_bound_off_by_one": none("the bound of the result is a clause the port added for its overflow check"),
    "sum_dispose_leak_null_instance": E(d(113)),
    "sum_full_get_sum_wrong_add": E([s(73, "node->value + tailSum", "1 + tailSum", 74)]),
    "sum_full_main_missing_pop": E(d(137, 138), at=139),
    "sum_full_main_no_steps": none("the two written steps are the port's own (VeriFast evaluates the fixpoint itself)"),
    "sum_full_main_third_pop": E([i(138, "    stack_pop(s);", 147)]),
    "sum_full_push_no_bound": none(CERASTES_BOUND),
    "sum_full_seq_sum_no_len_guard": none("the edit is in the guard that only the port's `long long` sum function has"),
    "sum_get_sum_no_fold": E(d(67)),
    "sum_int_accumulator_overflow": E([], ovf=True, at=55, asis="the original's result is `int` already: it is the original with the overflow check on"),
    "sum_is_empty_inverted": E([s(41, "== 0;", "!= 0;", 66)]),
    "sum_recursion_same_argument": none(MEASURE),
    "sum_vacuous_after_recursive_call": E([i(55, "        //@ assert false;", 84)]),
    "sum_vacuous_dispose_end": E([i(114, "    //@ assert false;", 145)]),
    "sum_vacuous_get_sum": E([i(57, "    //@ assert false;", 86)]),
    "swap_main_leak": E(d(36), at=38),
    "swap_vf_alias": none("the edited caller `use_swap` is not in the original"),
    "swap_vf_point_alias": E([s(20, "p->x |-> y &*& p->y |-> x", "p->x |-> _ &*& p->y |-> _"),
                              s(22, "swap(&p->x, &p->y)", "swap(&p->x, &p->x)", 25)]),
}


def twins():
    for line in open(os.path.join(HERE, "twins.lst")).read().split():
        yield os.path.splitext(os.path.basename(line))[0], line


def code(lines):
    return [(n, l.rstrip()) for n, l in enumerate(lines, 1)
            if l.strip() and not l.lstrip().startswith("//")]


def port_of_twin(text):
    return re.search(r"^// twin: tests/memory/verifast/(\S+)", text, re.M).group(1)


def twin_line_to_original(t, port_lines, twin_lines):
    """The original line of twin line t: the port line it aligns with, through the line map."""
    mp = dict(read_map(port_lines)[1])
    a, b = code(port_lines), code(twin_lines)
    m = difflib.SequenceMatcher(None, [x[1] for x in a], [x[1].split("  // <-")[0] for x in b],
                                autojunk=False)
    for tag, i1, i2, j1, j2 in m.get_opcodes():
        for j in range(j1, j2):
            if b[j][0] == t:
                if tag == "equal":
                    return mp.get(a[i1 + j - j1][0]), a[i1 + j - j1][0]
                if tag == "replace" and i1 + j - j1 < i2:
                    return mp.get(a[i1 + j - j1][0]), a[i1 + j - j1][0]
                return None, None
    return None, None


def ghost_rename(lines):
    """functions.c only: VeriFast refuses its ghost names (a datatype of the prelude has them)."""
    out, block = [], False
    for line in lines:
        annotation = block or "//@" in line or "/*@" in line
        if "/*@" in line:
            block = True
        if "@*/" in line:
            block = False
        if annotation:
            for old, new in GHOST.items():
                line = re.sub(r"(?<!struct )\b%s\b" % old, new, line)
        out.append(line)
    return out


def apply(lines, ops):
    """The edited copy and, per new line, its identity: ("o", n) or ("new", twin line)."""
    subs, dels, inserts = {}, set(), {}
    for op in ops:
        if op[0] == "sub":
            subs.setdefault(op[1], []).append(op)
        elif op[0] == "del":
            dels.add(op[1])
        else:
            inserts.setdefault(op[1], []).append(op)
    out, who, marks = [], [], {}
    for n, line in enumerate(lines, 1):
        if n not in dels:
            for op in subs.get(n, []):
                assert op[2] in line, "line %d has no %r: %r" % (n, op[2], line)
                line = line.replace(op[2], op[3], 1)
                if op[4] is not None:
                    marks[op[4]] = ("o", n)
            out.append(line)
            who.append(("o", n))
        else:
            assert n not in subs
        for op in inserts.get(n, []):
            out.append(op[2])
            who.append(("new", op[3]))
            if op[3] is not None:
                marks[op[3]] = ("new", op[3])
    return out, who, marks


def main():
    args = sys.argv[1:]
    dry = "--dry" in args
    args = [x for x in args if x != "--dry"]
    results, missing = {}, []
    for name, path in twins():
        if args and name not in args:
            continue
        text = open(path).read()
        port = port_of_twin(text)
        key = original_of(port)
        expects = [(c, int(n)) for c, n in re.findall(r"^// expect: error (\S+) @ L(\d+)", text, re.M)]
        record = {"port": port, "expect": expects}
        results[name] = record
        if name not in SPEC:
            missing.append(name)
            continue
        entry = SPEC[name]
        if entry[0] == "none":
            record["counterpart"] = None
            record["reason"] = entry[1]
            print("%s: no counterpart: %s" % (name, entry[1]), flush=True)
            continue
        ops, extra = entry
        original = open(os.path.join(HERE, "orig", vf.ORIGINALS[key][0])).read().split("\n")
        if key == "functions":
            original = ghost_rename(original)
        new, who, marks = apply(original, ops)
        t = expects[0][1]
        port_lines = open(os.path.join(PORTS, port)).read().split("\n")
        mapped, port_line = twin_line_to_original(t, port_lines, text.split("\n"))
        if "at" in extra:
            want = ("o", extra["at"])
        elif t in marks:
            want = marks[t]
        else:
            want = ("o", mapped) if mapped else None
        record.update(counterpart=ops, note=extra.get("asis"), mapped=mapped, port_line=port_line,
                      want=want)
        flags = [f for f in vf.ORIGINALS[key][2] if f != "-allow_should_fail"]
        if key in ("functions", "cell"):
            # no testsuite line: these two verify only without the overflow check
            flags = ["-c", "-disable_overflow_check"]
        if extra.get("ovf"):
            flags = [f for f in flags if f != "-disable_overflow_check"]
        rundir = os.path.join(HERE, "run", "twin-" + name)
        os.makedirs(rundir, exist_ok=True)
        target = os.path.join(rundir, os.path.basename(vf.ORIGINALS[key][0]))
        with open(target, "w") as f:
            f.write("\n".join(new))
        if dry:
            print(name, "t", t, "port", port_line, "want", want)
            continue
        run = vf.run_one(key, target, flags, False, rundir)
        record["run"] = run
        got = None
        if run["verdict"] == "error" and run["file"] == os.path.basename(target):
            got = who[run["line"] - 1]
        record["got"] = got
        statement = run.get("statement")
        at = who[statement - 1] if run["verdict"] == "error" and statement else None
        record["statement"] = at
        wanted = tuple(want) if want else None
        record["same_line"] = got is not None and got == wanted
        record["same_statement"] = at is not None and at == wanted
        verdict = ("SAME" if record["same_line"] else
                   "SAME-STMT" if record["same_statement"] else "DIFF")
        print("%s: want %s got %s stmt %s %s | %s" % (name, want, got, at, verdict, vf.short(run)),
              flush=True)
    if missing:
        print("NO ENTRY:", missing)
    if not dry and not args:
        with open(os.path.join(HERE, "twins.json"), "w") as f:
            json.dump(results, f, indent=1)


if __name__ == "__main__":
    main()
