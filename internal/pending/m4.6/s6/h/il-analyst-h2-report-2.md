# il-analyst-h2 report 2 (audit H issue 3: zero_line only on an 8-bit element)

**Outcome: done.** `check_program` now refuses a counted `owns_block` atom with `zero_line` whose element is not an 8-bit integer. One new rejection case. [R] throughout.

## My lines
`src/vir/check.cpp`, `counted_block_rule`, after the element rule (about line 3722):
```
        else if (a.zero_line && pointee->int_type->bits != 8)
        {
            // record 0075 item 16: calloc's zero line is built for a character element only (...; a wider `calloc` is M8)
            why =
                "carries the zero-fill mark on an element that is not a character type (`char`, `signed char`, `unsigned char`; a wider `calloc` is M8)";
        }
```
It is last in the chain, so `pointee`/`int_type` are already known non-null and a non-enum integer of 8/16/32/64 bits there. Error text starts "a counted `owns_block` atom carries the zero-fill mark ...".
`src/viper/selftest_cases70.inc`: new `rc("hcrej_zero_line_wide_element", ...)` before `hcrej_zero_line_without_count`: `heap_calloc_counted_view(k, k.i32, k.i32)` (a 32-bit counted calloc view).

## Evidence
- Build `flock build/m4.6/build.lock cmake --build build/cmake -j 6 --target cerastes-vir-selftest`: no error/warning lines. Binary sha256 02c53a46dbdb8f61252c898767da5e214df2d9b97ebf0e46103527b839d56a53.
- Self-test into fresh dir `$S/il-analyst-h2/st5`: "4626 lowering cases written, 1282 rejection cases checked, 0 problems" (1281 + 1). `diff -rq $S/il-analyst-h2/st3 $S/il-analyst-h2/st5`: identical (all 4626 .vpr/.map byte-for-byte as before; st3 is byte-identical to the C2 outputs for the 4588 old cases, report 1).
- The new case fails (is refused) at exactly the new text: the self-test's rc harness checks the case's expected message, and it reports 0 problems; before the check.cpp edit alone the case would have been accepted (not run separately) [I].
- `scripts/format.sh --check`: "135 files conform" (first run flagged my long string line; wrapped; then clean).
- No process left running; no `--help` directory (`ls` shows none).
