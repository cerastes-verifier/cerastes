t=open('build/m4.5e1e2f/lint-owner/lw3/test42.py').read()
a=t.index("    def test_430_a_group_rooted_at")
b=t.index("    def test_admission_a_nested_members_count_is_read_as_the_outer_types_count")
blk=t[a:b]
old='''accepted).  And a row that states a fact of p AND loads a Q pointer is refused whole: no single table's run holds P's and Q's tables at once (fail closed)."""'''
new='''accepted).  The row that states a fact of p AND loads a Q pointer is `test_admission_433_...`'s."""'''
assert old in blk; blk=blk.replace(old,new)
old='''        # one row over p and a Q load: no table's run holds both of P's and Q's tables
        self.refused(rel, with_row(f"(len(member(p_p__0, 1)) == 3) && ({load} == 2)"), "no single table's run holds them all")
'''
assert old in blk; blk=blk.replace(old,"")
p='scripts/test_lint_viper.py'
s=open(p).read()
anchor="    def test_433_the_combine_clears_a_witnessed_group"
assert "def test_430_" not in s
s=s.replace(anchor, blk.rstrip("\n")+"\n\n"+anchor)
open(p,'w').write(s)
