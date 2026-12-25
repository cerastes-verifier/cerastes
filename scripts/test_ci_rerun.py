#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The self-test of .github/workflows/rerun.yml (decision 0016): the workflow that re-runs the failed jobs of a CI run
when the only jobs of it that are not green never found a runner.  It can write to Actions, so it is held whole:

  - the script of its step is pinned CHARACTER FOR CHARACTER (PINNED_BLOCK), comments included: a line that looks like
    a comment inside one of its quoted Python programs can close the quote for bash and run as a command;
  - the rest of the file is pinned with comments and blank lines aside (PINNED_REST), so a change of the workflow is a
    change of this file;
  - named rules say why a change is refused (the trigger, the permissions, no action, no expression in the script,
    no way to ignore a failure, printable ASCII), each shown to catch a mutant of the real file;
  - .github/workflows/ holds the workflows of WORKFLOWS and no other file;
  - the step is run with bash against a stub `gh`, over the runs that must be re-run and the runs that must not.
"""

from __future__ import annotations

import json
import os
import re
import subprocess
import sys
import tempfile
import unittest
import urllib.parse
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from test_run_tests import active_lines, ci_yml_tree, non_ascii_problems  # noqa: E402

WORKFLOW_DIR = HERE.parent / ".github" / "workflows"
YML = WORKFLOW_DIR / "rerun.yml"
TEXT = YML.read_bytes().decode("utf-8")

# every file of .github/workflows/: a workflow can be given any permission, so a new one is added here on purpose
WORKFLOWS = ["ci.yml", "docs.yml", "rerun.yml"]

# the file without the script of its step, comments and blank lines aside
PINNED_REST = r"""
name: Re-run CI
on:
  workflow_run:
    workflows: [CI]
    types: [completed]
permissions:
  actions: write
  checks: read
jobs:
  rerun:
    name: rerun
    runs-on: ubuntu-26.04
    timeout-minutes: 5
    steps:
      - name: Re-run the jobs that found no runner
        env:
          GH_TOKEN: ${{ github.token }}
          REPO: ${{ github.repository }}
          RUN_ID: ${{ github.event.workflow_run.id }}
          RUN_ATTEMPT: ${{ github.event.workflow_run.run_attempt }}
          RUN_CONCLUSION: ${{ github.event.workflow_run.conclusion }}
          RUN_EVENT: ${{ github.event.workflow_run.event }}
        run: |
