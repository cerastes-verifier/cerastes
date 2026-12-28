#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The toolchains CI runs (decision 0053): reads scripts/ci_toolchains.toml, validates it and prints
what the workflow, the setup scripts and the test runner need.

  ci_profile.py check                       validate the file (the harness self-test runs it too)
  ci_profile.py list                        every profile: name, platform, runner, cadence
  ci_profile.py get NAME FIELD              one field of a profile (scripts/ci.sh, scripts/ci-linux.sh,
                                            scripts/ci-wsl.sh)
  ci_profile.py matrix --event E [--select S] [--day N] [--attempt N]
                                            the three job matrices, as GitHub step outputs
                                            (`macos=[...]`, `linux=[...]`, `windows=[...]`) on stdout; which
                                            `rotating` profile the run takes goes to stderr
  ci_profile.py parts PLATFORM [--event E]  the parts that a job of the platform runs on the event (the schedule by
                                            default; scripts/check_parts.py), one per line
  ci_profile.py exclusions NAME             the profile's exclusions, one JSON object per line

The selection (item 4): a pull request or a push runs the `every` profiles; the schedule, and a dispatch whose
`profiles` input is empty, run `every`, `nightly` and exactly one `rotating` profile; a dispatch runs every profile
for `all`, and exactly the named profiles otherwise (names separated by commas or blanks).  The `rotating` profile of a
run is the one whose index among the `rotating` profiles, in the file's order, is the UTC day of the year (1 to 366)
modulo their number; `--day N` gives the day instead of the clock (for the self-tests; the workflow passes none).  With
no `rotating` profile nothing is added.
`--attempt N` (1 when absent) is the run's attempt, which the workflow passes: a run that takes a turn of the rotation is
refused above 1, since the turn belongs to the day of the first attempt and another day's matrix would leave the
toolchain that failed out of a run that can then end green.

The parts (decision 0016 item 15): the full check, which the schedule and a dispatch run, and the PR tier, which a pull
request and a push run, are each more than one job per profile can finish inside GitHub's six hours, so each macOS and
Linux profile has one job per part (the `static` part and `tests-K-of-N` for K = 1 to N; and `long` when the table asks
for it, in the full check only); an entry then also names its `part`.  N is `macos` or `linux` of the `[parts]` table for
the full check and `pr_macos` or `pr_linux` for the PR tier (the part names are the same: CERASTES_CHECK_BASE, which the
workflow sets in the PR tier alone, decides the tier).  Every macOS and Linux entry has a `label`, the profile and its
part: the job's name and the artifact's.  A Windows entry is never split.

