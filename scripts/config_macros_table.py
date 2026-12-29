#!/usr/bin/env python3
"""The measured part of record 0011's closed list of macros (the amendment of 2026-12-28, (6); questions 2040 and 2154).

Writes src/backend/config_macros_measured.inc from the measurement that is committed under
internal/pending/cxx-library/s2/q2040/ (names-C.tsv and names-cpp.tsv: the names that one of the front end, gcc and clang alone
defines, or gives another value or type, per language; spelling.txt: the names with one value and type and another text;
names-spelled-used.tsv: those of them that a header's macros are written with, spelled_users.py;
names-features.tsv: the readers that define each
group F name (features.py); names-optimized.tsv: the names that -O2 alone defines; names-optimized-lost.tsv: the names that a compiler defines without -O2
and not with it (of those that gcc loses, not g++ alone, each that no other rule refuses wherever it is read is refused in
conditions: the intrinsics, which gcc defines as macros only without optimization; what g++ alone loses comes with a header of
its parallel mode, record 0011 (6), "not closed"); names-bodies.tsv: the function-like macros and the macros without a value
whose replacement lists differ, name, languages, the first reader that differs, a header, the front end's list and that
reader's, from Audit X3's comparison of every header's `-dM` listing; scripts/stdlib_macros.py keeps comparing them).  The
names that the measurement found and the list leaves off stand here, each with its reason, so that a new measurement's name is
refused until somebody gives a reason.

    python3 scripts/config_macros_table.py            writes the file
    python3 scripts/config_macros_table.py --check    fails unless the committed file is what this script writes
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MEASUREMENT = ROOT / "internal" / "pending" / "cxx-library" / "s2" / "q2040"
OUTPUT = ROOT / "src" / "backend" / "config_macros_measured.inc"
# The groups that are written by hand, and a row of one there
WRITTEN_GROUPS = ROOT / "src" / "backend" / "config_macros.cpp"
WRITTEN_ROW = re.compile(r'^    \{"(\w+)", [A-EH]\},', re.M)

C = "C"
CXX = "C++"
BOTH = frozenset((C, CXX))

# Names that the two files do not hold and the list takes, from the measurement's full table: the first is defined after other
# headers than in a compiler's build (both compilers predefine it, the front end does not), the second has another value in the
# front end alone.
EXTRA = {
    "_STDC_PREDEF_H": BOTH,
    "ATOMIC_CHAR8_T_LOCK_FREE": BOTH,
}

# Names that are read in code are refused and in a condition not: the value is the same for all three and only the type differs, so
# no `#if` takes a wrong arm.
CODE_ONLY = ("__cpp_concepts",)

# The readers of names-features.tsv: a group F name that all of them define differs in its value alone, so that a test of its
# presence is read (record 0011 (6)).
READERS = ("fe", "g++-16", "g++-15", "clang++-21")

# Group O: the names that a build with optimization (`-O2`; the build sets it and cerastes does not model it) defines and one
# without does not, refused in conditions alone.  From the listing names-optimized.tsv (optimized.py: gcc 16, gcc 15 and
# clang 21, C23 and C++20 over each library): the public ones are ordinary functions (measured first by Audit W2b, finding 2),
# the reserved ones glibc's internals.  A public name of a new listing is red until it is named here or left off with a reason.
OPTIMIZED_PUBLIC = """dgettext dngettext fread_unlocked fwrite_unlocked gettext htonl htons ngettext ntohl ntohs tolower
tolower_l toupper toupper_l""".split()
ON_GROUP_B = "it is on group B: refused wherever it is read"
LIBINTL = ("programs write it, and only <libintl.h> alone defines it again with -O, in C (record 0011 (6), \"not closed\")")
OPTIMIZED_LEFT_OFF = {name: ON_GROUP_B for name in ("_FORTIFY_SOURCE", "__OPTIMIZE__", "__STRINGS_FORTIFIED",
                                                    "__USE_EXTERN_INLINES")}
OPTIMIZED_LEFT_OFF.update({name: LIBINTL for name in ("NULL", "LC_GLOBAL_LOCALE", *(
    f"LC_{category}{mask}" for mask in ("", "_MASK") for category in (
        "ADDRESS", "ALL", "COLLATE", "CTYPE", "IDENTIFICATION", "MEASUREMENT", "MESSAGES", "MONETARY", "NAME", "NUMERIC",
        "PAPER", "TELEPHONE", "TIME")))})

# ---- the names left off, each with its reason ------------------------------------------------------------------------------------

# A compiler's intrinsic by its own name (a macro for the one and a function for the other): vector types are refused, and the
# scalar ones are the assembly lane's A1.  A condition can tell the two apart, so it is refused there.
INTRINSIC = "intrinsic"
# In C++ clang's <stdatomic.h> defines it as a macro, and `std::atomic_load` and the others are ordinary names: refused in
# conditions.  A program's own function of such a name behind <stdatomic.h> is not refused (record 0011 (6), "not closed").
ATOMIC = "atomic"
# Programs write it: refused in conditions.
WRITTEN = "written"
PRAGMA = "it has a rule of its own (a `_Pragma` operator is read by the preprocessing events)"
# The intrinsics whose presence is the same and whose replacement lists differ (names-bodies.tsv): no condition can tell them
# apart, and they use the compiler's builtins, which no verified program reaches.
BODY_INTRINSIC = """_MM_EXTRACT_FLOAT _MM_TRANSPOSE4_PS __cpuid __cpuid_count _bit_scan_forward _bit_scan_reverse _bswap64 _cvtss_sh
_kshiftli_mask16 _kshiftli_mask32 _kshiftli_mask64 _kshiftli_mask8 _kshiftri_mask16 _kshiftri_mask32 _kshiftri_mask64
_kshiftri_mask8 _popcnt32 _popcnt64 _xabort""".split()
# Of names-bodies.tsv, those whose list differs in its text alone, with the same value and type: names with another spelling.
# Every other name of the file that is not left off is a row of group I.
BODY_SPELLED = """_MM_CMPINT_GE _MM_CMPINT_GT _MM_FROUND_CEIL _MM_FROUND_FLOOR _MM_FROUND_NEARBYINT _MM_FROUND_NINT _MM_FROUND_RINT
_MM_FROUND_TRUNC __GLIBC_FLT_EVAL_METHOD __WCHAR_MAX __WCHAR_MIN""".split()
# Of names-bodies.tsv, those that differ inside their parentheses alone, with the same first and last token; a string made from a
# macro is refused.  On no list: glibc's <sys/cdefs.h> and the program may write them.
BODY_INSIDE = ("__THROW",)
# The names that programs write, with the languages in which each was measured to differ (names-ordinary.tsv).  A condition
# cannot test them; the three that are keywords to gcc have another text too.
WRITTEN_NAMES = {"static_assert": frozenset((C,)), "thread_local": frozenset((C,)), "noreturn": frozenset((CXX,)),
                 "FLT_ROUNDS": BOTH}
WRITTEN_SPELLED = ("static_assert", "thread_local", "noreturn")

# An intrinsic function by its name, the class `intrinsic-internal` of the measurement: the headers' constants and guards of that
# class (`_MM_ROUND_MASK`, `_MM_MALLOC_H_INCLUDED`) are taken.
INTRINSIC_FUNCTION = re.compile(r"_(m|mm|mm256|mm512)_")
# The intrinsics that the measurement's table has under the class `reserved-internal`.
RESERVED_INTRINSICS = """
_andn_u32 _andn_u64 _blsi_u32 _blsi_u64 _blsmsk_u32 _blsmsk_u64 _blsr_u32 _blsr_u64 _bswap _kand_mask16 _kandn_mask16
_knot_mask16 _kor_mask16 _kxnor_mask16 _kxor_mask16 _rdtscp _tile_2rpntlvwz0 _tile_2rpntlvwz0_internal _tile_2rpntlvwz0rs
_tile_2rpntlvwz0rs_internal _tile_2rpntlvwz0rst1 _tile_2rpntlvwz0rst1_internal _tile_2rpntlvwz0t1 _tile_2rpntlvwz0t1_internal
_tile_2rpntlvwz1 _tile_2rpntlvwz1_internal _tile_2rpntlvwz1rs _tile_2rpntlvwz1rs_internal _tile_2rpntlvwz1rst1
_tile_2rpntlvwz1rst1_internal _tile_2rpntlvwz1t1 _tile_2rpntlvwz1t1_internal _tile_cmmimfp16ps_internal
_tile_cmmrlfp16ps_internal _tile_conjtcmmimfp16ps _tile_conjtcmmimfp16ps_internal _tile_conjtfp16 _tile_conjtfp16_internal
_tile_cvtrowd2ps_internal _tile_cvtrowd2psi _tile_cvtrowd2psi_internal _tile_cvtrowps2bf16h_internal _tile_cvtrowps2bf16hi
_tile_cvtrowps2bf16hi_internal _tile_cvtrowps2bf16l_internal _tile_cvtrowps2bf16li _tile_cvtrowps2bf16li_internal
_tile_cvtrowps2phh_internal _tile_cvtrowps2phhi _tile_cvtrowps2phhi_internal _tile_cvtrowps2phl_internal _tile_cvtrowps2phli
_tile_cvtrowps2phli_internal _tile_dpbf16ps_internal _tile_dpbf8ps_internal _tile_dpbhf8ps_internal _tile_dpfp16ps_internal
_tile_dphbf8ps_internal _tile_dphf8ps_internal _tile_int8_dp_internal _tile_loadd_internal _tile_loaddrs_internal
_tile_loaddrst1 _tile_loaddrst1_internal _tile_mmultf32ps_internal _tile_movrow_internal _tile_movrowi _tile_movrowi_internal
_tile_stored_internal _tile_stream_loadd_internal _tile_stream_loaddrs _tile_tcmmimfp16ps _tile_tcmmimfp16ps_internal
_tile_tcmmrlfp16ps _tile_tcmmrlfp16ps_internal _tile_tdpbf16ps _tile_tdpbf16ps_internal _tile_tdpfp16ps
_tile_tdpfp16ps_internal _tile_tmmultf32ps _tile_tmmultf32ps_internal _tile_transposed _tile_transposed_internal
_tile_zero_internal _tzcnt_u16 _tzcnt_u32 _tzcnt_u64 _xgetbv _xsetbv
""".split()

ATOMIC_MACROS = """
atomic_compare_exchange_strong atomic_compare_exchange_strong_explicit atomic_compare_exchange_weak
atomic_compare_exchange_weak_explicit atomic_exchange atomic_exchange_explicit atomic_fetch_add atomic_fetch_add_explicit
atomic_fetch_and atomic_fetch_and_explicit atomic_fetch_or atomic_fetch_or_explicit atomic_fetch_sub atomic_fetch_sub_explicit
atomic_fetch_xor atomic_fetch_xor_explicit atomic_flag_clear atomic_flag_clear_explicit atomic_flag_test_and_set
atomic_flag_test_and_set_explicit atomic_init atomic_is_lock_free atomic_load atomic_load_explicit atomic_signal_fence
atomic_store atomic_store_explicit atomic_thread_fence kill_dependency
""".split()

# The names that are not refused wherever read: the reason says what is done with each instead.
LEFT_OFF = {name: INTRINSIC for name in RESERVED_INTRINSICS}
LEFT_OFF.update({name: ATOMIC for name in ATOMIC_MACROS})
LEFT_OFF["_Pragma"] = PRAGMA
# Not in names-C.tsv or names-cpp.tsv (the measurement put them in names-ordinary.tsv); FLT_EVAL_METHOD and BITINT_MAXWIDTH of that
# file are refused through the listed names that they reach.
LEFT_OFF.update({name: WRITTEN for name in WRITTEN_NAMES})


def read_names(path: Path) -> dict[str, str]:
    """name -> class, from one of the measurement's files."""
    out = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        fields = line.split("\t")
        out[fields[0]] = fields[1]
    return out


