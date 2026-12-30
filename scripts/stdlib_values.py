#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The sizes, values and types of the C++ library that the front end gives are the ones its build's compilers give
(decision 0083 item 7).

  stdlib_values.py [--rows REGEX] [--match REGEX] [--rows-file FILE] [--all] [-j N]

`scripts/stdlib_values.txt` lists what is asked, one row per line:

  [known edg-NNNN | differ TEST ] [CONDITION ] KIND TEXT

CONDITION is a comma-separated list of `libstdc++` or `libc++`, each with an optional `>=N`, `<=N`, `=N`, `<N` or `>N`
(none: every library).  KIND is `include` (a header), `decl` (a line at namespace scope), `sizeof T`, `alignof T`,
`value E` (a constant expression, compared as `long long`), `same A , B` (`std::is_same_v`) or `signed T` (an
enumeration's underlying type).  A `#` or `//` line is a comment.  A line `group` starts a translation unit of its own: the
`include` and `decl` rows after it are that unit's, so that no unit holds more headers than its rows need (the front end
parses a unit's headers before its first row).  A row that is listed twice is read once.

For each library of CERASTES_CXX_LIBRARIES, the compilers that have it (clang, and g++ of its major) print every value,
each with `-O0` and `-O2`; g++, clang and the front end, with the words that `cerastes verify` gives it, then read every
printed value as a static assertion.  Red: a row that the compilers print differently; a row on which the front end's
verdict is not the compilers'; a row that does not compile; a row that no reader's assertion holds.

`known edg-NNNN` marks a row (a `value` row: a library call that the front end folds) on which the front end differs, by
a bug of internal/edg_bugs; it is red when the front end agrees again.  `differ TEST` marks a row on which g++ and clang
differ, or that only one of them compiles: TEST is a `rejected` test under a `negative/` directory, one of whose refused
lines holds the row's text (spaces aside), so that cerastes refuses the row's type.  It is red when the two agree again.
A marked line marks the plain row of its KIND and TEXT where there is one, in the libraries of its own CONDITION, and is
otherwise a row itself.

A libstdc++ library with no g++ of its major is judged by clang and the front end, and said by name; for the default
library that is red.  No clang: the check does not run.  `--rows` and `--match` run a part.  Exit status 0: nothing red;
1: something; 2: the check did not run."""

from __future__ import annotations

import argparse
import concurrent.futures
import dataclasses
import re
import shutil
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402
import stdlib_macros as sm  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ROWS_FILE = ROOT / "scripts" / "stdlib_values.txt"
EDG_BUGS = ROOT / "internal" / "edg_bugs"
TIMEOUT_S = 900
# The most rows of one translation unit; the front end's time grows faster than its rows.
CHUNK = 1000
# A compile is repeated without the rows that did not compile, at most this often.
ROUNDS = 4
KINDS = ("include", "decl", "sizeof", "alignof", "value", "same", "signed")
CONDITION = re.compile(r"(libstdc\+\+|libc\+\+)(?:(>=|<=|=|<|>)(\d+))?")
SIGNED = ("template <class T> constexpr bool cerastes_values_signed() { if constexpr (std::is_enum_v<T>) "
          "{ return std::is_signed_v<std::underlying_type_t<T>>; } else { return std::is_signed_v<T>; } }")
CANARY = "R-canary"
STANDARD = "-std=c++20"
FRONT_END = "front end"
FRONT_END_WORDS = ("--error_limit=1000000",)
# The one error that makes an assertion false, in the three readers' words.
ASSERTION = re.compile(r"static.?assert(?:ion)? failed")
EDG_ERROR = re.compile(r'^"(?P<file>[^"]+)", line (?P<line>\d+): (?:catastrophic |internal )?error\b(?P<text>.*)$')
GNU_ERROR = re.compile(r"^(?P<file>[^:\s][^:]*):(?P<line>\d+):\d+: (?:fatal )?error: (?P<text>.*)$")
OTHER_ERROR = re.compile(r"(?:^|: )(?:catastrophic error|internal error|internal compiler error|fatal error|error):"
                         r"|^Command-line error")


@dataclasses.dataclass(frozen=True)
class Value:
    """One row of the list: `mark` is "", "known" or "differ", `why` its bug or its test, `marked` the libraries where the
    mark holds."""

    condition: tuple[tuple[str, str, int], ...]
    kind: str
    text: str
    mark: str = ""
    why: str = ""
    marked: tuple[tuple[str, str, int], ...] = ()
    group: int = 0

    def name(self) -> str:
        return f"{self.kind} {self.text}"

    def applies(self, family: str, major: int) -> bool:
        return holds(self.condition, family, major)

    def mark_in(self, family: str, major: int) -> str:
        return self.mark if holds(self.marked, family, major) else ""

    def expression(self) -> str:
        if self.kind == "same":
            a, b = self.text.split(" , ")
            return f"std::is_same_v<{a}, {b}>"
        if self.kind == "signed":
            return f"cerastes_values_signed<{self.text}>()"
        if self.kind == "value":
            return self.text
        return f"{self.kind}({self.text})"


def holds(condition: tuple[tuple[str, str, int], ...], family: str, major: int) -> bool:
    if not condition:
        return True
    compare = {"": lambda a, b: True, ">=": int.__ge__, "<=": int.__le__, "=": int.__eq__, "<": int.__lt__,
               ">": int.__gt__}
    return any(f == family and compare[op](major, n) for f, op, n in condition)


def parse_condition(word: str) -> tuple[tuple[str, str, int], ...] | None:
    out = []
    for part in word.split(","):
        m = CONDITION.fullmatch(part)
        if not m:
            return None
        out.append((m.group(1), m.group(2) or "", int(m.group(3) or 0)))
    return tuple(out)


def refuses(test: Path, value: Value) -> bool:
    """Whether cerastes refuses the row's type in `test`: a `rejected` test, one of whose diagnostics is at a line of the
    test that holds the row's text, spaces aside."""
    try:
        expected = rt.parse_header(test.read_text(), test.suffix)
    except rt.HeaderError:
        return False
    lines = test.read_text().split("\n")
    want = "".join(value.text.split())
    return expected.kind == "rejected" and any(
        d.file is None and 0 < d.line <= len(lines) and want in "".join(lines[d.line - 1].split()) for d in expected.diags)


def parse_rows(text: str, path: str = "rows", root: Path = ROOT) -> list[Value]:
    """The list's rows, without repetitions, each mark on its row."""
    out: dict[tuple, Value] = {}
    marks: dict[tuple[str, str], Value] = {}
    group = 0
    for number, line in enumerate(text.split("\n"), 1):
        line = line.strip()
        if not line or line.startswith(("//", "#")):
            continue
        if line == "group":
            group += 1
            continue

        def bad(what: str) -> rt.UsageError:
            return rt.UsageError(f"{path}:{number}: {what}: {line}")

        mark, why, rest = "", "", line
        head = rest.split(None, 1)
        if head[0] in ("known", "differ"):
            words = rest.split(None, 2)
            if len(words) < 3:
                raise bad("a mark needs its bug or test and a row")
            mark, why, rest = words
        condition: tuple = ()
        head = rest.split(None, 1)
        if head and head[0].startswith(("libstdc++", "libc++")):
            condition = parse_condition(head[0])
            if condition is None or len(head) < 2:
                raise bad("no condition and row")
            rest = head[1]
        words = rest.split(None, 1)
        if len(words) < 2 or words[0] not in KINDS:
            raise bad("no kind of " + ", ".join(KINDS) + " with its text")
        kind, body = words[0], words[1].strip()
        if kind == "same" and len(body.split(" , ")) != 2:
            raise bad("`same` takes two types with ` , ` between them")
        if mark and kind in ("include", "decl"):
            raise bad("an include or a declaration carries no mark")
        if mark == "known":
            if kind != "value":
                raise bad("only a `value` row (a library call that the front end folds) is known")
            m = re.fullmatch(r"edg-(\d{4})", why)
            if not m or not any(list(d.glob(f"{m.group(1)}-*.md")) for d in (root / "internal" / "edg_bugs",
                                                                            root / "internal" / "edg_bugs" / "upstreamed")):
                raise bad("`known` takes edg-NNNN, a bug of internal/edg_bugs")
        value = Value(condition, kind, body, mark, why, condition if mark else (), group)
        if mark == "differ":
            test = root / why
            if not (why.startswith("tests/") and "negative" in Path(why).parts[:-1] and test.is_file()):
                raise bad("`differ` takes a test under a `negative/` directory")
            if not refuses(test, value):
                raise bad(f"`{why}` has no `expect: rejected` line at a line that holds `{value.text}`")
        if not mark:
            # an include or a declaration is its unit's own; any other row is read once
            own = group if kind in ("include", "decl") else None
            out.setdefault((condition, kind, body, own), value)
        elif marks.setdefault((kind, body), value) != value:
            raise bad("the row is marked twice")
    for (kind, body), value in marks.items():
        plain = [key for key in out if key[1:3] == (kind, body)]
        for key in plain:
            out[key] = dataclasses.replace(out[key], mark=value.mark, why=value.why, marked=value.marked)
        if not plain:
            out[(value.condition, kind, body, None)] = value
    return list(out.values())


@dataclasses.dataclass(frozen=True)
class Library:
    label: str                       # "libstdc++-16", "libc++-21"
    family: str
    major: int
    front: tuple[str, ...]           # the front end's words
    clang: tuple[str, ...]           # clang's words for this library
    gxx: str                         # the g++ of this library's major, or ""
    default: bool                    # the library that `cerastes verify` reads with no `--stdlib=`

    def compilers(self) -> tuple[str, ...]:
        return ("g++", "clang") if self.gxx else ("clang",)


def find_gxx(env: dict[str, str], major: int) -> str:
    """CERASTES_GCC_CXX where its major is this one, else `g++-<major>` of PATH."""
    for candidate in (env.get("CERASTES_GCC_CXX", ""), shutil.which(f"g++-{major}", path=env.get("PATH")) or ""):
        if not candidate:
            continue
        try:
            proc = rt.run_in_group([candidate, "-dumpversion"], env, TIMEOUT_S, text=True)
        except OSError:
            continue
        if proc.returncode == 0 and proc.stdout.strip().split(".")[0] == str(major):
            return candidate
    return ""


def make_libraries(env: dict[str, str]) -> list[Library]:
    default = env.get("CERASTES_CXX_LIBRARIES", "").split()[:1]
    out = []
    for index, row in enumerate(sm.make_rows(env)):
        family, major = row.label.rsplit("-", 1)
        if not major.isdigit():
            raise rt.UsageError(f"{row.label}: no major version in build/env.sh")
        gxx = find_gxx(env, int(major)) if family == "libstdc++" else ""
        out.append(Library(row.label, family, int(major), row.front, row.clang, gxx,
                           index == 0 and bool(default) and default[0].startswith(family)))
    return out


@dataclasses.dataclass
class Unit:
    """One translation unit: the lines and, by line number, the index of the row that stands there (None: the preamble)."""

    lines: list[str] = dataclasses.field(default_factory=list)
    rows: dict[int, int] = dataclasses.field(default_factory=dict)

    def add(self, line: str, row: int | None = None) -> None:
        self.lines.append(line)
        if row is not None:
            self.rows[len(self.lines)] = row

    def source(self) -> str:
        return "\n".join(self.lines) + "\n"


def preamble(values: list[Value], chosen: list[int], printing: bool, dropped: set[int]) -> Unit:
    unit = Unit()
    for header in ("cstdio", "type_traits") if printing else ("type_traits",):
        unit.add(f"#include <{header}>")
    for index in chosen:
        if values[index].kind == "include" and index not in dropped:
            unit.add(f"#include <{values[index].text.strip('<>')}>", index)
    unit.add(SIGNED)
    for index in chosen:
        if values[index].kind == "decl" and index not in dropped:
            unit.add(values[index].text, index)
    return unit


def print_unit(values: list[Value], chosen: list[int], part: list[int], dropped: set[int]) -> Unit:
    """The program that prints "<index> <value>" for the rows of `part`; `chosen` gives the preamble."""
    unit = preamble(values, chosen, True, dropped)
    unit.add("int main()")
    unit.add("{")
    for index in part:
        if index not in dropped:
            unit.add(f"    {{ constexpr long long c = (long long)({values[index].expression()}); "
                     f'std::printf("{index} %lld\\n", c); }}', index)
    unit.add("    return 0;")
    unit.add("}")
    return unit


def literal(value: int) -> str:
    # the least `long long` has no literal of its own
    return "(-9223372036854775807LL - 1)" if value == -2**63 else f"{value}LL"


def assert_unit(values: list[Value], chosen: list[int], part: list[int], printed: dict[int, int],
                dropped: set[int]) -> Unit:
    unit = preamble(values, chosen, False, dropped)
    for index in part:
        if index in printed and index not in dropped:
            unit.add(f'static_assert((long long)({values[index].expression()}) == {literal(printed[index])}, "R{index}");',
                     index)
    # the last line fails in every reader that read to the end
    unit.add(f'static_assert(sizeof(char) == 2, "{CANARY}");')
    return unit


def diagnostics(output: str, source: str = "t.cpp") -> list[tuple[int | None, str]]:
    """(the line of `source` that an error names, or None; the error's text) for each error of the three readers."""
    lines = output.split("\n")
    heads: list[tuple[int, str, int, str]] = []
    others: list[tuple[int | None, str]] = []
    for at, line in enumerate(lines):
        m = EDG_ERROR.match(line) or GNU_ERROR.match(line)
        if m:
            heads.append((at, m.group("file"), int(m.group("line")), m.group("text")))
        elif OTHER_ERROR.search(line):
            others.append((None, line))
    out: list[tuple[int | None, str]] = []
    for number, (at, name, line, text) in enumerate(heads):
        if Path(name).name == source:
            out.append((line, text))
            continue
        # an error inside a header: the row is named by the notes after it (clang), the context lines after it (the front
        # end) or the "required from" lines before it (g++)
        end = heads[number + 1][0] if number + 1 < len(heads) else len(lines)
        start = heads[number - 1][0] + 1 if number else 0
        after = re.compile(rf'(?:^|/){re.escape(source)}:(\d+):\d+: note|at line (\d+) of "(?:[^"]*/)?{re.escape(source)}"')
        before = re.compile(rf"(?:^|/){re.escape(source)}:(\d+):\d+:\s+required ")
        found = [m for m in (after.search(l) for l in lines[at + 1:end]) if m]
        if not found:
            found = [m for m in (before.search(l) for l in lines[start:at]) if m]
        row = int(next(g for g in found[0].groups() if g)) if found else None
        out.append((row, f"{name}: {text}"))
    return out + others


class Readers:
    """The three readers over one translation unit, each in its own directory."""

    def __init__(self, env: dict[str, str], tmp: Path):
        self.env, self.tmp = env, tmp

    def command(self, library: Library, who: str) -> list[str]:
        if who == FRONT_END:
            return [self.env["CERASTES_FE"], *library.front, *FRONT_END_WORDS]
        if who == "g++":
            return [library.gxx, STANDARD, "-w", "-fmax-errors=0"]
        return [self.env["CERASTES_CLANG_CXX"], STANDARD, "-w", "-ferror-limit=0", *library.clang]

    def in_directory(self, source: str, run):
        directory = Path(tempfile.mkdtemp(dir=self.tmp))
        try:
            (directory / "t.cpp").write_text(source)
            return run(directory)
        finally:
            shutil.rmtree(directory, ignore_errors=True)

    def check(self, library: Library, who: str, source: str) -> tuple[int, str]:
        """The reader's status and output for a unit that it only reads."""
        command = self.command(library, who) + ([] if who == FRONT_END else ["-fsyntax-only"])

        def run(directory: Path) -> tuple[int, str]:
            proc = rt.run_in_group([*command, "t.cpp"], self.env, TIMEOUT_S, cwd=directory, text=True)
            return proc.returncode, proc.stdout + proc.stderr

        return self.in_directory(source, run)

    def execute(self, library: Library, who: str, level: str, source: str) -> tuple[int, str, str]:
        """(status, diagnostics, the program's output): compiled, linked and run."""

        def run(directory: Path) -> tuple[int, str, str]:
            command = [*self.command(library, who), level, "-o", "a.out", "t.cpp"]
            proc = rt.run_in_group(command, self.env, TIMEOUT_S, cwd=directory, text=True)
            if proc.returncode != 0:
                return proc.returncode, proc.stdout + proc.stderr, ""
            ran = rt.run_in_group([str(directory / "a.out")], self.env, TIMEOUT_S, cwd=directory, text=True)
            return ran.returncode, ran.stderr, ran.stdout

        return self.in_directory(source, run)


@dataclasses.dataclass
class Result:
    """What one unit's reading gave: the values or verdicts by row, the rows that did not compile with the first error,
    and the errors that name no row."""

    values: dict[int, int] = dataclasses.field(default_factory=dict)
    verdicts: dict[int, bool] = dataclasses.field(default_factory=dict)
    broken: dict[int, str] = dataclasses.field(default_factory=dict)
    errors: list[str] = dataclasses.field(default_factory=list)


def print_values(readers: Readers, library: Library, who: str, level: str, values: list[Value], chosen: list[int],
                 part: list[int]) -> Result:
    result = Result()
    for _ in range(ROUNDS):
        unit = print_unit(values, chosen, part, set(result.broken))
        status, messages, printed = readers.execute(library, who, level, unit.source())
        if status == 0:
            for line in printed.split("\n"):
                words = line.split()
                if len(words) == 2:
                    result.values[int(words[0])] = int(words[1])
            missing = [i for i in unit.rows.values() if values[i].kind not in ("include", "decl") and i not in result.values]
            if missing:
                result.errors.append(f"the program printed no value for {len(missing)} rows: {values[missing[0]].name()}")
            return result
        new = {}
        unnamed = []
        for line, text in diagnostics(messages):
            if line in unit.rows:
                new.setdefault(unit.rows[line], text)
            else:
                unnamed.append(text)
        if not new:
            result.errors.append(unnamed[0] if unnamed else f"status {status}: {messages.strip()[:300]}")
            return result
        result.broken.update(new)
    result.errors.append(f"rows still do not compile after {ROUNDS} attempts")
    return result


def read_assertions(readers: Readers, library: Library, who: str, unit: Unit) -> Result:
    result = Result()
    status, messages = readers.check(library, who, unit.source())
    canary = len(unit.lines)
    finished = False
    for line, text in diagnostics(messages):
        row = unit.rows.get(line) if line is not None else None
        if line == canary and ASSERTION.search(text) and CANARY in text:
            finished = True
        elif row is None:
            result.errors.append(text)
        elif ASSERTION.search(text) and re.search(rf"\bR{row}\b", text):
            result.verdicts.setdefault(row, False)
        else:
            result.broken.setdefault(row, text)
    if not finished:
        result.errors.append(f"status {status}, and the last assertion was not reached: {messages.strip()[:300]}")
    elif not result.errors:
        for row in unit.rows.values():
            if row not in result.broken:
                result.verdicts.setdefault(row, True)
    return result


@dataclasses.dataclass
class Report:
    red: list[str] = dataclasses.field(default_factory=list)
    notes: list[str] = dataclasses.field(default_factory=list)
    known: int = 0


def judge(library: Library, values: list[Value], printed: dict[tuple[str, str], Result], read: dict[str, Result],
          chosen: list[int], report: Report) -> dict[str, int]:
    """The red lines of one library, and how many rows each reader judged."""
    where = f"stdlib_values: {library.label}: "
    for who, result in [*((f"{w} {level}", r) for (w, level), r in printed.items()), *read.items()]:
        for error in dict.fromkeys(result.errors):
            report.red.append(f"{where}{who}: {error}")
    judged = {who: 0 for who in (*library.compilers(), FRONT_END)}
    for index in chosen:
        value = values[index]
        name = value.name()
        broken = {f"{w} {level}": r.broken[index] for (w, level), r in printed.items() if index in r.broken}
        broken.update({who: r.broken[index] for who, r in read.items() if index in r.broken})
        mark = value.mark_in(library.family, library.major)
        # only g++ and clang together can differ: libc++ is vouched by clang alone, so its rows are never excused
        excused = mark == "differ" and library.gxx != ""
        compiling = {w for w, level in printed if index not in printed[(w, level)].broken}
        if excused and len(compiling) == 1:
            report.known += 1
            continue
        if broken:
            who, text = next(iter(broken.items()))
            report.red.append(f"{where}{name}: does not compile for {', '.join(broken)}: {text.strip()}")
            continue
        if value.kind in ("include", "decl"):
            continue
        for who, result in read.items():
            judged[who] += index in result.verdicts
        shown = {f"{w} {level}": r.values[index] for (w, level), r in printed.items() if index in r.values}
        verdicts = {who: r.verdicts[index] for who, r in read.items() if index in r.verdicts}
        if excused:
            if len(set(shown.values())) > 1:
                report.known += 1
                continue
            report.red.append(f"{where}{name}: the compilers agree again: remove `differ {value.why}`")
        elif len(set(shown.values())) > 1:
            report.red.append(f"{where}{name}: the compilers differ: "
                              + ", ".join(f"{who} {v}" for who, v in shown.items()))
            continue
        if not shown or FRONT_END not in verdicts:
            continue
        compilers = {who: v for who, v in verdicts.items() if who != FRONT_END}
        agreed = len(compilers) > 0 and len(set(verdicts.values())) == 1
        printed_value = next(iter(shown.values()))
        if mark == "known":
            if agreed:
                report.red.append(f"{where}{name}: the front end agrees again: remove `known {value.why}`")
            elif len(set(compilers.values())) == 1 and all(compilers.values()):
                report.known += 1
            else:
                report.red.append(f"{where}{name}: known {value.why}, but a compiler's assertion of {printed_value} fails")
        elif not agreed:
            report.red.append(f"{where}{name}: the value is {printed_value}; as a static assertion "
                              + ", ".join(f"{who} {'holds it' if v else 'fails it'}" for who, v in verdicts.items()))
        elif not verdicts[FRONT_END]:
            report.red.append(f"{where}{name}: no reader's assertion holds the printed value {printed_value}")
    for who, count in judged.items():
        if count == 0 and any(values[i].kind not in ("include", "decl") for i in chosen):
            report.red.append(f"{where}{who} judged no row")
    return judged


def split(rows: list[int]) -> list[list[int]]:
    return [rows[at:at + CHUNK] for at in range(0, len(rows), CHUNK)]


def merge(results: list[Result]) -> Result:
    out = Result()
    for r in results:
        out.values.update(r.values)
        out.verdicts.update(r.verdicts)
        out.broken.update(r.broken)
        out.errors.extend(r.errors)
    return out


def units_of(values: list[Value], chosen: list[int]) -> list[tuple[list[int], list[int]]]:
    """For each translation unit of a library: (the rows of its group, the ones among them that it asks)."""
    groups: dict[int, list[int]] = {}
    for index in chosen:
        groups.setdefault(values[index].group, []).append(index)
    return [(rows, part) for rows in groups.values()
            for part in split([i for i in rows if values[i].kind not in ("include", "decl")])]


def submit_printing(readers, library: Library, values: list[Value], chosen: list[int], level: str, pool) -> dict:
    return {(who, level): [pool.submit(print_values, readers, library, who, level, values, rows, part)
                           for rows, part in units_of(values, chosen)]
            for who in library.compilers()}


def submit_reading(readers, library: Library, values: list[Value], chosen: list[int], printing: dict, pool):
    """Waits for the library's values printed at -O0 and submits the three readers' units over them."""
    printed = {key: merge([f.result() for f in futures]) for key, futures in printing.items()}
    # the asserted value is the first compiler's; where it printed none, clang's
    values_of = {**printed[("clang", "-O0")].values, **printed[(library.compilers()[0], "-O0")].values}
    dropped = set()
    for result in printed.values():
        dropped |= set(result.broken)
    reading = {}
    for who in (*library.compilers(), FRONT_END):
        reading[who] = [pool.submit(read_assertions, readers, library, who,
                                    assert_unit(values, rows, part, values_of, dropped))
                        for rows, part in units_of(values, chosen)]
    return printed, reading


def check(env: dict[str, str], values: list[Value], library_filter: str, match: str, jobs: int,
          libraries: list[Library] | None = None) -> tuple[Report, list[tuple[Library, dict[str, int]]]]:
    if not env.get("CERASTES_CLANG_CXX") or not shutil.which(env["CERASTES_CLANG_CXX"]):
        raise rt.UsageError(f"no clang (CERASTES_CLANG_CXX={env.get('CERASTES_CLANG_CXX', '')!r}): no library's values "
                            "can be printed")
    libraries = [l for l in (make_libraries(env) if libraries is None else libraries) if re.search(library_filter, l.label)]
    if not libraries:
        raise rt.UsageError(f"no library matches --rows {library_filter!r}")
    report = Report()
    judged = []
    with tempfile.TemporaryDirectory(prefix="stdlib-values-") as tmp:
        readers = Readers(env, Path(tmp))
        with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
            printing = []
            for library in libraries:
                if library.family == "libstdc++" and not library.gxx:
                    line = (f"stdlib_values: {library.label}: no g++ of major {library.major}: its values are clang's and "
                            "the front end's alone")
                    (report.red if library.default else report.notes).append(line)
                chosen = [i for i, v in enumerate(values) if v.applies(library.family, library.major)
                          and (v.kind in ("include", "decl") or re.search(match, v.name()))]
                if not match and all(values[i].kind in ("include", "decl") for i in chosen):
                    report.red.append(f"stdlib_values: {library.label}: the list asks nothing of this library")
                printing.append((library, chosen, submit_printing(readers, library, values, chosen, "-O0", pool)))
            # the front end's units are the long ones: they are submitted before the prints at -O2
            reading = [(library, chosen, submit_reading(readers, library, values, chosen, prints, pool))
                       for library, chosen, prints in printing]
            later = [submit_printing(readers, library, values, chosen, "-O2", pool) for library, chosen, _ in reading]
            for (library, chosen, (printed, units)), prints in zip(reading, later):
                printed.update({key: merge([f.result() for f in futures]) for key, futures in prints.items()})
                read = {who: merge([f.result() for f in each]) for who, each in units.items()}
                judged.append((library, judge(library, values, printed, read, chosen, report)))
    return report, judged


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--rows", default="", help="run the libraries whose name matches")
    parser.add_argument("--match", default="", help="run the rows whose `KIND TEXT` matches")
    parser.add_argument("--rows-file", type=Path, default=ROWS_FILE, help="default scripts/stdlib_values.txt")
    parser.add_argument("--all", action="store_true", help="print every red line")
    parser.add_argument("-j", "--jobs", type=int, default=None, help="default CERASTES_JOBS, else half the CPUs")
    args = parser.parse_args(argv)
    env = rt.load_env()
    try:
        rt.require(env, "CERASTES_VERIFY", "CERASTES_FE", "CERASTES_CLANG_CXX", "CERASTES_CXX_LIBRARIES", "EDG_BASE")
        values = parse_rows(args.rows_file.read_text(), str(args.rows_file))
        report, judged = check(env, values, args.rows, args.match, args.jobs or rt.default_jobs())
    except (rt.UsageError, OSError) as err:
        print(f"stdlib_values.py: the check did not run: {err}", file=sys.stderr)
        return 2
    for line in report.red if args.all else report.red[:60]:
        print(line)
    if not args.all and len(report.red) > 60:
        print(f"stdlib_values: {len(report.red) - 60} more (--all prints them)")
    for line in report.notes:
        print(line)
    counts = "; ".join(f"{library.label}: " + ", ".join(f"{who} {n}" for who, n in by.items()) for library, by in judged)
    print(f"stdlib_values: rows judged: {counts}; {len(report.red)} red, {report.known} known or listed as differing")
    return 1 if report.red else 0


if __name__ == "__main__":
    rt.install_stop_handlers()
    sys.exit(main())
