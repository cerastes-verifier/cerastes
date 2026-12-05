"""The token-level check of the Viper lint (record 0067, item 17).

The lint (scripts/lint_viper.py) reads Viper as text; Silicon reads it as tokens.  This
module runs Silicon's own parser (scripts/viper_tokens/ViperTokens.java, built into
build/tools/viper-tokens.jar by scripts/bootstrap.sh) on the files the lint reads and
checks that the text the lint's rules match on, `split_source`'s code view, is exactly
what Silicon tokenizes:

  (a) the file parses without error or warning, and the tool's own self-check holds;
  (b) on every line the characters the leaves cover are exactly the non-blank characters
      of the code view (what the lint takes for code is what Silicon tokenizes; what it
      takes for a comment or a blank is what Silicon skips), and the code view holds no
      tab;
  (c) no two leaves made of word characters touch, so each run of word characters is
      exactly one of Silicon's tokens and a rule's `\\b` is a token boundary; and on every
      line the code view, cut into tokens by the longest match over the allow-list (a run of
      word characters, else the longest allowed symbol), gives exactly the leaves of the line,
      so a symbol run the lint's patterns could read differently (`::` against `:` `:`) cannot
      pass;
  (d) every identifier and keyword leaf matches `[A-Za-z_][A-Za-z0-9_]*` and every
      number `0|[1-9][0-9]*` (a leading zero is a second spelling of the same integer: `00`
      and `0` are one location to Silicon and two keys to a rule that reads text);
  (e) every keyword and symbol leaf is in the allow-list of what the encoder writes
      (scripts/viper_tokens/allowed.txt), and no leaf is a string or an annotation;
  (g) a `let` stands only on a line inside the braces of the body of a function, a predicate or
      an axiom (the corpus has no other: 30,144 `let` leaves, all in pure functions' bodies);
  (f) one thing per line: every statement, clause (requires, ensures, invariant, decreases)
      and member starts at the first leaf of its line, at most one starts on a line, a simple
      statement or clause ends on its line and its last leaf is the line's last leaf, and a
      line with leaves and no start is exactly `{`, `}` or `} else {` or lies inside the
      braces of the body of a function, a predicate or an axiom: the lint's rules read a line
      as one thing, and `assert a assert true` or `} x := 0` are two things to Silicon that no
      rule over the stripped text can tell apart.

A missing jar is a refusal.  This is a G rule: never marked, never a warning.
"""

from __future__ import annotations

import concurrent.futures
import os
import re
import subprocess
import tempfile
import threading
from pathlib import Path
from typing import Callable, Iterable, Iterator, Sequence

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
JAR = ROOT / "build" / "tools" / "viper-tokens.jar"
ALLOWED_FILE = HERE / "allowed.txt"
MAIN_CLASS = "ViperTokens"
SOURCE = HERE / "ViperTokens.java"
# The lines without a start of a statement, a clause or a member that the encoder writes: a bare brace and the `else` of an `if` (the continuation lines of a function body
# are the lines the tool's `R` records name).
BARE_LINES = (["}"], ["{"], ["}", "else", "{"])

# How many problems of one file are listed before "and N more".
LISTED = 12

# A shard's JVM that runs longer than this many seconds is killed and the batch refused (the whole regeneration takes about three minutes in one JVM).
TIMEOUT = 1800.0

# A JVM starts in half a second and parses a thousand typical files in about ten seconds: a shard has at least this many files.
SHARD_MIN = 200

IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")
INT_RE = re.compile(r"(?:0|[1-9][0-9]*)\Z")
WORD_RE = re.compile(r"[A-Za-z0-9_$]+\Z")
ESCAPE_RE = re.compile(r"\\(u[0-9a-f]{4}|.)")


class TokenToolError(Exception):
    """The token tool cannot be run: a refusal, never a pass."""


def load_allowed(path: Path = ALLOWED_FILE) -> dict[str, frozenset[str]]:
    """The allow-list: `{"kw": {...}, "sym": {...}}` from the table's lines `kw <text>` / `sym <text>`."""
    kinds: dict[str, set[str]] = {"kw": set(), "sym": set()}
    try:
        text = path.read_text(encoding="utf-8")
    except OSError as err:
        raise TokenToolError(f"{path}: cannot read the allow-list ({err})") from err
    for n, line in enumerate(text.split("\n"), start=1):
        if not line or line.startswith("#"):
            continue
        parts = line.split(" ")
        if len(parts) != 2 or parts[0] not in kinds or not parts[1]:
            raise TokenToolError(f"{path}:{n}: not `kw <text>` or `sym <text>`: {line!r}")
        kinds[parts[0]].add(parts[1])
    return {k: frozenset(v) for k, v in kinds.items()}