Exit status: 0, 1 when the file or a request is wrong (with a message on stderr).
"""

import datetime
import json
import re
import sys
import tomllib
from pathlib import Path

TOOLCHAINS = Path(__file__).resolve().parent / "ci_toolchains.toml"

SCHEMA = 1
CADENCES = ("every", "nightly", "rotating", "dispatch")
# the largest day of a year, the bound of `--day`
MAX_DAY = 366
BUILDS = ("clang", "gcc")
# The GitHub labels a profile may name, with what each one is (decision 0053 item 4): the platform,
# and the OS version every profile on it must declare.  A Windows profile declares none: nothing inside WSL 2
# can read the Windows build, so the build of `windows-2025` is a record here, not a field (decision 0072 item 3).
RUNNERS = {
    "xcode-27": ("macos", 27),
    "macos-26": ("macos", 26),
    "ubuntu-26.04": ("linux", "26.04"),
    "ubuntu-24.04": ("linux", "24.04"),
    "windows-2025": ("windows", 26100),
}
PARTS_FIELDS = {"macos": int, "linux": int, "long": bool, "pr_macos": int, "pr_linux": int}
MAX_SLICES = 64
# the largest `time_scale`: scripts/run_tests.py's TIME_SCALE_MAX (this script runs under `python3 -I`, which keeps its
# directory off sys.path, so the self-test holds the two equal)
MAX_TIME_SCALE = 8
# the fields of the macOS and Linux profiles; `time_scale` is the job's CERASTES_TIME_SCALE (a Windows profile has none)
COMMON = {"name": str, "platform": str, "runner": str, "cadence": str, "jobs": int, "time_scale": int,
          "clang_major": int, "gcc_major": int, "build": str}
FIELDS = {
    "macos": dict(COMMON, macos_major=int, clt_major=int, sdk_major=int),
    "linux": dict(COMMON, ubuntu_version=str, glibc=str),
    # no compiler fields: the job builds and tests inside WSL 2 with the toolchain of its Linux profile (decision 0072)
    "windows": {"name": str, "platform": str, "runner": str, "cadence": str, "jobs": int, "linux_profile": str},
}
OPTIONAL = {"exclusions": list}
# The oldest compilers whose native-ok canary passes: GCC 13 has no -std=c23; clang 18 is the first
# with it on Linux, and Apple clang 17 on macOS (decision 0053 item 4).
MIN_GCC = 14
MIN_CLANG = {"macos": 17, "linux": 18}
NAME_RE = re.compile(r"[a-z0-9][a-z0-9.-]*\Z")
EXCLUSION_FIELDS = {"test": str, "reason": str}
EXCLUSION_OPTIONAL = {"mode": str}
MODES = ("c23", "c++20")


class ProfileError(Exception):
    pass


def parts_problems(table):
    """Everything wrong with the `[parts]` table: the number of slices of the tests for each platform that
    splits the full check (`macos`, `linux`) and the PR tier (`pr_macos`, `pr_linux`), and whether the schedule and a
    dispatch also run the long tier (scripts/check_parts.py)."""
    if not isinstance(table, dict):
        return ["`parts` must be a table"]
    problems = []
    for key, kind in PARTS_FIELDS.items():
        if key not in table:
            problems.append(f"parts: `{key}` is missing")
        elif type(table[key]) is not kind:
            problems.append(f"parts: `{key}` must be a {'boolean' if kind is bool else kind.__name__}, not {table[key]!r}")
        elif kind is int and not 1 <= table[key] <= MAX_SLICES:
            problems.append(f"parts: `{key}` must be between 1 and {MAX_SLICES}")
    problems += [f"parts: unknown field `{key}`" for key in table if key not in PARTS_FIELDS]
    return problems


def part_names(slices, long=False, libcxx=False):
    """The parts of the full check, in the order of their jobs: scripts/check_parts.py's names.  `libcxx` is Linux's
    second pass (record 0083 item 9): without its job Linux CI would read libstdc++ alone."""
    return ["static", *(f"tests-{k}-of-{slices}" for k in range(1, slices + 1)), *(["long"] if long else []),
            *(["libcxx"] if libcxx else [])]


def parts_of(table, tier="full"):
    """The parts a job of each splitting platform runs, from the `[parts]` table (an empty one: no split).  `tier` is
    `full` (the schedule and a dispatch: `macos` and `linux` slices, and `long` when the table says so) or `pr` (pull
    requests and pushes: `pr_macos` and `pr_linux` slices, never `long`: the PR tier never selects a long test).  Linux
    runs `libcxx` in both tiers."""
    if not table:
        return {}
    if tier == "pr":
        return {platform: part_names(table[f"pr_{platform}"], libcxx=platform == "linux") for platform in ("macos", "linux")}
    if tier != "full":
        raise ProfileError(f"no tier `{tier}`")
    return {platform: part_names(table[platform], table["long"], platform == "linux") for platform in ("macos", "linux")}


def _check_fields(where, table, required, optional):
    problems = []
    for key, kind in required.items():
        if key not in table:
            problems.append(f"{where}: `{key}` is missing")
        elif type(table[key]) is not kind:
            problems.append(f"{where}: `{key}` must be a {kind.__name__}, not {table[key]!r}")
    for key in table:
        if key not in required and key not in optional:
            problems.append(f"{where}: unknown field `{key}`")
        elif key in optional and type(table[key]) is not optional[key]:
            problems.append(f"{where}: `{key}` must be a {optional[key].__name__}")
    return problems


def problems_of(data, root=None):
    """Everything wrong with the parsed file `data` (an empty list when it is fine).  `root` is the
    repository root that exclusions name tests under (the file's own repository by default)."""
    root = root or TOOLCHAINS.parent.parent
    problems = []
    if set(data) - {"schema", "profile", "parts"}:
        problems.append(f"unknown top-level keys: {sorted(set(data) - {'schema', 'profile', 'parts'})}")
    if "parts" in data:
        problems += parts_problems(data["parts"])
    if type(data.get("schema")) is not int or data["schema"] != SCHEMA:
        problems.append(f"`schema` must be {SCHEMA}")
    profiles = data.get("profile")
    if not isinstance(profiles, list) or not profiles:
        return problems + ["no [[profile]] tables"]
    seen = set()
    for i, p in enumerate(profiles):
        where = f"profile {i + 1}"
        if not isinstance(p, dict):
            problems.append(f"{where}: not a table")
            continue
        name = p.get("name")
        if isinstance(name, str):
            where = f"profile `{name}`"
            if not NAME_RE.match(name):
                problems.append(f"{where}: the name must match {NAME_RE.pattern[:-2]}")
            if name in seen:
                problems.append(f"{where}: the name is used twice")
            seen.add(name)
        platform = p.get("platform")
        if not isinstance(platform, str) or platform not in FIELDS:
            problems.append(f"{where}: `platform` must be one of {sorted(FIELDS)}")
            continue
        found = _check_fields(where, p, FIELDS[platform], OPTIONAL)
        problems += found
        if found:
            continue
        runner = RUNNERS.get(p["runner"])
        os_field = {"macos": "macos_major", "linux": "ubuntu_version", "windows": None}[platform]
        os_name = {"macos": "macOS", "linux": "Ubuntu", "windows": None}[platform]
        if runner is None:
            problems.append(f"{where}: `runner` must be one of {sorted(RUNNERS)}")
        elif runner[0] != platform:
            problems.append(f"{where}: the runner {p['runner']} is a {runner[0]} runner")
        elif os_field is not None and runner[1] != p[os_field]:
            problems.append(f"{where}: the runner {p['runner']} has {os_name} {runner[1]}")
        if p["cadence"] not in CADENCES:
            problems.append(f"{where}: `cadence` must be one of {list(CADENCES)}")
        if not 1 <= p["jobs"] <= 64:
            problems.append(f"{where}: `jobs` must be between 1 and 64")
        if platform != "windows":
            if not 1 <= p["time_scale"] <= MAX_TIME_SCALE:
                problems.append(f"{where}: `time_scale` must be between 1 and {MAX_TIME_SCALE}")
            if p["build"] not in BUILDS:
                problems.append(f"{where}: `build` must be one of {list(BUILDS)}")
            elif p["build"] == "gcc" and platform != "linux":
                problems.append(f"{where}: a GCC build is Linux only (decision 0053 item 12)")
            if p["gcc_major"] < MIN_GCC:
                problems.append(f"{where}: GCC {p['gcc_major']} has no -std=c23 (at least {MIN_GCC})")
            if p["clang_major"] < MIN_CLANG[platform]:
                problems.append(f"{where}: clang {p['clang_major']} is older than {MIN_CLANG[platform]}")
        if platform == "macos":
            for key in ("macos_major", "clt_major", "sdk_major"):
                if not 1 <= p[key] <= 99:
                    problems.append(f"{where}: `{key}` must be a major version")
        elif platform == "linux":
            if not re.fullmatch(r"[0-9]{2}\.(04|10)", p["ubuntu_version"]):
                problems.append(f"{where}: `ubuntu_version` must be an Ubuntu release such as 26.04")
            if not re.fullmatch(r"2\.[0-9]{2}", p["glibc"]):
                problems.append(f"{where}: `glibc` must be a version such as 2.43")
        exclusions = p.get("exclusions", [])
        if exclusions and platform == "windows":
            problems.append(f"{where}: a Windows profile has no exclusions of its own; those of its linux_profile "
                            "apply (decision 0072 item 3)")
        if exclusions and p["cadence"] == "every":
            problems.append(f"{where}: a reference (`every`) profile carries no exclusions (decision 0053 item 7)")
        keys = set()
        for j, e in enumerate(exclusions):
            ewhere = f"{where}, exclusion {j + 1}"
            if not isinstance(e, dict):
                problems.append(f"{ewhere}: not a table")
                continue
            found = _check_fields(ewhere, e, EXCLUSION_FIELDS, EXCLUSION_OPTIONAL)
            problems += found
            if found:
                continue
            test = e["test"]
            if not test.startswith(("tests/", "doc/")) or ".." in Path(test).parts or not (root / test).is_file():
                problems.append(f"{ewhere}: `{test}` is not a test of this repository")
            if "mode" in e and e["mode"] not in MODES:
                problems.append(f"{ewhere}: `mode` must be one of {list(MODES)}")
            if len(e["reason"].split()) < 3:
                problems.append(f"{ewhere}: give the reason in words")
            key = (test, e.get("mode"))
            if key in keys or (test, None) in keys or (e.get("mode") is None and any(k[0] == test for k in keys)):
                problems.append(f"{ewhere}: `{test}` is excluded twice")
            keys.add(key)
    # a Windows profile's linux_profile is a Linux profile of this file (decision 0072 item 3), in any order
    platforms = {p["name"]: p.get("platform") for p in profiles if isinstance(p, dict) and isinstance(p.get("name"), str)}
    for p in profiles:
        if isinstance(p, dict) and p.get("platform") == "windows" and isinstance(p.get("linux_profile"), str):
            target = p["linux_profile"]
            if platforms.get(target) != "linux":
                what = "no profile" if target not in platforms else f"a {platforms[target]} profile"
                problems.append(f"profile `{p.get('name')}`: `linux_profile` must name a Linux profile of this file, "
                                f"and `{target}` is {what}")
    return problems


def load(path=TOOLCHAINS, root=None):
    try:
        data = tomllib.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, tomllib.TOMLDecodeError) as e:
        raise ProfileError(f"{path}: {e}") from e
    problems = problems_of(data, root)
    if problems:
        raise ProfileError("\n".join(f"{path}: {p}" for p in problems))
    return {p["name"]: p for p in data["profile"]}


