import sys
sys.path.insert(0,"scripts")
import test_lint_viper as t
tc=t.BoundLocalRowTests("test_a_members_count_is_the_literal_of_any_allocation_with_an_array_member_there")
import unittest
# rebuild `both`, `body` as the test does
def other(x):
    if isinstance(x, t.Check):
        text = x.text.replace("len(member(r, 1)) == 4", "len(member(r, 1)) == 8").replace("j < 4", "j < 8")
        return t.Check(text, x.error_id, x.category, x.message)
    return x.replace("alloc_struct_0_S", "alloc_struct_2_U")
t8 = [other(x.replace("alloc_struct_0_S", "alloc_struct_2_U") if isinstance(x, str) else x) for x in tc.ALLOC_S]
both = [*tc.ALLOC_S, *t8]
body = lambda hi: ["  var ma_0: Ref", "  ma_0 := loc(member(p, 1), 0)", *tc.rows("ma_0", hi=hi)]
for n, w in ((4,"struct_0_S"),(8,"struct_2_U"),(8,"struct_0_S"),(4,"struct_2_U")):
    probs = tc.strict(tc.member_case(body(n), alloc=both, witness=w))
    print(n, w, len(probs), [x[:140] for x in probs[:2]])