def _unescape(text: str) -> str:
    def one(m: re.Match[str]) -> str:
        s = m.group(1)
        if s[0] == "u" and len(s) == 5:
            return chr(int(s[1:], 16))
        return {"n": "\n", "r": "\r", "t": "\t", "\\": "\\"}.get(s, s)
    return ESCAPE_RE.sub(one, text) if "\\" in text else text


def _clip(s: str, n: int = 50) -> str:
    return s if len(s) <= n else s[:n] + "..."


def check_records(name: str, code_lines: Sequence[str], records: Iterable[str],
                  allowed: dict[str, frozenset[str]]) -> list[str]:
    """The problems of one file: `records` are the tool's lines of the file (from the line after its `F`
    to its `Z`), `code_lines` the code view (`split_source(text).code`) of the same text."""
    problems: list[str] = []
    more = 0

    def add(lineno: int, why: str) -> None:
        nonlocal more
        if len(problems) < LISTED:
            problems.append(f"{name}:{lineno}: {why} (record 0067 item 17)")
        else:
            more += 1

    nlines = len(code_lines)
    cover: list[list[str]] = [[] for _ in range(nlines + 1)]  # the leaf texts of lines 1..nlines
    starts: dict[int, int] = {}
    start_at: list[tuple[int, int, str, int, int]] = []
    first_col: dict[int, int] = {}
    last_end: dict[int, tuple[int, int]] = {}
    inside_body: set[int] = set()
    let_lines: list[int] = []
    prev_end: tuple[int, int] | None = None
    prev_word = False
    ok_idents: set[str] = set()
    sym_allowed = allowed["sym"]
    kw_allowed = allowed["kw"]
    parsed = False
    leaf_count = 0
    declared = -1
    rec = ""
    try:
        for rec in records:
            tag = rec[:1]
            if tag == "L":
                leaf_count += 1
                _, line_s, col_s, eline_s, ecol_s, kind, text = rec.split("\t", 6)
                line = int(line_s)
                col = int(col_s)
                text = _unescape(text)
                if kind == "id" or kind == "kw":
                    if text not in ok_idents:
                        if not IDENT_RE.match(text):
                            add(line, f"the identifier or keyword `{_clip(text)}` is not made of ASCII letters, digits and `_` only "
                                      "(Python's `\\w` and `\\b` and Silicon's lexer differ there)")
                        else:
                            ok_idents.add(text)
                    if kind == "kw" and text not in kw_allowed:
                        add(line, f"the keyword `{text}` is not in the allow-list of what the encoder writes")
                    if kind == "kw" and text == "let":
                        let_lines.append(line)
                elif kind == "int":
                    if not INT_RE.match(text):
                        add(line, f"the number `{_clip(text)}` is not a canonical integer (ASCII digits, no leading zero: `00` is a second spelling of `0`)")
                elif kind == "sym":
                    if text not in sym_allowed:
                        add(line, f"the symbol `{_clip(text)}` is not in the allow-list of what the encoder writes")
                elif kind == "raw":
                    add(line, "a string literal or an annotation: it can hold `//` or `/*` and hide code from the lint; the encoder writes none")
                else:
                    add(line, f"a token of kind `{kind}` that the encoder never writes")
                word = WORD_RE.match(text) is not None
                if prev_end == (line, col) and word and prev_word:
                    add(line, f"two tokens made of word characters touch at column {col} (`{_clip(text)}` follows another): "
                              "the lint's `\\b` is no token boundary there (`0inhale` is `0` then `inhale` to Silicon)")
                prev_word = word
                prev_end = (int(eline_s), int(ecol_s))
                if line not in first_col:
                    first_col[line] = col
                last_end[line] = (int(eline_s), int(ecol_s))
                pieces = text.split("\n") if "\n" in text else None
                for k, piece in enumerate(pieces if pieces is not None else (text,)):
                    if 1 <= line + k <= nlines:
                        cover[line + k].append(piece)
                    else:
                        add(line, "a token outside the lines of the file")
                        break
            elif tag == "S":
                _, line_s, col_s, kind, eline_s, ecol_s = rec.split("\t")
                starts[int(line_s)] = starts.get(int(line_s), 0) + 1
                start_at.append((int(line_s), int(col_s), kind, int(eline_s), int(ecol_s)))
            elif tag == "R":
                _, first_s, last_s = rec.split("\t")
                inside_body.update(range(int(first_s), int(last_s) + 1))
            elif tag == "E" or tag == "W":
                _, line_s, col_s, msg = rec.split("\t", 3)
                add(int(line_s), f"Silicon's parser reports {'an error' if tag == 'E' else 'a warning'} (column {col_s}): {_clip(_unescape(msg), 120)}")
            elif tag == "X":
                add(0, f"the token tool's own check failed: {_clip(_unescape(rec.split(chr(9), 1)[1]), 160)}")
            elif tag == "Z":
                parsed = True
                declared = int(rec.split("\t")[1])
            else:
                add(0, f"the token tool printed a record the check does not know: {_clip(_unescape(rec), 80)}")
    except (ValueError, IndexError) as exc:
        add(0, f"a record of the token tool is malformed ({exc}): {_clip(rec, 80)}")
        parsed = True
        declared = leaf_count
    if not parsed:
        add(0, "the token tool gave no result for the file")
    elif declared != leaf_count:
        add(0, f"the token tool stated {declared} leaves and printed {leaf_count}: its output is cut or damaged")
    tokenizer = _tokenizer(sym_allowed)
    for n, code in enumerate(code_lines, start=1):
        if "\t" in code:
            add(n, "a tab in code: Silicon reads it as a space, the lint's patterns may not")
        want = code.replace(" ", "")
        got = "".join(cover[n]).replace(" ", "")
        if want != got:
            add(n, f"what the lint reads as code differs from what Silicon tokenizes: the lint `{_clip(want)}`, Silicon `{_clip(got)}` "
                   "(a string, an annotation, a comment or a carriage return read differently)")
        elif want and tokenizer(code) != cover[n]:
            add(n, f"the lint's tokens of `{_clip(code.strip())}` are not Silicon's: a run of symbols (or of word characters) that the longest match "
                   "over the encoder's symbols reads differently from the leaves")
        if starts.get(n, 0) > 1:
            add(n, f"{starts[n]} statements, clauses or members start on this line: the lint's rules read one thing per line "
                   "(`assert a assert true` is two statements to Silicon)")
        elif n not in starts and cover[n] and n not in inside_body and cover[n] not in BARE_LINES:
            add(n, "a line that holds tokens but starts no statement, clause or member, and is no bare `{`, `}` or `} else {` and no line inside the braces of the body of a function, "
                   "a predicate or an axiom: the lint's rules read one thing per line (a brace glued to a statement, a statement's tail)")
    for n, col, kind, eline, ecol in start_at:
        if not 1 <= n <= nlines:
            add(n, "a statement, clause or member starts outside the lines of the file")
        elif col != first_col.get(n):
            add(n, f"a {kind} that does not start its line: the lint's rules read one thing per line (a brace or the tail of another statement before it)")
        elif kind in ("stmt", "clause") and (eline != n or last_end.get(n) != (eline, ecol)):
            add(n, f"a {kind} that does not end its line: something follows it or it runs over the next line (the lint's rules read one thing per line)")
    for n in let_lines:
        if n not in inside_body:
            add(n, "a `let` outside the braces of the body of a function, a predicate or an axiom: the encoder binds only there, and a binder in a clause or a statement scopes over the rest of "
                   "the line (record 0067 item 17 (g); audit A12r: `let x == (a) in ... acc(P(x), write)`)")
    if leaf_count and not start_at:
        add(0, "the token tool printed leaves and no statement, clause or member start: its jar is not the one of the source (rebuild: scripts/viper_tokens/build.sh)")
    if more:
        problems.append(f"{name}: and {more} more token-level problems (record 0067 item 17)")
    return problems


