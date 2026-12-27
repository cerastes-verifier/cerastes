# Fixtures of order D (record 0081 item 4; `OrderDCallTests` in scripts/test_lint_viper.py, `OrderDClassTests` in scripts/test_lint_mutate.py)

Emitted text of a call of a function that owns a range over structures at an offset: the marked rows of the range stand in front of its shape row (M4.5e1f Part D).
`ranges.vpr`: the VIR self-test's `e2c3b2_struct_sep_ranges_ok` (two ranges, one at the offset 2 and one at the zero form).
`two_calls.vpr`: the self-test's `e2c3b5_seq_struct_two_calls_ok`, two calls of one full expression, whose rows all stand before both calls.
`element.vpr`: `element.c` (`--std=c23`; the map's paths cut to `orderd/`), an element atom `owns(p[1])` over a structure with an array member (rows with an inner bound variable).
