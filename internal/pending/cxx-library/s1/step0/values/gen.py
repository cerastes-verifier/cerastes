#!/usr/bin/env python3
"""values-planning.cpp -> values.cpp: the planning's 598 rows unchanged, then rows of comparisons of strings in
constant expressions for char, wchar_t, char8_t, char16_t and char32_t (EDG bug 0043).  A new row prints the value of a
constexpr variable, so the printed value is the compiler's constant value, never a run-time one."""
import sys
from pathlib import Path
here = Path(__file__).resolve().parent
src = (here / "values-planning.cpp").read_text()
# type, tag, low, high (top bit set), all ones, largest with the top bit clear
T = [("char", "c", "'a'", r"'\x80'", r"'\xff'", r"'\x7f'"),
     ("wchar_t", "w", "L'a'", r"L'\x80000000'", r"L'\xffffffff'", r"L'\x7fffffff'"),
     ("char8_t", "u8", "u8'a'", r"u8'\x80'", r"u8'\xff'", r"u8'\x7f'"),
     ("char16_t", "u16", "u'a'", r"u'\x8000'", r"u'\xffff'", r"u'\x7fff'"),
     ("char32_t", "u32", "U'a'", r"U'\x80000000'", r"U'\xffffffff'", r"U'\x7fffffff'")]
decls, rows = [], []
PAIRS = [("hi", "lo"), ("lo", "hi"), ("ff", "lo"), ("lo", "ff"), ("hi", "mx"), ("mx", "hi"), ("ff", "hi"),
         ("hi", "ff"), ("hi", "hi")]
for ty, tag, lo, hi, ff, mx in T:
    ch = {"lo": lo, "hi": hi, "ff": ff, "mx": mx}
    for k, v in ch.items():
        decls.append(f"inline constexpr {ty} {tag}_{k}[] = {{{v}, 0}};")
    decls.append(f"inline constexpr {ty} {tag}_long[] = {{{lo}, {hi}, {ff}, {mx}, 0}};")
    decls.append(f"inline constexpr {ty} {tag}_ab[] = {{{lo}, {lo}, 0}};")
    decls.append(f"inline constexpr {ty} {tag}_ah[] = {{{lo}, {hi}, 0}};")
    sv, tr = f"std::basic_string_view<{ty}>", f"std::char_traits<{ty}>"
    for a, b in PAIRS:
        x, y = f"{tag}_{a}", f"{tag}_{b}"
        rows.append(f"{sv}({x}).compare({sv}({y}))")
        rows.append(f"{sv}({x}) < {sv}({y})")
        rows.append(f"({sv}({x}) <=> {sv}({y})) < 0")
        rows.append(f"{tr}::compare({x}, {y}, 1)")
        rows.append(f"{tr}::lt({ch[a]}, {ch[b]})")
        rows.append(f"std::basic_string<{ty}>({x}).compare({y})")
    rows += [f"{tr}::compare({tag}_ab, {tag}_ah, 2)", f"{tr}::compare({tag}_ah, {tag}_ab, 2)",
             f"{tr}::compare({tag}_hi, {tag}_lo, 0)", f"{sv}({tag}_ah).compare({sv}({tag}_ab))",
             f"{sv}({tag}_ab).compare({sv}({tag}_ah))", f"{sv}({tag}_ab).compare({sv}({tag}_lo))",
             f"{tr}::length({tag}_long)", f"{tr}::length({tag}_ff)",
             f"{tr}::find({tag}_long, 5, {hi}) - {tag}_long", f"{tr}::find({tag}_long, 5, {ff}) - {tag}_long",
             f"{tr}::find({tag}_long, 5, {mx}) - {tag}_long", f"{tr}::find({tag}_lo, 1, {hi}) == nullptr",
             f"{sv}({tag}_long).find({ff})", f"{tr}::eq({ff}, {ff})", f"{tr}::to_int_type({ff})",
             f"{tr}::not_eof(0)"]
head_at = src.index("int main()")
body = src[:head_at] + "\n".join(decls) + "\n" + \
    '#define VC(...) do { constexpr long long c = (long long)(__VA_ARGS__); ' \
    'std::printf("value %s = %lld\\n", #__VA_ARGS__, c); } while (0)\n' + src[head_at:]
end = body.rindex("    return 0;")
body = body[:end] + "".join(f"    VC({r});\n" for r in rows) + body[end:]
(here / "values.cpp").write_text(body)
print(f"{len(rows)} new rows, {len(decls)} declarations")
