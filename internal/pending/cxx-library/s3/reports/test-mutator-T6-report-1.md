# T6 report 1: all four items done; all session tests green on x7 and j4; no wrong program verifies on x7 or j4; nothing committed, no HEAD expect: line changed
## New tests (W/tests/scalar; appended to the lists)
- C9 (i): negative/template_list_std_class (L17, L18: array bound and a common_type field in `struct std::ios_base`), _alias (L16, `namespace st = std;`). t-files-x.
  Both are C9's alone on x7 and j4. frozen/base VERIFIES both (x.a[3] = 1, an array of 1 element for g++/clang++): the older hole in main.
- negative/template_list_std_class_sizeof (L12, r1_bound): t-files (part S) only; x7 and base refuse it by the size rule, x7 also by C9 at L12 (L17 extra).
- template_list_own_namespace_class + _wrong: `struct app::K` accepted, `list < n && n > 0` under <list> (C9 refuses it if `struct std::ios_base` is added: probed, x7). t-files-x.
- C9 (ii): template_list_hidden_names (node, point, S forms; a namespace, extern "C", `struct node`) + negative/_wrong; refused by xs6, accepted by x7, j4.
  negative/reject_template_list_hidden_name (L20 body, L26 after a local, L28 default argument, L30 function-pointer typedef). t-files-x.
  A trailing return type, a parameter's type and a prototype's return type are older rules' (type of the parameter/result).
## (f)'s three last refusals
Nothing forced: h1 to h3 need a class that a program declares (refused at the declaration); RS2 found none in either library or /usr/include.
## Runs (prover, -j 6)
- x7, t-files-x (32): 53 pass, libc++ 23 pass + 14 skipped. j4, both lists (70): 106 pass, libc++ 35 + 40 skipped.
  In that run 3 (libc++ 2) results failed, all in my own two new files (a wrong line number, native -Werror warnings); fixed, rerun green on x7 and j4, both libraries.
- mutants (j4): 59, then 31 for the edited file: 0 survivors (3 first survivors were dead `?:` arms of mine, removed), 2 stillborn.
- --check-headers ok (16624).
- base on the new must-fail files: std_class, _alias and reject_..._hidden_name verify (the last is valid code, refused by rule); _sizeof refused (library size);
  the two _wrong files fail at the same lines as on x7/j4.
Counsel calls: 0. Probes and logs: S/test-mutator state in S/T6/.