def read_lost(path: Path) -> dict[str, frozenset[str]]:
    """name -> languages, of the names of names-optimized-lost.tsv that a gcc reader (not g++ alone) loses with -O2."""
    out = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        name, readers = line.split("\t")[:2]
        readers = readers.split(",")
        if any(r.startswith("gcc") for r in readers):
            out[name] = frozenset(C if r.startswith("gcc") else CXX for r in readers
                                  if r.startswith(("gcc", "g++")))
    return out


def read_bodies(path: Path) -> dict[str, frozenset[str]]:
    """name -> languages, from names-bodies.tsv."""
    out = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        fields = line.split("\t")
        out[fields[0]] = frozenset(fields[1].split(","))
    return out


def read_features(path: Path) -> dict[str, frozenset[str]]:
    """name -> the readers that define it, from names-features.tsv."""
    out = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        name, readers = line.split("\t")
        out[name] = frozenset(readers.split(",")) if readers else frozenset()
    return out


def measured_rows(measurement: Path = MEASUREMENT) -> list[tuple[str, str, frozenset[str], str]]:
    """(name, group, languages, where), sorted by name; ValueError on a measured name that is left off without a reason."""
    per_language = {C: read_names(measurement / "names-C.tsv"), CXX: read_names(measurement / "names-cpp.tsv")}
    languages: dict[str, set[str]] = {}
    conditions: dict[str, set[str]] = {name: set(langs) for name, langs in WRITTEN_NAMES.items()}
    classes: dict[str, str] = {}
    for language, names in per_language.items():
        for name, cls in names.items():
            classes[name] = cls
            intrinsic = (cls == "intrinsic-internal" and INTRINSIC_FUNCTION.match(name)) or LEFT_OFF.get(name) == INTRINSIC
            if intrinsic or (LEFT_OFF.get(name) == ATOMIC and language == CXX):
                conditions.setdefault(name, set()).add(language)
            elif LEFT_OFF.get(name) != PRAGMA:
                languages.setdefault(name, set()).add(language)
    for name, langs in EXTRA.items():
        languages.setdefault(name, set()).update(langs)
    bodies = read_bodies(measurement / "names-bodies.tsv")
    for name, langs in bodies.items():
        if name not in BODY_INTRINSIC and name not in BODY_SPELLED and name not in BODY_INSIDE:
            languages.setdefault(name, set()).update(langs)
    by_hand = set(WRITTEN_ROW.findall(WRITTEN_GROUPS.read_text(encoding="utf-8")))
    for name, langs in read_lost(measurement / "names-optimized-lost.tsv").items():
        if name not in languages and name not in by_hand:
            conditions.setdefault(name, set()).update(langs)
    unused = sorted(set(LEFT_OFF) - set(classes) - set(WRITTEN_NAMES))
    if unused:
        raise ValueError("left off but not measured: " + " ".join(unused))
    unused = sorted((set(BODY_INTRINSIC) | set(BODY_SPELLED) | set(BODY_INSIDE)) - set(bodies))
    if unused:
        raise ValueError("named but not in names-bodies.tsv: " + " ".join(unused))
    both = sorted(set(languages) & set(conditions))
    if both:
        raise ValueError("refused wherever read and in conditions alone: " + " ".join(both))
    rows = []
    features = read_features(measurement / "names-features.tsv")
    for name, langs in languages.items():
        group = "F" if name.startswith("__cpp_") else "I"
        where = "in_code" if name in CODE_ONLY else "everywhere"
        if group == "F" and where == "everywhere":
            if name not in features:
                raise ValueError("a group F name without its readers in names-features.tsv: " + name)
            if features[name] >= set(READERS):
                where = "beyond_presence"
        rows.append((name, group, frozenset(langs), where))
    rows += [(name, "I", frozenset(langs), "in_conditions") for name, langs in conditions.items()]
    return sorted(rows + optimized_rows(measurement, set(languages) | set(conditions)))