def load_parts(path=TOOLCHAINS, tier="full"):
    """The parts a job of each platform runs in the tier ({} when the file has no `[parts]` table: no split).  The file
    is validated by `load`, which the caller has called."""
    try:
        data = tomllib.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, tomllib.TOMLDecodeError) as e:
        raise ProfileError(f"{path}: {e}") from e
    return parts_of(data.get("parts"), tier)


def profile(name, path=TOOLCHAINS):
    profiles = load(path)
    if name not in profiles:
        raise ProfileError(f"no profile `{name}` in {path} (there are: {', '.join(profiles)})")
    return profiles[name]


def chosen_names(chosen):
    """The names in a dispatch's `profiles` input (separated by commas or blanks); [] for an empty one."""
    return [n for n in re.split(r"[\s,]+", chosen.strip()) if n]


def takes_a_turn(event, chosen=""):
    """Whether the run takes one `rotating` profile: the schedule, and a dispatch that names none."""
    return event == "schedule" or (event == "workflow_dispatch" and not chosen_names(chosen))


def utc_day_of_year(now=None):
    """The day of the year, 1 to 366, in UTC: of `now` (an aware datetime), of the clock by default."""
    now = datetime.datetime.now(datetime.timezone.utc) if now is None else now
    return now.astimezone(datetime.timezone.utc).timetuple().tm_yday


