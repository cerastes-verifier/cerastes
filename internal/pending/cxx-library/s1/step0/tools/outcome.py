#!/usr/bin/env python3
"""outcome.tsv from the comparison and the harness logs: one row per differing test, the ten goldens, and section 1's rows that no longer differ."""
import re
from pathlib import Path
A = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/il-analyst")
def table(p):
    return {l.split("\t")[0]: l.split("\t") for l in (A / p).read_text().splitlines()}
v1 = table("cmp/results-x-v1.tsv"); s16 = table("cmp/results-x-s16.tsv")
def fails(p):
    return {m.group(1) for m in re.finditer(r"^FAIL\s+(\S+)", (A / p).read_text(), re.M)}
F = {v: fails(f"prover-{v}.log") for v in ("base-v1", "x-v1", "x-s16", "x-s15")}
G = {v: fails(f"fe-harness-{v}.log") for v in ("base-v1", "x-v1", "x-s16")}

tn = "tests/scalar/negative/"; an = "tests/annotations/negative/"; mn = "tests/memory/negative/"
ROW2 = [an + n + ".cpp" for n in ("config_read_cpp_isascii", "config_read_cpp_libcpp_clang_ver", "macro_channel_libcxx_code",
        "macro_channel_libcxx_nested", "pp_lone_quote_relex", "pp_system_macro_libcxx")] + [tn + "reject_mode_query_names.cpp"]
GONE = [tn + "reject_constant_dropped_bound_wrong.cpp", tn + "reject_constant_dropped_sizeof_wrong.cpp"]
HOLD14 = ["tests/annotations/macro_channel_feature_libcxx.cpp", an + "macro_channel_feature_libcxx_wrong.cpp",
          "tests/annotations/macro_channel_libcxx_nested_ok.cpp", "tests/memory/lit_has_include_system.cpp",
          mn + "lit_has_include_system_wrong.cpp", "tests/scalar/constant_written_library_header.cpp",
          tn + "constant_written_library_header_wrong.cpp", "tests/scalar/mode_query_system_headers.cpp",
          tn + "mode_query_system_headers_wrong.cpp", tn + "reject_sizeof_std_array.cpp", tn + "reject_skipped_integral_constant.cpp",
          tn + "reject_skipped_is_same_array.cpp", "tests/vlibc/array_shim.cpp", "tests/vlibc/negative/array_shim_post.cpp"]
NULL = "value: the null pointer is computed from sizeof(std::string) - 24 (<string>), 0 under libc++ and 8 under libstdc++"
EC = "value: std::regex_constants::error_collate (<regex>) is 1 under libc++ and 0 under libstdc++"
CAUSE = {}
for n in ("null_computed_global_wrong", "null_computed_static_wrong", "null_computed_value_wrong",
          "const_arr_ptr_null_library_leaf", "const_arr_ptr_null_library_local", "const_arr_ptr_null_library_static"):
    CAUSE[mn + n + ".cpp"] = (NULL, "tie to libc++ (expect lines unchanged); optional libstdc++ counterpart with - 32")
CAUSE[mn + "const_arr_ptr_null_callback.cpp"] = (NULL + "; holds, but L25/L27 are refused by the function-pointer initializer rule, not the computed-null rule it pins", "tie to libc++")
for n in ("reject_system_index_bound_wrong", "reject_system_index_walk_wrong"):
    CAUSE[mn + n + ".cpp"] = (EC, "tie to libc++")
for n in ("reject_system_index_folded_wrong", "reject_system_index_member_wrong"):
    CAUSE[mn + n + ".cpp"] = (EC + "; holds, but refused by the non-literal-index rule instead of the computed-constant rule it pins", "tie to libc++")