"""[1:]

# the script of the step, exactly
PINNED_BLOCK = r"""
          set -euo pipefail
          if [[ ! "$RUN_ID" =~ ^[1-9][0-9]*$ ]]; then
            echo "rerun: refused: the run id is not a number" >&2
            exit 1
          fi
          if [[ ! "$RUN_ATTEMPT" =~ ^[1-9][0-9]*$ ]]; then
            echo "rerun: refused: the run attempt is not a number" >&2
            exit 1
          fi
          if [[ ! "$REPO" =~ ^[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+$ ]]; then
            echo "rerun: refused: the repository is not owner/name" >&2
            exit 1
          fi
          if [[ ! "$RUN_EVENT" =~ ^[a-z_]+$ ]]; then
            echo "rerun: refused: the event of the run is not a plain name" >&2
            exit 1
          fi
          if [[ "$RUN_CONCLUSION" == success ]]; then
            echo "rerun: run $RUN_ID ended in success: nothing to do"
            exit 0
          fi
          if [[ "$RUN_CONCLUSION" == cancelled ]]; then
            echo "rerun: run $RUN_ID was cancelled: it is left as it is"
            exit 0
          fi
          if [[ "$RUN_EVENT" != push && "$RUN_EVENT" != schedule && "$RUN_EVENT" != workflow_dispatch ]]; then
            echo "rerun: run $RUN_ID is of the event $RUN_EVENT, not push, schedule or workflow_dispatch: it is left as it is (by hand: gh run rerun $RUN_ID --failed)"
            exit 0
          fi
          if [[ "$RUN_ATTEMPT" -ge 3 ]]; then
            echo "rerun: run $RUN_ID is at attempt $RUN_ATTEMPT: it is left as it is"
            exit 0
          fi

          # one page of 100 jobs; a run with more, or a page that does not hold what it counts, is refused
          jobs="$(gh api "repos/$REPO/actions/runs/$RUN_ID/attempts/$RUN_ATTEMPT/jobs?per_page=100")"
          # every job that is not green, as `kind id conclusion name`; the kind `candidate` is cancelled with no steps
          # and no runner
          not_green="$(python3 -I -c '
          import json, sys
          page = json.load(sys.stdin)
          if page["total_count"] > 100:
              sys.exit("rerun: the attempt has more than 100 jobs: one page does not hold them")
          if len(page["jobs"]) != page["total_count"]:
              sys.exit("rerun: the page does not hold as many jobs as it counts")
          def clean(text):
              return "".join(c if " " <= c <= "~" else "?" for c in text)
          for job in page["jobs"]:
              conclusion = job["conclusion"]
              if conclusion not in ("success", "skipped"):
                  never = conclusion == "cancelled" and not job.get("steps") and not job.get("runner_name")
                  print("candidate" if never else "other", int(job["id"]), clean(str(conclusion)).replace(" ", "?"),
                        clean(job["name"]))
          ' <<< "$jobs")"

          # a candidate is a job that found no runner only when GitHub says so
          never=0
          unconfirmed=0
          failed=0
          while read -r kind id conclusion name <&3; do
            if [[ -z "$kind" ]]; then
              continue
            fi
            if [[ "$kind" == candidate ]]; then
              notes="$(gh api "repos/$REPO/check-runs/$id/annotations")"
              counted="$(python3 -I -c '
          import json, sys
          notes = json.load(sys.stdin)
          print("yes" if any("was not acquired by Runner" in note["message"] for note in notes) else "no")
          ' <<< "$notes")"
              if [[ "$counted" == yes ]]; then
                echo "rerun: never picked up by a runner: $name ($conclusion)"
                never=$((never + 1))
              else
                echo "rerun: no steps and no runner, but no annotation says that no runner took it (GitHub's wording may have changed): $name ($conclusion)"
                unconfirmed=$((unconfirmed + 1))
              fi
            else
              echo "rerun: not green: $name ($conclusion)"
              failed=$((failed + 1))
            fi
          done 3<<< "$not_green"

          if [[ "$failed" -gt 0 ]]; then
            echo "rerun: run $RUN_ID is left red: it holds real failures; nothing is re-run"
            exit 0
          fi
          if [[ "$unconfirmed" -gt 0 ]]; then
            echo "rerun: run $RUN_ID is left red: not every cancelled job is known to have found no runner; nothing is re-run"
            exit 0
          fi
          if [[ "$never" -eq 0 ]]; then
            echo "rerun: no job of attempt $RUN_ATTEMPT was left without a runner: nothing is re-run"
            exit 0
          fi

          # the run may have been re-run while this job waited for its runner
          now="$(gh api "repos/$REPO/actions/runs/$RUN_ID")"
          state="$(python3 -I -c '
          import json, sys
          run = json.load(sys.stdin)
          print(int(run["run_attempt"]), run["status"])
          ' <<< "$now")"
          if [[ "$state" != "$RUN_ATTEMPT completed" ]]; then
            echo "rerun: run $RUN_ID is no longer completed at attempt $RUN_ATTEMPT (now: $state): someone re-ran it; nothing is re-run"
            exit 0
          fi
          gh api -X POST "repos/$REPO/actions/runs/$RUN_ID/rerun-failed-jobs"
          echo "rerun: the failed jobs of run $RUN_ID are re-run"
"""[1:]

TRIGGER = "the one trigger is `workflow_run` of the workflow CI, type completed"
PERMISSIONS = "the permissions are exactly `actions: write` and `checks: read`, set once, for the whole workflow"
NO_ACTION = "no action and so no checkout: no `uses:`"
NO_EXPRESSION = "no `${{` in the script: GitHub pastes its value into the text bash reads, comments included"
NO_IGNORED_FAILURE = "no failure may be ignored"
NO_CONDITION = "no `if:`: the script decides, so that every branch is run here"
STRICT = "the script starts with `set -euo pipefail`"
CHARACTERS = "printable ASCII, tab and newline only"
ONE_SCRIPT = "one `run: |` block"
PIN = "the workflow is not the pinned text"
FILES = "the workflow files are not the listed ones"


def active_text(text: str) -> str:
    """The lines of the text without comments and blank lines."""
    return "".join(line + "\n" for line in active_lines(text) if line.strip())


def yml_tree(text: str) -> "tuple[dict, list]":
    """The file as the repository's small YAML reader sees it (the one that guards ci.yml)."""
    return ci_yml_tree([line for line in active_lines(text) if line.strip()])


def split_script(text: str) -> "tuple[str | None, str]":
    """(the lines of the one `run: |` block exactly as they are, every other line), or (None, the text).  A line belongs
    to the block when it is blank or indented more than the `run:` line."""
    lines = text.split("\n")
    starts = [i for i, line in enumerate(lines) if line.strip() == "run: |"]
    if len(starts) != 1:
        return None, text
    start = starts[0] + 1
    indent = len(lines[starts[0]]) - len(lines[starts[0]].lstrip(" "))
    end = start
    while end < len(lines) and (not lines[end].strip() or len(lines[end]) - len(lines[end].lstrip(" ")) > indent):
        end += 1
    return "\n".join(lines[start:end]).rstrip("\n") + "\n", "\n".join(lines[:start] + lines[end:])


def run_block(text: str) -> "str | None":
    """The script of the step as GitHub hands it to bash (comments and blank lines included), or None."""
    block = split_script(text)[0]
    if block is None:
        return None
    lines = block.split("\n")
    base = next((len(line) - len(line.lstrip(" ")) for line in lines if line.strip()), 0)
    return "\n".join(line[base:] for line in lines)


def rerun_problems(text: str) -> list[str]:
    """What is wrong with .github/workflows/rerun.yml; [] is the only pass."""
    problems = [f"{CHARACTERS}: {p}" for p in non_ascii_problems(text)]
    lines = [line for line in active_lines(text) if line.strip()]
    tree, parse_problems = yml_tree(text)
    problems += parse_problems
    if tree.get("on") != {"workflow_run": {"workflows": "[CI]", "types": "[completed]"}}:
        problems.append(TRIGGER)
    if tree.get("permissions") != {"actions": "write", "checks": "read"} \
            or sum("permissions" in line for line in lines) != 1:
        problems.append(PERMISSIONS)
    script = run_block(text)
    if script is None:
        problems.append(ONE_SCRIPT)
    else:
        if "${{" in script:
            problems.append(NO_EXPRESSION)
        if next((line for line in script.split("\n") if line.strip()), "") != "set -euo pipefail":
            problems.append(STRICT)
    for line in lines:
        if re.search(r"\buses['\"]?\s*:", line):
            problems.append(f"{NO_ACTION}: {line.strip()}")
        if re.search(r"(?:^|[\s{,])['\"]?if['\"]?\s*:", line):
            problems.append(f"{NO_CONDITION}: {line.strip()}")
        for bad in ("continue-on-error", "||", "; true", ";true", "set +e"):
            if bad in line:
                problems.append(f"{NO_IGNORED_FAILURE}: `{bad}`: {line.strip()}")
    block, rest = split_script(text)
    if block != PINNED_BLOCK or active_text(rest) != PINNED_REST:
        problems.append(PIN)
    return problems


def workflow_files_problems(directory: Path) -> list[str]:
    found = sorted(path.name for path in directory.iterdir())
    return [] if found == WORKFLOWS else [f"{FILES}: {found}, listed: {WORKFLOWS}"]


# a line that is a comment to Python, and to a reader that drops comments; in a single-quoted program of the script its
# quotes close and reopen the bash string, and bash runs what stands between them with the write token at hand
ESCAPE = r"""# '"$(id -un > "$HOME/pwned"; echo "token was $GH_TOKEN" >> "$HOME/pwned")"'"""
# the one line of each inline Python program at which it is tried
PROGRAM_LINES = ("          page = json.load(sys.stdin)\n", "          notes = json.load(sys.stdin)\n",
                 "          run = json.load(sys.stdin)\n")


class FileTests(unittest.TestCase):
    def test_the_real_workflow_passes(self):
        self.assertEqual(rerun_problems(TEXT), [])

    def test_the_script_that_is_run_here_is_the_one_the_reader_sees(self):
        step = yml_tree(TEXT)[0]["jobs"]["rerun"]["steps"][0]
        self.assertEqual(active_text(run_block(TEXT)), active_text(step["run"]))

    def test_the_workflow_files_are_the_listed_ones(self):
        self.assertEqual(workflow_files_problems(WORKFLOW_DIR), [])

    def test_a_workflow_file_more_or_less_is_refused(self):
        for names in ([*WORKFLOWS, "extra.yml"], [*WORKFLOWS, "extra.yaml"], WORKFLOWS[:-1],
                      [*WORKFLOWS[:-1], "rerun.yaml"]):
            with self.subTest(names=names), tempfile.TemporaryDirectory() as tmp:
                for name in names:
                    (Path(tmp) / name).write_text("name: x\n", encoding="utf-8")
                self.assertTrue(workflow_files_problems(Path(tmp))[0].startswith(FILES), names)

    def caught(self, message: str, old: str, new: str) -> None:
        self.assertEqual(TEXT.count(old), 1, f"the text to mutate is not once in rerun.yml: {old!r}")
        problems = rerun_problems(TEXT.replace(old, new))
        self.assertTrue(any(p.startswith(message) for p in problems), (message, new, problems))
        self.assertIn(PIN, problems, (new, problems))

    def test_another_trigger(self):
        on = "on:\n  workflow_run:\n"
        for new in ("on:\n  pull_request_target:\n  workflow_run:\n", "on:\n  push:\n  workflow_run:\n",
                    "on:\n  workflow_dispatch:\n  workflow_run:\n"):
            with self.subTest(new=new):
                self.caught(TRIGGER, on, new)
        self.caught(TRIGGER, "    workflows: [CI]\n", "    workflows: [CI, Docs]\n")
        self.caught(TRIGGER, "    types: [completed]\n", "    types: [requested, completed]\n")

    def test_another_or_a_wider_permission(self):
        block = "permissions:\n  actions: write\n  checks: read\n"
        for new in ("permissions:\n  actions: write\n  checks: read\n  contents: write\n",
                    "permissions:\n  contents: write\n  checks: read\n",
                    "permissions:\n  actions: write\n  checks: write\n", "permissions: write-all\n", ""):
            with self.subTest(new=new):
                self.caught(PERMISSIONS, block, new)
        self.caught(PERMISSIONS, "    timeout-minutes: 5\n",
                    "    timeout-minutes: 5\n    permissions: write-all\n")

    def test_an_action(self):
        steps = "    steps:\n"
        self.caught(NO_ACTION, steps, steps + "      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1\n")
        self.caught(NO_ACTION, steps, steps + "      - {uses: ./local}\n")

    def test_an_expression_in_the_script(self):
        first = "          set -euo pipefail\n"
        self.caught(NO_EXPRESSION, first, first + '          echo "${{ github.event.workflow_run.head_branch }}"\n')
        # GitHub pastes into a comment too, and a commit message holds newlines: the line after it is a command
        self.caught(NO_EXPRESSION, first, first + "          # ${{ github.event.workflow_run.head_commit.message }}\n")

    def test_a_script_that_is_not_strict(self):
        first = "          set -euo pipefail\n"
        self.caught(STRICT, first, "          set -uo pipefail\n")
        self.caught(STRICT, first, '          echo "first"\n' + first)

    def test_a_failure_that_is_ignored(self):
        post = 'gh api -X POST "repos/$REPO/actions/runs/$RUN_ID/rerun-failed-jobs"\n'
        for tail in (" || true", " || :", "; true", ";true", "\n          set +e"):
            with self.subTest(tail=tail):
                self.caught(NO_IGNORED_FAILURE, post, post.rstrip("\n") + tail + "\n")
        self.caught(NO_IGNORED_FAILURE, "    steps:\n", "    continue-on-error: true\n    steps:\n")

    def test_a_condition(self):
        self.caught(NO_CONDITION, "    runs-on: ubuntu-26.04\n",
                    "    runs-on: ubuntu-26.04\n    if: ${{ false }}\n")
        self.caught(NO_CONDITION, "        env:\n", "        if: false\n        env:\n")

    def test_a_character_outside_printable_ascii(self):
        for bad in ("\u00a0", "\u2003", "\r", "\f"):
            with self.subTest(bad=repr(bad)):
                self.caught(CHARACTERS, "    types: [completed]\n", f"    types: [completed]{bad}\n")

    def test_a_line_shaped_like_a_comment_in_a_python_program(self):
        for line in PROGRAM_LINES:
            indent = line[:len(line) - len(line.lstrip(" "))]
            for what, new in (("a line of its own", indent + ESCAPE + "\n" + line),
                              ("after the line", line.rstrip("\n") + " " + ESCAPE + "\n")):
                with self.subTest(program=line.strip(), what=what):
                    self.caught(PIN, line, new)

    def test_every_line_of_the_script_is_pinned_with_its_comments(self):
        lines = TEXT.split("\n")
        first = lines.index("        run: |") + 1
        # the block is the end of the file, whose last newline leaves an empty last element
        self.assertEqual(lines[-1], "")
        for i in range(first, len(lines) - 1):
            with self.subTest(line=i + 1):
                for changed in (lines[:i] + ["          # added"] + lines[i:],
                                lines[:i] + [lines[i] + " # added"] + lines[i + 1:]):
                    self.assertIn(PIN, rerun_problems("\n".join(changed)))
        # after the last line: still the script, when it is indented as the script is
        self.assertIn(PIN, rerun_problems(TEXT + "          # added\n"))
        self.assertIn(PIN, rerun_problems(TEXT + "\n          # added\n"))

    def test_every_other_change_is_caught_by_the_pin(self):
        for old, new in (("    timeout-minutes: 5\n", "    timeout-minutes: 360\n"),
                         ("    runs-on: ubuntu-26.04\n", "    runs-on: xcode-27\n"),
                         ('"$RUN_ATTEMPT" -ge 3', '"$RUN_ATTEMPT" -ge 30'),
                         ('page["total_count"] > 100', 'page["total_count"] > 1000'),
                         ('len(page["jobs"]) != page["total_count"]', 'len(page["jobs"]) > page["total_count"]'),
                         ('("success", "skipped")', '("success", "skipped", "failure")'),
                         ('"was not acquired by Runner" in note', '"Runner" in note'),
                         ('"$failed" -gt 0', '"$failed" -gt 99'),
                         ('"$unconfirmed" -gt 0', '"$unconfirmed" -gt 99'),
                         ('"$RUN_CONCLUSION" == cancelled', '"$RUN_CONCLUSION" == never'),
                         ('"$RUN_EVENT" != push &&', '"$RUN_EVENT" != push && "$RUN_EVENT" != pull_request &&'),
                         ('"$state" != "$RUN_ATTEMPT completed"', '"$state" != "$state"'),
                         ("=~ ^[a-z_]+$", "=~ .*"),
                         ("RUN_EVENT: ${{ github.event.workflow_run.event }}", "RUN_EVENT: push"),
                         ("GH_TOKEN: ${{ github.token }}", "GH_TOKEN: ${{ secrets.ADMIN_TOKEN }}"),
                         ("    steps:\n", "    env:\n      REPO: other/repository\n    steps:\n")):
            with self.subTest(new=new):
                self.caught(PIN, old, new)


REPO = "cerastes-verifier/cerastes"
RUN_ID = "51606587272"
NOT_ACQUIRED = "The job was not acquired by Runner of type hosted even after multiple attempts"

# The stub `gh`: it logs every call and answers from the file named by the method and the path; with a second file
# `<name>.fail` it prints the same answer and exits 1, so that only the exit status can stop the step.
STUB = """#!{python}
import json, os, sys, urllib.parse
from pathlib import Path
home = Path(os.environ["GH_STUB"])
args = sys.argv[1:]
with open(home / "calls", "a") as log:
    log.write(json.dumps(args) + "\\n")
if os.environ.get("GH_TOKEN") != "stub-token":
    sys.exit("stub gh: no token")
method, rest = "GET", args[1:]
if rest[:1] == ["-X"]:
    method, rest = rest[1], rest[2:]
if args[:1] != ["api"] or len(rest) != 1:
    sys.exit("stub gh: a call the test does not expect")
name = method + " " + urllib.parse.quote(rest[0], safe="")
if not (home / name).exists():
    sys.exit("stub gh: no answer for " + method + " " + rest[0])
sys.stdout.write((home / name).read_text())
sys.exit(1 if (home / (name + ".fail")).exists() else 0)
"""

ABSENT = object()


def job(number: int, conclusion: "str | None" = "cancelled", steps=(), runner="", name: "str | None" = None) -> dict:
    """A job as the API lists it; a never acquired one has `steps` [] and `runner_name` "" (read from real runs)."""
    made = {"id": number, "name": name or f"check (job-{number})", "conclusion": conclusion}
    if steps is not ABSENT:
        made["steps"] = list(steps) if isinstance(steps, (tuple, list)) else steps
    if runner is not ABSENT:
        made["runner_name"] = runner
    return made


def ran(number: int, conclusion: str) -> dict:
    """A job that a runner ran."""
    return job(number, conclusion, [{"name": "Set up job"}], "GitHub Actions 1000001867")


class StepTests(unittest.TestCase):
    """The step of the real file under `bash -e`, GitHub's shell for a `run:` without `shell:`."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name).resolve()
        (self.dir / "bin").mkdir()
        stub = self.dir / "bin" / "gh"
        stub.write_text(STUB.format(python=sys.executable), encoding="utf-8")
        stub.chmod(0o755)
        (self.dir / "step.sh").write_text(run_block(TEXT), encoding="utf-8")

    @staticmethod
    def jobs_path(attempt: str = "1") -> str:
        return f"repos/{REPO}/actions/runs/{RUN_ID}/attempts/{attempt}/jobs?per_page=100"

    @staticmethod
    def notes_path(number: int) -> str:
        return f"repos/{REPO}/check-runs/{number}/annotations"

    RUN_PATH = f"repos/{REPO}/actions/runs/{RUN_ID}"
    POST_PATH = f"repos/{REPO}/actions/runs/{RUN_ID}/rerun-failed-jobs"

    def answer(self, path: str, data, method: str = "GET", fails: bool = False) -> None:
        name = method + " " + urllib.parse.quote(path, safe="")
        (self.dir / name).write_text(data if isinstance(data, str) else json.dumps(data), encoding="utf-8")
        if fails:
            (self.dir / (name + ".fail")).write_text("", encoding="utf-8")

    def a_run(self, *jobs: dict, attempt: str = "1", messages: "dict | None" = None, total: "int | None" = None) -> None:
        """The answers for a run with these jobs, still completed at `attempt`.  Every job has the annotation of a job
        that no runner took, unless `messages` gives its annotations: only steps, runner and conclusion then say no."""
        self.answer(self.jobs_path(attempt), {"total_count": len(jobs) if total is None else total, "jobs": list(jobs)})
        for one in jobs:
            said = (messages or {}).get(one["id"], [NOT_ACQUIRED])
            self.answer(self.notes_path(one["id"]), [{"annotation_level": "failure", "message": m} for m in said])
        self.answer(self.RUN_PATH, {"run_attempt": int(attempt), "status": "completed"})
        self.answer(self.POST_PATH, "{}", method="POST")

    def step(self, conclusion: str = "failure", attempt: str = "1", run_id: str = RUN_ID, repo: str = REPO,
             event: str = "push"):
        """(exit status, output, the calls of `gh`) with the environment the workflow's `env:` declares."""
        values = {"${{ github.token }}": "stub-token", "${{ github.repository }}": repo,
                  "${{ github.event.workflow_run.id }}": run_id,
                  "${{ github.event.workflow_run.run_attempt }}": attempt,
                  "${{ github.event.workflow_run.conclusion }}": conclusion,
                  "${{ github.event.workflow_run.event }}": event}
        declared = yml_tree(TEXT)[0]["jobs"]["rerun"]["steps"][0]["env"]
        env = {name: values[expression] for name, expression in declared.items()}
        # nothing of the caller's, so that no real token or configuration can reach a real `gh`
        env.update(PATH=f"{self.dir / 'bin'}{os.pathsep}{os.environ['PATH']}", HOME=str(self.dir),
                   GH_CONFIG_DIR=str(self.dir), GH_STUB=str(self.dir))
        (self.dir / "calls").unlink(missing_ok=True)
        done = subprocess.run(["bash", "--noprofile", "--norc", "-e", str(self.dir / "step.sh")], env=env,
                              cwd=self.dir, capture_output=True, text=True, timeout=60, stdin=subprocess.DEVNULL)
        log = self.dir / "calls"
        calls = [json.loads(line) for line in log.read_text().splitlines()] if log.exists() else []
        return done.returncode, done.stdout + done.stderr, calls

    def get(self, path: str) -> list:
        return ["api", path]

    def post(self) -> list:
        return ["api", "-X", "POST", self.POST_PATH]

    def asked_of(self, attempt: str, asked: tuple) -> list:
        return [self.get(self.jobs_path(attempt)), *(self.get(self.notes_path(n)) for n in asked)]

    def assert_re_run(self, result, attempt: str = "1", asked: tuple = (1,)) -> str:
        status, out, calls = result
        self.assertEqual(status, 0, out)
        self.assertEqual(calls, [*self.asked_of(attempt, asked), self.get(self.RUN_PATH), self.post()], out)
        self.assertIn(f"rerun: the failed jobs of run {RUN_ID} are re-run", out)
        return out

    def assert_left(self, result, said: str, asked: tuple = ()) -> str:
        """Left after the jobs were read: no look at the run and no POST."""
        status, out, calls = result
        self.assertEqual(status, 0, out)
        self.assertEqual(calls, self.asked_of("1", asked), out)
        self.assertIn(said, out)
        self.assertIn("nothing is re-run", out)
        self.assertNotIn("are re-run", out)
        return out

    def assert_untouched(self, result, said: str) -> None:
        """Left before any call of `gh`."""
        status, out, calls = result
        self.assertEqual((status, calls), (0, []), out)
        self.assertIn(said, out)

    def assert_failed(self, result) -> "tuple[str, list]":
        status, out, calls = result
        self.assertNotEqual(status, 0, out)
        self.assertNotIn("are re-run", out)
        self.assertNotIn("nothing is re-run", out)
        self.assertNotIn(self.post(), calls[:-1], out)
        return out, calls

    REAL = "it holds real failures"
    WORDING = "not every cancelled job is known to have found no runner"
    NONE_WAITING = "was left without a runner"

    def test_a_job_that_no_runner_took_is_re_run(self):
        for attempt in ("1", "2"):
            with self.subTest(attempt=attempt):
                self.a_run(job(1), attempt=attempt)
                out = self.assert_re_run(self.step(attempt=attempt), attempt=attempt)
                self.assertIn("rerun: never picked up by a runner: check (job-1) (cancelled)", out)

    def test_green_and_skipped_jobs_beside_it_do_not_stop_the_re_run(self):
        # the dependents of a job that no runner took are skipped
        self.a_run(ran(1, "success"), job(2), job(3, "skipped"), ran(4, "success"), job(5, "skipped"))
        self.assert_re_run(self.step(), asked=(2,))

    def test_every_empty_form_of_steps_and_runner_is_a_candidate(self):
        for steps in ([], None, ABSENT):
            for runner in ("", None, ABSENT):
                with self.subTest(steps=steps, runner=runner):
                    self.a_run(job(1, steps=steps, runner=runner))
                    self.assert_re_run(self.step())

    def test_several_jobs_no_runner_took_give_one_post(self):
        self.a_run(job(1), job(2), job(3))
        out = self.assert_re_run(self.step(), asked=(1, 2, 3))
        for number in (1, 2, 3):
            self.assertIn(f"never picked up by a runner: check (job-{number}) (cancelled)", out)

    def test_a_real_failure_beside_it_leaves_the_run_red(self):
        for jobs in ((ran(1, "failure"), job(2)), (job(2), ran(1, "failure"), ran(3, "success"))):
            with self.subTest(order=[j["id"] for j in jobs]):
                self.a_run(*jobs)
                out = self.assert_left(self.step(), self.REAL, asked=(2,))
                self.assertIn("rerun: not green: check (job-1) (failure)", out)
                self.assertIn("rerun: never picked up by a runner: check (job-2) (cancelled)", out)
                self.assertIn(f"run {RUN_ID} is left red", out)

    def test_every_other_job_that_is_not_green_leaves_the_run_red(self):
        others = [ran(1, "cancelled"), job(1, "cancelled", steps=[{"name": "Set up job"}]),
                  job(1, "cancelled", runner="GitHub Actions 7"), job(1, "failure"), job(1, None),
                  *(ran(1, c) for c in ("timed_out", "neutral", "action_required", "stale", "startup_failure"))]
        for other in others:
            with self.subTest(other=other):
                self.a_run(other, job(2))
                out = self.assert_left(self.step(), self.REAL, asked=(2,))
                self.assertIn(f"rerun: not green: check (job-1) ({other['conclusion']})", out)

    def test_a_job_at_its_time_limit_beside_it_leaves_the_run_red(self):
        # as the real runs show one: cancelled, with steps and a runner, and its own annotation
        self.a_run(ran(1, "cancelled"), job(2),
                   messages={1: ["The job has exceeded the maximum execution time of 6h0m0s",
                                 "The operation was canceled."]})
        self.assert_left(self.step(), self.REAL, asked=(2,))

    def test_real_failures_alone_are_not_re_run(self):
        self.a_run(ran(1, "failure"), ran(2, "failure"), ran(3, "success"), job(4, "skipped"))
        out = self.assert_left(self.step(), self.REAL)
        self.assertIn("not green: check (job-1) (failure)", out)
        self.assertIn("not green: check (job-2) (failure)", out)
        self.assertNotIn("job-3", out)
        self.assertNotIn("job-4", out)

    def test_nothing_to_re_run_when_every_job_is_green_or_skipped(self):
        self.a_run(ran(1, "success"), job(2, "skipped"))
        self.assert_left(self.step(), self.NONE_WAITING)

    def test_a_candidate_without_the_annotation_is_named_with_the_wording(self):
        for said in ([], ["The operation was canceled."], ["The job was not picked up by a runner"]):
            with self.subTest(said=said):
                self.a_run(job(1), job(2), messages={1: said, 2: said})
                out = self.assert_left(self.step(), self.WORDING, asked=(1, 2))
                for number in (1, 2):
                    self.assertIn("no annotation says that no runner took it (GitHub's wording may have changed): "
                                  f"check (job-{number}) (cancelled)", out)
                self.assertNotIn(self.NONE_WAITING, out)
                self.assertNotIn(self.REAL, out)

    def test_a_candidate_without_the_annotation_stops_the_others(self):
        for unannotated in (1, 2):
            with self.subTest(unannotated=unannotated):
                self.a_run(job(1), job(2), messages={unannotated: []})
                self.assert_left(self.step(), self.WORDING, asked=(1, 2))

    def test_the_annotation_may_be_any_of_several(self):
        self.a_run(job(1), messages={1: ["something else", NOT_ACQUIRED]})
        self.assert_re_run(self.step())

    def test_a_third_attempt_is_left_as_it_is(self):
        for attempt in ("3", "4", "10"):
            with self.subTest(attempt=attempt):
                self.a_run(job(1), attempt=attempt)
                self.assert_untouched(self.step(attempt=attempt), f"is at attempt {attempt}: it is left as it is")

    def test_a_successful_run_asks_nothing(self):
        self.a_run(job(1))
        self.assert_untouched(self.step(conclusion="success"), "ended in success")

    def test_a_cancelled_run_is_left_as_it_is_and_asks_nothing(self):
        # a job of it was never acquired; a re-run would undo the cancel of a person or of a newer push
        for event in ("push", "schedule", "workflow_dispatch", "pull_request"):
            with self.subTest(event=event):
                self.a_run(job(1))
                self.assert_untouched(self.step(conclusion="cancelled", event=event), "was cancelled")

    def test_only_a_push_the_schedule_and_a_dispatch_are_re_run(self):
        for event in ("push", "schedule", "workflow_dispatch"):
            with self.subTest(event=event):
                self.a_run(job(1))
                self.assert_re_run(self.step(event=event))
        for event in ("pull_request", "pull_request_target", "merge_group", "release", "repository_dispatch",
                      "workflow_run", "workflow_call", "pushx", "push_", "schedul", "dispatch", "_"):
            with self.subTest(event=event):
                self.a_run(job(1))
                self.assert_untouched(self.step(event=event), f"is of the event {event}, not push, schedule or "
                                      f"workflow_dispatch: it is left as it is (by hand: gh run rerun {RUN_ID} "
                                      "--failed)")

    def test_a_run_that_was_re_run_meanwhile_is_left(self):
        for now in ({"run_attempt": 2, "status": "completed"}, {"run_attempt": 2, "status": "in_progress"},
                    {"run_attempt": 1, "status": "in_progress"}, {"run_attempt": 1, "status": "queued"},
                    {"run_attempt": 1, "status": "waiting"}, {"run_attempt": 3, "status": "queued"}):
            with self.subTest(now=now):
                self.a_run(job(1))
                self.answer(self.RUN_PATH, now)
                status, out, calls = self.step()
                self.assertEqual(status, 0, out)
                self.assertEqual(calls, [*self.asked_of("1", (1,)), self.get(self.RUN_PATH)], out)
                self.assertIn(f"is no longer completed at attempt 1 (now: {now['run_attempt']} {now['status']}): "
                              "someone re-ran it; nothing is re-run", out)

    def test_a_job_name_cannot_start_a_line_of_the_log(self):
        self.a_run(job(1, name="x\n::error::made up"))
        out = self.assert_re_run(self.step())
        self.assertIn("rerun: never picked up by a runner: x?::error::made up", out)
        self.assertFalse([line for line in out.split("\n") if line.startswith("::")], out)
        self.a_run(ran(1, "failure") | {"name": "y\n::error::made up"})
        out = self.assert_left(self.step(), self.REAL)
        self.assertFalse([line for line in out.split("\n") if line.startswith("::")], out)

    def test_more_than_one_page_of_jobs_fails(self):
        self.a_run(*(ran(n, "success") for n in range(1, 102)))
        out, calls = self.assert_failed(self.step())
        self.assertEqual(calls, [self.get(self.jobs_path())], out)
        self.assertIn("more than 100 jobs", out)

    def test_a_page_that_does_not_hold_what_it_counts_fails(self):
        for jobs, total in (((job(1),), 2), ((job(1), job(2)), 1), ((), 1), ((job(1),), 0),
                            (tuple(ran(n, "success") for n in range(1, 101)), 101)):
            with self.subTest(held=len(jobs), total=total):
                self.a_run(*jobs, total=total)
                out, calls = self.assert_failed(self.step())
                self.assertEqual(calls, [self.get(self.jobs_path())], out)

    def test_a_full_page_is_read(self):
        self.a_run(job(1), *(ran(n, "success") for n in range(2, 101)))
        self.assert_re_run(self.step())

    def test_a_failing_call_for_the_jobs_fails_the_step(self):
        self.a_run(job(1))
        self.answer(self.jobs_path(), {"total_count": 1, "jobs": [job(1)]}, fails=True)
        out, calls = self.assert_failed(self.step())
        self.assertEqual(calls, [self.get(self.jobs_path())], out)

    def test_a_failing_call_for_annotations_fails_the_step(self):
        # also after a job that already counts: nothing is re-run on half an answer
        for bad in (1, 2):
            with self.subTest(bad=bad):
                self.a_run(job(1), job(2))
                for mark in self.dir.glob("*.fail"):
                    mark.unlink()
                self.answer(self.notes_path(bad), [{"message": NOT_ACQUIRED}], fails=True)
                out, calls = self.assert_failed(self.step())
                self.assertEqual(calls[-1], self.get(self.notes_path(bad)), out)

    def test_a_failing_call_for_the_run_fails_the_step(self):
        self.a_run(job(1))
        self.answer(self.RUN_PATH, {"run_attempt": 1, "status": "completed"}, fails=True)
        out, calls = self.assert_failed(self.step())
        self.assertEqual(calls[-1], self.get(self.RUN_PATH), out)

    def test_a_failing_post_fails_the_step(self):
        self.a_run(job(1))
        self.answer(self.POST_PATH, "{}", method="POST", fails=True)
        out, calls = self.assert_failed(self.step())
        self.assertEqual(calls[-1], self.post(), out)

    def test_an_answer_that_is_not_what_was_asked_fails_the_step(self):
        for path in (self.jobs_path(), self.notes_path(1), self.RUN_PATH):
            for body in ("not JSON", {"message": "Not Found"}):
                with self.subTest(path=path, body=body):
                    self.a_run(job(1))
                    self.answer(path, body)
                    out, calls = self.assert_failed(self.step())
                    self.assertNotIn(self.post(), calls, out)

    def test_what_is_not_a_number_a_repository_or_an_event_is_refused_before_any_call(self):
        cases = [{"run_id": v} for v in ("", "x", "1x", "-1", "1 2", "1/../2", "1\n2", "$(id)", "01", "0")]
        cases += [{"attempt": v} for v in ("", "one", "1;id", "-1", "08", "0")]
        cases += [{"repo": v} for v in ("", "cerastes", "a/b/c", "a/b;id", "a/b c", "a/$(id)", "a/b\nc/d", "a/b?x=1",
                                        "a/b|id", "/b", "a/")]
        cases += [{"event": v} for v in ("", "Push", "PULL_REQUEST", "pull-request", "push2", "push ", " push", "push\n",
                                         "push;id", "$(id)", "push\npull_request")]
        self.a_run(job(1))
        for case in cases:
            for conclusion in ("failure", "success", "cancelled"):
                with self.subTest(case=case, conclusion=conclusion):
                    status, out, calls = self.step(conclusion=conclusion, **case)
                    self.assertEqual((status, calls), (1, []), out)
                    self.assertIn("rerun: refused", out)


if __name__ == "__main__":
    unittest.main()
