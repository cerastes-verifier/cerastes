#!/usr/bin/env python3
"""Writes the drafts of the examples of `verifying.adoc`, "Includes first" (S18).

`page/a/`: the headers under `examples/verifying/headers/`, as briefed (check_doc_examples.py refuses that).
`page/b/`: the headers under `tests/annotations/headers/`, reached by a relative path, as system_route_fixed.c does.
"""
import os
import shutil

ROOT = os.path.dirname(os.path.abspath(__file__))
TAG = "cerastes-unsupported_annotation"
MARK = "// <- here"

HEADERS = {
    "cap.h": "#include <cerastes.h>\n\nint cap(void)\n    CERASTES_ENSURES(r, r == N);\n",
    "cap_3.h": "#define N 3\n#include \"cap.h\"\n",
    "counter.h": "#include <cerastes.h>\n\nstruct counter;\n\nvoid counter_reset(struct counter *c)\n"
                 "    CERASTES_REQUIRES(cerastes_owns(*c))\n    CERASTES_ENSURES(cerastes_owns(*c));\n",
    "counter_def.h": "struct counter {\n  int n;\n};\n",
}

MAIN = "int cap(void)\n{\n  return 3;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int v = cap();\n  CERASTES_CHECK(v == 3);\n  return 0;\n}\n"
RESET = ("void counter_reset(struct counter *c)\n{\n  c->n = 0;\n}\n\nint main(void)\n{\n  struct counter c = {1};\n"
         "  counter_reset(&c);\n  return 0;\n}\n")


def examples(inc, preamble):
    return {
        "includes_first_rejected.c": ("rejected", "c23, c++20", None,
            "A `#define` and a typedef above the include of the program's own header: each would change what the header says, so each is refused.",
            f"#define N 3  {MARK}\ntypedef int count_t;  {MARK}\n{inc('cap.h')}\n" + MAIN.replace("int v", "count_t v")),
        "includes_first_fixed.c": ("verified", "c23, c++20", None,
            "The way out: a small header holds the `#define` and includes the other, and the file includes that one first.",
            f"{inc('cap_3.h')}\ntypedef int count_t;\n\n" + MAIN.replace("int v", "count_t v")),
        "structure_in_c_file_rejected.c": ("rejected", "c23", "C++ refuses `cerastes_owns(*c)` while the structure is incomplete",
            "A header's contract owns a structure that this file defines: another file could give it other members.",
            f"{inc('counter.h')}\nstruct counter {{  {MARK}\n  int n;\n}};\n\n" + RESET),
        "structure_in_private_header.c": ("verified", "c23", "C++ refuses `cerastes_owns(*c)` while the structure is incomplete",
            "The way out: the structure is defined in a header, one that only this file includes.",
            f"{inc('counter.h')}{inc('counter_def.h')}\n" + RESET),
    }


def lines(text):
    return [i + 1 for i, line in enumerate(text.split("\n")) if MARK in line]


def render(kind, mode, c_only, comment, code):
    marks = lines(code)
    code = code.replace("  " + MARK, "")
    head = [f"// expect: rejected {TAG} @ L0"] * len(marks) if kind == "rejected" else ["// expect: verified", "// expect: native-ok"]
    head.append(f"// mode: {mode}")
    if c_only:
        head.append(f"// c-only: {c_only}")
    head.append(f"// {comment}")
    head.append("// tag::source[]")
    off = len(head)
    for i, ln in enumerate(marks):
        head[i] = f"// expect: rejected {TAG} @ L{ln + off}"
    return "\n".join(head) + "\n" + code + "// end::source[]\n"


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


def tagged(body):
    return "// tag::source[]\n" + body + "// end::source[]\n"


shutil.rmtree(os.path.join(ROOT, "page"), ignore_errors=True)
ex = os.path.join("doc", "modules", "ROOT", "examples", "verifying")
# a: headers beside the examples
for name, body in HEADERS.items():
    write(os.path.join(ROOT, "page", "a", ex, "headers", name), tagged(body))
for name, spec in examples(lambda h: f'#include "headers/{h}"\n', None).items():
    write(os.path.join(ROOT, "page", "a", ex, name), render(*spec))
# b: headers that the tests of H1 and H2 include already, reached by a relative path
for d, src in (("annotations", os.path.join(ROOT, "..", "test-mutator", "drafts", "tests", "annotations", "headers")),
               ("memory", os.path.join(ROOT, "drafts", "tests", "memory", "headers"))):
    shutil.copytree(src, os.path.join(ROOT, "page", "b", "tests", d, "headers"))


def test_header(area, name):
    return f'#include "../../../../../tests/{area}/headers/{name}"\n'


WIDGET = ("void widget_set(struct widget *w, int k)\n{\n  w->n = k;\n  w->m = k;\n}\n\n"
          "int main(void)\n{\n  struct widget v = {0, 0};\n  widget_set(&v, 1);\n  return 0;\n}\n")
B = examples(lambda h: "", None)
value = test_header("annotations", "own_text_value.h")
wrapper = test_header("annotations", "own_text_config_wrapper.h")
opaque = test_header("memory", "own_text_structure_private.h")
definition = test_header("memory", "own_text_structure_private_def.h")
codes = {
    "includes_first_rejected.c": f"#define N 3  {MARK}\ntypedef int count_t;  {MARK}\n{value}\n" + MAIN.replace("int v", "count_t v"),
    "includes_first_fixed.c": f"{wrapper}\ntypedef int count_t;\n\n" + MAIN.replace("int v", "count_t v"),
    "structure_in_c_file_rejected.c": f"{opaque}\nstruct widget {{  {MARK}\n  int n;\n  int m;\n}};\n\n" + WIDGET,
    "structure_in_private_header.c": f"{opaque}{definition}\n" + WIDGET,
}
for name, spec in B.items():
    write(os.path.join(ROOT, "page", "b", ex, name), render(*spec[:4], codes[name]))