CAUSE[tn + "reject_constant_dropped_capacity_bound_wrong.cpp"] = ("value: std::string(\"\").capacity() (<string>) is 22 under libc++ and 15 under libstdc++ (error 175 at L34, L21 refused when alone)", "tie to libc++")
CAUSE[tn + "reject_mode_query_names_static_assert.cpp"] = ("names: std::__libcpp_is_constant_evaluated and std::__is_valid_range are libc++'s own (front-end error 135); split off reject_mode_query_names.cpp", "tie to libc++ like the file it came from")
for n in ("reject_constant_conditional_type_wrong", "reject_const_struct_copy_computed_member_wrong", "reject_constant_miss_path_wrong",
          "reject_constant_template_argument_wrong", "reject_library_class_sizeof_offset_wrong"):
    CAUSE[tn + n + ".cpp"] = ("message text: the library's namespace in a type name (std::__1 vs std, __cxx11); template_argument L15 also a library size (13 for 5)", "nothing")
CAUSE["tests/scalar/constant_written_library_filesystem.cpp"] = ("Viper and map only (library header text)", "nothing")
CAUSE[tn + "constant_written_library_filesystem_wrong.cpp"] = ("Viper and map only (library header text)", "nothing")

rows = []
names = sorted(set(n for n, r in s16.items() if r[4] != "same") | set(n for n, r in v1.items() if r[4] != "same"))
for n in names:
    d1 = v1[n][4]; d6 = s16[n][4]
    h1 = "no" if n in F["x-v1"] else "yes"
    h6 = "no" if n in F["x-s16"] else "yes"
    h5 = "no" if n in F["x-s15"] else "yes"
    cause, prop = CAUSE.get(n, ("", ""))
    if n == "tests/vlibc/negative/reject_guard_defined_before_stdlib.c":
        where, cause, prop = "s1 row 3 (2120)", "vlibc: the exact forwarder reads glibc's header; the program's own void exit(int) gets a front-end warning at L10 in the C++ run", "C only, as approved"
    elif n == tn + "reject_library_class_sizeof_wrong.cpp":
        where = "s1 row 1; fails under libstdc++ from session 2 until part S"
        cause = "value: sizeof(std::string) 24/32 (error 175 at L17, L36; the other three units are still refused when alone)"
        prop = "as approved at part S; NEW for session 2: tie to libc++ until then"
    elif n in ROW2:
        where, cause, prop = "s1 row 2", "libc++'s own macros or internal names", "tie to libc++ as approved"
    elif n in HOLD14:
        where, cause = "differ but hold (plan's 14)", "library header text in Viper or messages"
        prop = "tie to libc++ as the plan says" if "macro_channel" in n else "nothing"
    elif h6 == "no" or n in (mn + "const_arr_ptr_null_callback.cpp", mn + "reject_system_index_folded_wrong.cpp", mn + "reject_system_index_member_wrong.cpp"):
        where = "NEW (fails)" if h6 == "no" else "NEW (holds, but pins another rule)"
    else:
        where = "NEW (differ but hold)"
    rows.append((n, d1, d6, h1, h6, h5, where, cause, prop))
for n in GONE:
    rows.append((n, v1[n][4], s16[n][4], "yes", "yes", "yes", "s1 row 2: NO LONGER OCCURS", "identical output under all drivers (compare is computed as the compilers do, fork 0036)", "no tie needed"))
gold = sorted(G["x-s16"])
for n in gold:
    rows.append((n, "same", "stdout", "no" if n in G["x-v1"] else "yes", "no", "no (equal to 16)", "s1 row 4 (golden)", "std::__1::integral printed as std::integral, the only change", "<test>.libc++.golden and <test>.libstdc++.golden as approved"))
hdr = "file\tdiffers_x-v1\tdiffers_x-s16\tholds_libc++\tholds_libstdc++16\tholds_libstdc++15\twhere\tcause\tproposal"
(A / "outcome.tsv").write_text(hdr + "\n" + "".join("\t".join(r) + "\n" for r in rows))
import collections
print(len(rows), collections.Counter((r[6], r[4]) for r in rows))
for r in rows:
    if r[6].startswith("NEW"):
        print(r[6], r[4], r[0])