def rotating_of(profiles, day):
    """The `rotating` profile whose turn the day is (None when the file has none): the one whose index among the
    `rotating` profiles, in the file's order, is the day of the year modulo their number."""
    names = [n for n, p in profiles.items() if p["cadence"] == "rotating"]
    return names[day % len(names)] if names else None


def select(profiles, event, chosen="", day=None):
    """The names of the profiles an event runs, in file order.  `day` (1 to 366, the UTC day of the year of the clock
    by default) decides which `rotating` profile the schedule and a dispatch without names take."""
    if event in ("pull_request", "push"):
        cadences = {"every"}
    elif event == "schedule":
        cadences = {"every", "nightly"}
    elif event == "workflow_dispatch":
        names = chosen_names(chosen)
        if names == ["all"]:
            return list(profiles)
        if names:
            unknown = [n for n in names if n not in profiles]
            if unknown:
                raise ProfileError(f"no profile {', '.join(f'`{n}`' for n in unknown)} "
                                   f"(there are: {', '.join(profiles)}, or `all`)")
            return [n for n in profiles if n in names]
        cadences = {"every", "nightly"}
    else:
        raise ProfileError(f"no selection for the event `{event}`")
    if chosen.strip() and event != "workflow_dispatch":
        raise ProfileError("only a dispatch names profiles")
    turn = None
    if takes_a_turn(event, chosen):
        turn = rotating_of(profiles, utc_day_of_year() if day is None else day)
    return [n for n, p in profiles.items() if p["cadence"] in cadences or n == turn]


def tier_of(event):
    """The tier an event runs, which decides how many parts a job is spread over: `full` (the schedule and a
    dispatch: CERASTES_CHECK_BASE empty) or `pr` (pull requests and pushes: CERASTES_CHECK_BASE set).  An event with no
    selection is `select`'s to refuse."""
    return "pr" if event in ("pull_request", "push") else "full"


