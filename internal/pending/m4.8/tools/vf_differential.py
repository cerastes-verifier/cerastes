#!/usr/bin/env python3
"""The VeriFast differential of lane V (M4.8): run VeriFast on the originals of cerastes's C ports.

VeriFast is read only: every run works on a copy in <out>/run/<key>/. Each run goes through memrun.

    vf_differential.py originals [--out DIR]   every original with its testsuite.mysh command
    vf_differential.py file KEY PATH           one copy PATH under KEY's command (a twin's edit)
"""
import json
import os
import re
import shutil
import subprocess
import sys

VERIFAST = "/home/matt/Documents/verifast"
HERE = os.path.dirname(os.path.abspath(__file__))
MEMRUN = os.path.join(HERE, "..", "tools", "memrun")

NO_OVF = ["-c", "-disable_overflow_check"]
# key: (original below the VeriFast checkout, testsuite.mysh line or None, flags, both provers)
ORIGINALS = {
    "account": ("tutorial_solutions/account.c", 439, NO_OVF, True),
    "address_of_local": ("examples/address_of_local.c", 94, NO_OVF + ["-allow_should_fail"], True),
    "byref": ("tutorial_solutions/byref.c", 455, NO_OVF, True),
    "call_in_struct_init": ("tests/call_in_struct_init.c", 510, ["-c"], False),
    "carrays": ("examples/carrays.c", 274, ["-c", "-allow_should_fail"], True),
    "cell": ("examples/cell.c", None, ["-c"], False),
    "deposit": ("tutorial_solutions/deposit.c", 440, NO_OVF, True),
    "functions": ("examples/functions/functions.c", None, ["-c"], False),
    "global_points_to_syntax": ("examples/global_points_to_syntax.c", 185,
                                ["-disable_overflow_check"], True),
    "globals": ("examples/globals.c", 184, ["-disable_overflow_check"], True),
    "issue310": ("tests/issue310.c", None, ["-c"], False),
    "malloc_block": ("tutorial_solutions/malloc_block.c", None, ["-c"], False),
    "memcmp": ("tutorial_solutions/memcmp.c", 476, ["-c"], True),
    "memcpy": ("tutorial_solutions/memcpy.c", 475, ["-c"], True),
    "popn": ("tutorial_solutions/popn.c", 446, NO_OVF, True),
    "push_all": ("tutorial_solutions/push_all.c", 451, NO_OVF, True),
    "reverse": ("tutorial_solutions/reverse.c", 452, NO_OVF, True),
    "stack": ("tutorial_solutions/stack.c", 443, NO_OVF, True),
    "strlen": ("tutorial_solutions/strlen.c", 477, NO_OVF, True),
    "struct_assignment": ("examples/struct_assignment.c", 265, ["-c"], True),
    "sum": ("tutorial_solutions/sum.c", 445, NO_OVF, True),
    "sum_full": ("tutorial_solutions/sum_full.c", 449, NO_OVF, True),
    "swap": ("examples/swap.c", 267, [], True),
}


def run_one(key, source, flags, redux, rundir):
    """One VeriFast run of a copy of `source`; returns the verdict record."""
    name = os.path.basename(ORIGINALS[key][0])
    os.makedirs(rundir, exist_ok=True)
    target = os.path.join(rundir, name)
    if os.path.abspath(source) != os.path.abspath(target):
        shutil.copyfile(source, target)
    command = [os.path.join(VERIFAST, "bin", "verifast")] + flags
    if redux:
        command += ["-prover", "redux"]
    command.append(name)
    done = subprocess.run([MEMRUN] + command, cwd=rundir, capture_output=True, text=True,
                          timeout=200)
    text = done.stdout + done.stderr
    errors = re.findall(r"^(\S+?)\((\d+),\s*(\d+)(?:-(?:\d+,)?\d+)?\): (?:error: )?(.*)$", text, re.M)
    ok = re.search(r"^0 errors found.*$", text, re.M)
    if ok and done.returncode == 0:
        verdict = "verified"
    elif errors:
        verdict = "error"
    else:
        verdict = "other"
    record = {"command": " ".join(["verifast"] + command[1:]), "exit": done.returncode,
              "verdict": verdict, "text": text.strip()}
    if verdict == "error":
        record["statement"] = statement_line(command, rundir)
    if verdict == "error":
        first = errors[0]
        record["file"] = first[0]
        record["line"] = int(first[1])
        record["message"] = first[3]
    return record


def statement_line(command, rundir):
    """The statement VeriFast was executing when it failed: the innermost "Executing ..." entry of
    the -json trace (the message's own location is often the contract clause being consumed)."""
    done = subprocess.run([MEMRUN, command[0], "-json"] + command[1:], cwd=rundir,
                          capture_output=True, text=True, timeout=200)
    try:
        report = json.loads(done.stdout.splitlines()[0])[3]["result"]
        for entry in report[1]:
            if entry[0] == "Executing" and entry[-1].startswith("Executing"):
                return entry[-2][1][0][1]
    except (ValueError, KeyError, IndexError, TypeError):
        pass
    return None


def short(record):
    if record["verdict"] == "error":
        return "error %s:%d %s" % (record["file"], record["line"], record["message"])
    if record["verdict"] == "verified":
        return [l for l in record["text"].splitlines() if l.startswith("0 errors found")][-1]
    return "OTHER exit %d: %s" % (record["exit"], record["text"][-300:])


def originals(out):
    results = {}
    for key, (path, suite_line, flags, both) in sorted(ORIGINALS.items()):
        source = os.path.join(out, "orig", path)
        if not os.path.exists(source):
            os.makedirs(os.path.dirname(source), exist_ok=True)
            shutil.copyfile(os.path.join(VERIFAST, path), source)
        runs = []
        for redux in ([False, True] if both else [False]):
            record = run_one(key, source, flags, redux, os.path.join(out, "run", key))
            record["set"] = "testsuite" if suite_line else "plain"
            runs.append(record)
            print(key, "prover=redux" if redux else "default", short(record), flush=True)
            # no testsuite line: where `-c` fails by an overflow, the option too
            if suite_line is None and record["verdict"] == "error" and "overflow" in record[
                    "message"].lower() + record["message"].lower().replace("underflow", "overflow"):
                again = run_one(key, source, flags + ["-disable_overflow_check"], redux,
                                os.path.join(out, "run", key))
                again["set"] = "no-overflow"
                runs.append(again)
                print(key, "no-overflow", short(again), flush=True)
        # where the testsuite's command switches the check off: the same with it on
        if suite_line is not None and "-disable_overflow_check" in flags:
            on = run_one(key, source, [f for f in flags if f != "-disable_overflow_check"], False,
                         os.path.join(out, "run", key))
            on["set"] = "overflow-on"
            runs.append(on)
            print(key, "overflow-on", short(on), flush=True)
        results[key] = {"original": path, "testsuite_line": suite_line, "runs": runs}
    with open(os.path.join(out, "originals.json"), "w") as f:
        json.dump(results, f, indent=1)


def main():
    out = HERE
    args = sys.argv[1:]
    if "--out" in args:
        i = args.index("--out")
        out = os.path.abspath(args[i + 1])
        del args[i:i + 2]
    if args and args[0] == "originals":
        originals(out)
    elif len(args) == 3 and args[0] == "file":
        key, path = args[1], args[2]
        flags = ORIGINALS[key][2]
        record = run_one(key, path, flags, False, os.path.join(out, "run", "file-" + key))
        print(short(record))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