def optimized_rows(measurement: Path, measured_without: set[str]) -> list[tuple[str, str, frozenset[str], str]]:
    """Group O's rows; `measured_without`: the names that the other measurement lists."""
    listing = {}
    for line in (measurement / "names-optimized.tsv").read_text(encoding="utf-8").splitlines():
        name, langs = line.split("\t")[:2]
        listing[name] = frozenset(langs.split(","))
    unnamed = sorted(name for name in listing
                     if not name.startswith("_") and name not in OPTIMIZED_PUBLIC and name not in OPTIMIZED_LEFT_OFF)
    if unnamed:
        raise ValueError("a public name of names-optimized.tsv is neither taken nor left off: " + " ".join(unnamed))
    unused = sorted((set(OPTIMIZED_PUBLIC) | set(OPTIMIZED_LEFT_OFF)) - set(listing))
    if unused:
        raise ValueError("named for group O but not in names-optimized.tsv: " + " ".join(unused))
    both = sorted(measured_without & set(listing) - set(OPTIMIZED_LEFT_OFF))
    if both:
        raise ValueError("measured without -O too, so refused wherever read: " + " ".join(both))
    return [(name, "O", langs, "in_conditions") for name, langs in listing.items() if name not in OPTIMIZED_LEFT_OFF]