def matrices(profiles, names, parts=None):
    """The three matrices.  With `parts` (platform -> part names), a macOS or Linux profile has one entry per part.  A
    macOS or Linux entry carries the profile's `time_scale`, which the workflow hands the job as CERASTES_TIME_SCALE."""
    out = {"macos": [], "linux": [], "windows": []}
    for n in names:
        p = profiles[n]
        base = {"profile": n, "runner": p["runner"], "jobs": p["jobs"]}
        if p["platform"] != "windows":
            base["time_scale"] = p["time_scale"]
        if parts and p["platform"] in parts:
            out[p["platform"]] += [dict(base, label=f"{n}-{part}", part=part) for part in parts[p["platform"]]]
        elif p["platform"] == "windows":
            out["windows"].append(base)  # a slice of the tests under WSL 2, never split (decision 0072)
        else:
            out[p["platform"]].append(dict(base, label=n))
    return out


def main(argv):
    try:
        if argv[:1] == ["check"] and len(argv) == 1:
            load()
            return 0
        if argv[:1] == ["list"] and len(argv) == 1:
            for n, p in load().items():
                print(f"{n}\t{p['platform']}\t{p['runner']}\t{p['cadence']}")
            return 0
        if argv[:1] == ["get"] and len(argv) == 3:
            p = profile(argv[1])
            if argv[2] not in p or argv[2] == "exclusions":
                raise ProfileError(f"the profile `{argv[1]}` has no field `{argv[2]}`")
            print(p[argv[2]])
            return 0
        if argv[:1] == ["parts"] and len(argv) in (2, 4) and (len(argv) == 2 or argv[2] == "--event"):
            load()
            if len(argv) == 4:
                select(load(), argv[3])  # an event the matrix refuses is refused here too (it would read as the full check)
            tier = tier_of(argv[3]) if len(argv) == 4 else "full"
            for part in load_parts(tier=tier).get(argv[1], []):
                print(part)
            return 0
        if argv[:1] == ["exclusions"] and len(argv) == 2:
            for e in profile(argv[1]).get("exclusions", []):
                print(json.dumps(e, sort_keys=True))
            return 0
        if argv[:1] == ["matrix"]:
            event, chosen, day, attempt, rest = None, "", None, 1, argv[1:]
            while rest:
                if rest[0] == "--event" and len(rest) > 1:
                    event, rest = rest[1], rest[2:]
                elif rest[0] == "--select" and len(rest) > 1:
                    chosen, rest = rest[1], rest[2:]
                elif rest[0] == "--day" and len(rest) > 1:
                    if not re.fullmatch(r"[1-9][0-9]{0,2}", rest[1]) or int(rest[1]) > MAX_DAY:
                        raise ProfileError(f"`--day {rest[1]}` is not a day of the year (1 to {MAX_DAY})")
                    day, rest = int(rest[1]), rest[2:]
                elif rest[0] == "--attempt" and len(rest) > 1:
                    if not re.fullmatch(r"[1-9][0-9]*", rest[1]):
                        raise ProfileError(f"`--attempt {rest[1]}` is not an attempt of a run (a positive integer)")
                    attempt, rest = int(rest[1]), rest[2:]
                else:
                    raise ProfileError(f"unexpected argument `{rest[0]}`")
            if event is None:
                raise ProfileError("matrix needs --event")
            profiles = load()
            # the clock is read once, so that the line below names the profile the matrices hold
            day = utc_day_of_year() if day is None else day
            names = select(profiles, event, chosen, day)
            turn = rotating_of(profiles, day) if takes_a_turn(event, chosen) else None
            # a later attempt would take the turn of its own day, and could end green without the toolchain that failed
            if turn is not None and attempt > 1:
                raise ProfileError(f"attempt {attempt} of a run that takes a turn of the rotation: the turn belongs to the "
                                   "first attempt's day; dispatch the profiles that failed by name (Re-run failed jobs "
                                   "works only before a re-run of all jobs)")
            m = matrices(profiles, names, load_parts(tier=tier_of(event)))
            if turn is not None:
                # stderr: the workflow appends stdout to $GITHUB_OUTPUT, and the job's log shows both
                print(f"ci_profile.py: day {day} of the year (UTC): the rotating profile of this run is {turn}",
                      file=sys.stderr)
            print(f"macos={json.dumps(m['macos'], separators=(',', ':'))}")
            print(f"linux={json.dumps(m['linux'], separators=(',', ':'))}")
            print(f"windows={json.dumps(m['windows'], separators=(',', ':'))}")
            return 0
        print(__doc__.strip(), file=sys.stderr)
        return 1
    except ProfileError as e:
        print(f"ci_profile.py: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