_TOKENIZERS: dict[frozenset[str], Callable[[str], list[str]]] = {}


def _tokenizer(symbols: frozenset[str]) -> Callable[[str], list[str]]:
    """The code view of a line as tokens: a run of word characters, else the longest allowed symbol, else one character."""
    t = _TOKENIZERS.get(symbols)
    if t is None:
        alts = "|".join(re.escape(x) for x in sorted(symbols, key=lambda x: (-len(x), x)))
        t = re.compile(rf"[A-Za-z0-9_]+|{alts}|\S").findall
        _TOKENIZERS[symbols] = t
    return t


def tool_command(listing: Path) -> list[str]:
    """The tool's command line over the file names in `listing`; raises TokenToolError when something is missing."""
    env: dict[str, str] = {}
    try:
        import run_tests as rt  # the lint's own loader of build/env.sh
        env = rt.load_env()
    except Exception:  # noqa: BLE001 - fall back to the environment of the shell
        env = dict(os.environ)
    java = env.get("CERASTES_JAVA") or os.environ.get("CERASTES_JAVA")
    silicon = env.get("SILICON_JAR") or os.environ.get("SILICON_JAR")
    if not java or not silicon:
        raise TokenToolError("CERASTES_JAVA or SILICON_JAR is not set (scripts/bootstrap.sh writes build/env.sh): "
                             "the token-level check cannot run, so the lint refuses")
    if not Path(silicon).is_file():
        raise TokenToolError(f"{silicon} is missing: the token-level check cannot run, so the lint refuses")
    if not JAR.is_file():
        raise TokenToolError(f"{JAR} is missing (scripts/bootstrap.sh builds it with scripts/viper_tokens/build.sh): "
                             "the token-level check cannot run, so the lint refuses")
    return [java, "-Xss128m", "-XX:+UseSerialGC", "-Dfile.encoding=UTF-8", "-cp", f"{silicon}{os.pathsep}{JAR}", MAIN_CLASS, f"@{listing}"]


