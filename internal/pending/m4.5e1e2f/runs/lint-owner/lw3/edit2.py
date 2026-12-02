p='scripts/test_lint_viper.py'
s=open(p).read()
a=s.index('        twin = list(lines)\n        twin[facts[0]] = twin[facts[0]].replace("len(member(loc(GB_gp__0(), 0), 1)) == 4"')
b=s.index("    def test_433_the_combine_clears")
new='''        fact = "len(member(loc(GB_gp__0(), 0), 1)) == 4"

        def restated(fact_at, rows_at):
            twin = list(lines)
            for i in range(start, end):
                if i == facts[0]:
                    twin[i] = twin[i].replace(fact, fact.replace("== 4", f"== {fact_at}"))
                elif "GB_gp__0" in twin[i] and "forall" in twin[i]:
                    twin[i] = twin[i].replace("(k < 4)", f"(k < {rows_at})")
            return "\\n".join(twin)

        # the structure's own count (3), fact and rows together: the unit as the lowering wrote it
        self.assertEqual(self.problems(restated(3, 3), self.pair(rel)[1]), [])
        # the fact alone or the rows alone: refused by the trusted start's own rule (decision 0041 item 4)
        for fact_at, rows_at in ((3, 4), (4, 3)):
            with self.subTest(fact=fact_at, rows=rows_at):
                probs = self.problems(restated(fact_at, rows_at), self.pair(rel)[1])
                self.assertTrue(any("is not the trusted start of decision 0041 item 4" in p for p in probs), probs[:2])

'''
s=s[:a]+new+s[b:]
i=s.index('        """The combine itself (question 433 without its loaded-type clause; the weakening check')
j=s.index('        rel = "part_w/e1e2w_declared_ranges"\n        text, mp = self.pair(rel)\n        src = lv.split_source')
doc='''        """The combine itself (question 433 without its loaded-type clause).  The weakening check of this change (the pinning removed: "any run clears") found NO real text that decides it: 88
        restatements of a group at another count (rows only, and rows with their length facts; 2, 3 and 4 cells) over ten fixtures (the `e1e2w_*` units declared_ranges, defined_two_formals,
        result_and_formal, globals_mixed, static_local_and_global, no_entry_pointer_to_pointer and the two global orders, `e1e2f_lw_y1_arrays_beside` and `e1e2f_lw2_r3d_no_cross`; `f_` methods and
        `program_start`) are refused alike with and without the pinning, by the per-fact reader of question 380 and the row-to-fact tie.  So this is a unit test of `_lint_vpr_variants` over SCRIPTED
        runs.  REAL text `e1e2w_declared_ranges` (A, B collide at member 1: two variants) with `f_fa__0`'s group of `p_p__0` (entry `struct_0_A`) given a problem in ONE run's report: in A's run it is
        refused (the run the entry names does not clear it, though B's run is silent); in B's run only it is cleared (A's run, the entry's, finds nothing).  Without the pinning the first would pass:
        question 405's shape."""
'''
s=s[:i]+doc+s[j:]
open(p,'w').write(s)