def spellings(measurement: Path = MEASUREMENT) -> list[str]:
    measured = set((measurement / "spelling.txt").read_text(encoding="utf-8").split())
    return sorted(measured | set(BODY_SPELLED) | set(WRITTEN_SPELLED))


def used_spellings(measurement: Path = MEASUREMENT) -> list[str]:
    """The names of `spellings` that a macro of a header of gcc or clang is written with (names-spelled-used.tsv)."""
    lines = (measurement / "names-spelled-used.tsv").read_text(encoding="utf-8").splitlines()
    return sorted({line.split("\t")[0] for line in lines} & set(spellings(measurement)))


def row_text(name: str, group: str, langs: frozenset[str], where: str) -> str:
    fields = [f'"{name}"', group]
    if langs != BOTH or where != "everywhere":
        fields += ["true" if C in langs else "false", "true" if CXX in langs else "false"]
    if where != "everywhere":
        fields.append(f"ConfigWhere::{where}")
    return "    {" + ", ".join(fields) + "},\n"


def generate(measurement: Path = MEASUREMENT) -> str:
    out = ["// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.\n",
           "// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception\n",
           "//\n",
           "// Generated by scripts/config_macros_table.py from internal/pending/cxx-library/s2/q2040/ (decision 0011, the amendment of\n",
           "// 2026-12-28, (6)).  Do not edit: change the script or the measurement, and run the script.  Included by config_macros.cpp,\n",
           "// which names the groups.\n",
           "\n",
           "// clang-format off\n",
           "const ConfigMacro kMeasuredMacros[] {\n"]
    out += [row_text(*row) for row in measured_rows(measurement)]
    out += ["};\n",
            "\n",
            "// The names with one value and type and another text in gcc than in clang and the front end, sorted.\n",
            "const char* const kOtherSpellings[] {\n"]
    out += [f'    "{name}",\n' for name in spellings(measurement)]
    out += ["};\n",
            "\n",
            "// Those of them that a macro of a header of gcc or clang is written with, sorted.\n",
            "const char* const kUsedSpellings[] {\n"]
    out += [f'    "{name}",\n' for name in used_spellings(measurement)]
    out += ["};\n",
            "// clang-format on\n"]
    return "".join(out)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true", help="compare the committed file instead of writing it")
    args = parser.parse_args(argv)
    text = generate()
    if not args.check:
        OUTPUT.write_text(text, encoding="utf-8")
        return 0
    if not OUTPUT.is_file() or OUTPUT.read_text(encoding="utf-8") != text:
        print(f"config_macros_table: {OUTPUT.relative_to(ROOT)} is not what the script writes from the measurement; "
              "run python3 scripts/config_macros_table.py and review the difference", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
