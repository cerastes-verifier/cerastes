# S5 report 1: the three refusals of RS2 are built; no row and no everyday class that js3 accepts falls.
Code: S/js-wt/src/backend/encode.cpp (copy edg-backend-S5/encode.final.cpp). Built: S/frozen/js5. Diffs: S/s-final3.diff (part S whole on xbase/encode.x.cpp), S/s-fix3.diff (on js3's code, 111 lines).
`git apply --check` of s-final3 on a copy of xs-wt's encode.cpp (sha 97c72605..): applies (patch dry-run clean). Not compiled together with X5's code.
## Built
- (a) `holds_no_unique_address`: a virtual base with such a member at any depth is refused. (b) such a member of class type (or array) behind any bit-field of the same class. (c) a destructor gives "certainly none" only if user-provided and the only one declared.
- (c) keeps js3's "no `requires` clause" condition on that one destructor, which the text does not say (refuses more only).
- (b) a bit-field inside an anonymous union or struct does not count ("of its class"): 10 such shapes, front end = g++-16/15 = clang++-21 on every accepted one.
## Checks
- h1, h2, h3, both libraries: js3 accepts the sizeof line, js5 refuses it by (f). Also refused now: virtual base holding the member through a base, a member or an array; `int : 0;` in front of the member.
- Auditor's generators, WEIRD=0, new seeds: wild.py 90000..90019, empties.py (VB=0.1) 91000..91019, wild.py libc++ 93000..93005: about 9,800 classes, 0 accepted that differ.
- Price (S2's price.py): libc++ 2067 of 8580 refused, the same set as S4's. libstdc++ 1914 of 9782: 8 refused more than S4's, all rows added to stdlib_values.txt since, and js3 refuses all 8 too. No accepted row falls.
- Everyday: audit-RS2/everyday.py (1295 types) and S4's evq.cpp, both libraries: js3 and js5 give identical results.
- -Werror build; --selftest 6019; vir-selftest 0 problems; format.sh --check ok.
- Session tests (runv, edg-backend-S3/tfiles.abs): 89 pass, 3 fail: template_list_computed{,_libcxx,_using}, as expected (older C9 in js-wt).
- Scan: default library 13,931 runs, libc++ pass 281: 3 differ in each, the three tests part S deletes; 6 bad headers (differential/verifast).
## Not done
- No prover run beyond runv; no full suite; no mutants; no counsel call.
- Load was up to 80 for a few minutes: my hook runs were about 32 then, over the 16 free ones; no prover ran in them.
