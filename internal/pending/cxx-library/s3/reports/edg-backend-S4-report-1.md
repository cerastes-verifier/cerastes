# S4 report 1: (f) finished; 0 accepted rows that differ over the three libraries. libc++ loses nested optional (and optional of variant).
Code: S/js-wt/src/backend/encode.cpp (copy edg-backend-S4/encode.final.cpp). Built: S/frozen/js3. Diffs: S/s-final2.diff (682 lines, part S whole on x-final), S/s-fix2.diff (541, against js2). `git apply --check` on a copy of xs-wt's encode.cpp (15:39, 05ab6399..): applies; xs-wt has no caller of `library_class_in`/`reject_library_size` beyond the ones s-final2 carries.
## Rule as built against (f)
- Walk (class, bases, members, array elements, type arguments behind pointers too, enclosing classes; incomplete argument passed by): as the text. Also asked of the class of any non-verified file (`reject_uneven_size`): text lacks this.
- NUA member: empty or no tail padding, as the text; also refused where the front end allocates past its size (`compute_dsize > size`).
- Base: empty or no tail padding with a POD; else certainly none and the front end's own base size must be the end of the data. Text says "or certainly none" without that; add: "the front end's size of it as a base must agree".
- Empty: the text's, size 1 (a union with no data is empty again).
Sentences the text lacks (all refusals):
1. Two empty subobjects of one type, not alternatives of one union, at one place (the front end does not look into a union); or one ends past the class. `alignas` empty classes count.
2. A base with an empty subobject off offset 0 and past its data (W : D4 {int z}: z is 12, front end 8).
3. Two empty subobjects of one type anywhere, plus an empty base or `[[no_unique_address]]` member the ABI moved off offset 0, plus a bit-field, or with libstdc++ an explicit alignment: g++ and clang move it differently. (libc++ is vouched for clang alone.)
## Sweep (rows that differ somewhere; refused; accepted), driver stage d9
- libstdc++ 16: 486; 486; 0. libc++ 21: 248; 248; 0 (123 accepted before edit4). libstdc++ 15: 476; 476; 0.
- Fuzz (new unions with empty bases, empties repeated at depth 2 and 3): accepted differ 0 in seeds 6000..6159 (libstdc++) and 6000..6079 (libc++, clang), after rules 2 and 3, which earlier seeds forced (2000, 4074, 4101, 5048, 5202).
- Probes P1..P5, O1..O8, shapes 1..4 and mine (bit-field, alignas, union): 0 accepted that differ.
## Price (price.py rows; refused, js2 -> now)
- libstdc++ 9,767 rows: 1420 -> 1906; libc++ 8,572: 1541 -> 2067. All new ones use the list's `alignas` structs `RowP*`, except 4 libc++ rows of `optional<optional<in_found_result<int*>>>`.
- Told to main: libc++ refuses `optional<optional<T>>`, `optional<variant<..>>`, `optional<pair|tuple<optional<..>,..>>` (size mostly agrees by luck; `optional<optional<char>>` is 3 against clang's 4). libstdc++ refuses `tuple` of two equal empties (`tuple<less<int>,greater<int>>` too): from the text's "size 1".
- Everyday list otherwise unchanged (string, pair/tuple of strings, containers, maps, sets, smart pointers, variant, optional, chrono as before).
## Proofs
- `-Werror` build clean; `--selftest` 6019 passed; vir-selftest 0 problems; format.sh --check ok (190 files).
- runv (tfiles.abs, 92 runs): 89 pass; 3 fail: template_list_computed{,_libcxx,_using} (rewritten 16:58 for C9 final; js2 refuses the same lines as js3, x-final2 not in js-wt).
- scan (through the hook, js-wt + frozen/js3): default library 13,931 runs, libc++ pass 281 (files with a C++ header); 3 differ in each, the three tests part S deletes (reject_const_struct_copy_computed_member_wrong, reject_library_class_sizeof{,_offset}_wrong). 6 "bad headers": differential/verifast files.
- Cost on S3's 50-header file: js2 37.4 s, js3 31.9 to 38.8 s CPU (noise).
## Rows for the check / tests (T's)
- Must-fail: libc++ `sizeof(std::optional<std::optional<char>>)`; libstdc++ `sizeof(std::ranges::in_out_result<char, std::formatter<int>>)`; keep none of these as check rows (the check needs agreement).
- EDG reproducers (stock build/edg cpfe fails every assert, g++-16/15 and clang-21 pass): edg-backend-S4/edg-nua-bitfield.cpp (5), edg-empty-base-union.cpp (3).
## Not run / notes
- No counsel call. No full test suite (scan is through the hook); no prover run beyond runv. Old s-final2/s-fix2 of S3: edg-backend-S4/*.S3.diff.