def source_hash() -> str:
    """The SHA-256 of ViperTokens.java: the jar prints the one that `build.sh` put into it (a stale jar is refused)."""
    import hashlib
    try:
        return hashlib.sha256(SOURCE.read_bytes()).hexdigest()
    except OSError as err:
        raise TokenToolError(f"{SOURCE} cannot be read ({err})") from err


def _read_raw(path: Path) -> str:
    with path.open(encoding="utf-8", newline="") as f:
        return f.read()


def _shard(paths: list[str], code_view: Callable[[str], list[str]],
           allowed: dict[str, frozenset[str]]) -> dict[str, list[str]]:
    """One JVM over `paths`; the problems of each, in order."""
    results: dict[str, list[str]] = {}
    count = 0
    with tempfile.TemporaryDirectory(prefix="viper-tokens-") as tmp:
        listing = Path(tmp) / "files.txt"
        listing.write_text("\n".join(paths) + "\n", encoding="utf-8")
        err_path = Path(tmp) / "stderr.txt"
        cmd = tool_command(listing)
        with err_path.open("wb") as err:
            try:
                proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=err, cwd=ROOT)
            except OSError as exc:
                raise TokenToolError(f"the token tool could not be run ({cmd[0]}): {exc}") from exc
            timed_out = threading.Event()

            def kill() -> None:
                timed_out.set()
                proc.kill()

            timer = threading.Timer(TIMEOUT, kill)
            timer.daemon = True
            timer.start()
            try:
                assert proc.stdout is not None
                index = -1
                current: list[str] = []
                code: list[str] = []
                unreadable = False
                want_hash = source_hash()
                seen_version = False
                for raw in proc.stdout:
                    line = raw.decode("utf-8", "surrogateescape").rstrip("\n")
                    tag = line[:1]
                    if tag == "V":
                        if line[2:] != want_hash:
                            raise TokenToolError(f"{JAR} is not built from {SOURCE} (the jar's source hash is {line[2:][:12]}, the source's {want_hash[:12]}): "
                                                 "rebuild it with scripts/viper_tokens/build.sh, so the lint refuses")
                        seen_version = True
                    elif not seen_version:
                        raise TokenToolError("the token tool printed no version record first: its jar is older than the check (rebuild: scripts/viper_tokens/build.sh), so the lint refuses")
                    elif tag == "F":
                        index += 1
                        unreadable = False
                        if index >= len(paths) or _unescape(line[2:]) != paths[index]:
                            raise TokenToolError(f"the token tool's output is out of step at {line[2:]!r}")
                        try:
                            code = code_view(_read_raw(Path(paths[index])))
                        except (OSError, UnicodeDecodeError):
                            code = []
                            unreadable = True
                        current = []
                    elif tag == "Z":
                        current.append(line)
                        name = paths[index]
                        if unreadable:
                            results[name] = [f"{name}: cannot be read as UTF-8, so the token-level check cannot compare it (record 0067 item 17)"]
                        else:
                            results[name] = check_records(name, code, current, allowed)
                        count += 1
                    else:
                        current.append(line)
                proc.stdout.close()
                status = proc.wait()
            finally:
                timer.cancel()
                if proc.stdout is not None:
                    proc.stdout.close()
                if proc.poll() is None:
                    proc.kill()
                    proc.wait()
        detail = _clip(err_path.read_text(encoding="utf-8", errors="replace").strip(), 400)
        if timed_out.is_set():
            raise TokenToolError(f"the token tool timed out after {TIMEOUT:g} s with results for {count} of {len(paths)} files: {detail}")
        if count != len(paths):
            raise TokenToolError(f"the token tool (exit {status}) gave results for {count} of {len(paths)} files: {detail}")
        if status != 0:
            raise TokenToolError(f"the token tool exited with status {status} (a nonzero status is a failure of the tool, not a refusal of a file): {detail}")
    return results


def check_files(paths: Sequence[Path], code_view: Callable[[str], list[str]], jobs: int | None = None,
                allowed: dict[str, frozenset[str]] | None = None) -> dict[str, list[str]]:
    """The token-level problems of each file, by `str(path)`, one JVM per shard of the files, `jobs` shards at once.

    `code_view(text)` is the lint's code view (the lines of `split_source(text).code`).  Raises TokenToolError when the tool cannot be run."""
    originals = [str(p) for p in paths]
    if not originals:
        return {}
    names = [os.path.abspath(o) for o in originals]  # the tool runs from the repository root
    allowed = load_allowed() if allowed is None else allowed
    if jobs is None:
        jobs = max(int(os.environ.get("CERASTES_JOBS", "0") or "0"), 0) or (os.cpu_count() or 1)
    shards = max(1, min(jobs, (len(names) + SHARD_MIN - 1) // SHARD_MIN))
    size = (len(names) + shards - 1) // shards
    chunks = [names[i:i + size] for i in range(0, len(names), size)]
    by_abs: dict[str, list[str]] = {}
    if len(chunks) == 1:
        by_abs.update(_shard(chunks[0], code_view, allowed))
    else:
        with concurrent.futures.ProcessPoolExecutor(max_workers=len(chunks)) as pool:
            futures = [pool.submit(_shard, c, code_view, allowed) for c in chunks]
            for fut in futures:
                by_abs.update(fut.result())
    return {o: [m.replace(a + ":", o + ":", 1) if m.startswith(a + ":") else m for m in by_abs[a]]
            for o, a in zip(originals, names)}


def iter_leaves(records: Iterable[str]) -> Iterator[tuple[int, int, str, str]]:
    """(line, column, kind, text) of the leaves among `records`."""
    for rec in records:
        if rec[:1] == "L":
            _, line_s, col_s, _el, _ec, kind, text = rec.split("\t", 6)
            yield int(line_s), int(col_s), kind, _unescape(text)


def _kinds_shard(paths: list[str]) -> set[tuple[str, str]]:
    seen: set[tuple[str, str]] = set()
    with tempfile.TemporaryDirectory(prefix="viper-tokens-") as tmp:
        listing = Path(tmp) / "files.txt"
        listing.write_text("\n".join(paths) + "\n", encoding="utf-8")
        with subprocess.Popen(tool_command(listing), stdout=subprocess.PIPE, cwd=ROOT) as proc:
            assert proc.stdout is not None
            for raw in proc.stdout:  # streamed: the regeneration has tens of millions of leaves
                if raw[:2] == b"L\t":
                    fields = raw.decode("utf-8").rstrip("\n").split("\t", 6)
                    if fields[5] in ("kw", "sym"):
                        seen.add((fields[5], _unescape(fields[6])))
                elif raw[:2] in (b"E\t", b"W\t", b"X\t"):
                    raise TokenToolError(raw.decode("utf-8", "replace").rstrip("\n"))
        if proc.returncode != 0:
            raise TokenToolError(f"the token tool exited with status {proc.returncode}")
    return seen


def keyword_and_symbol_leaves(paths: Sequence[Path], jobs: int | None = None) -> set[tuple[str, str]]:
    """The (kind, text) of every keyword and symbol leaf of `paths` (the provenance of the allow-list)."""
    names = [os.path.abspath(str(p)) for p in paths]
    if jobs is None:
        jobs = max(int(os.environ.get("CERASTES_JOBS", "0") or "0"), 0) or (os.cpu_count() or 1)
    shards = max(1, min(jobs, (len(names) + SHARD_MIN - 1) // SHARD_MIN))
    size = (len(names) + shards - 1) // shards
    chunks = [names[i:i + size] for i in range(0, len(names), size)]
    seen: set[tuple[str, str]] = set()
    with concurrent.futures.ProcessPoolExecutor(max_workers=len(chunks)) as pool:
        for part in pool.map(_kinds_shard, chunks):
            seen |= part
    return seen
