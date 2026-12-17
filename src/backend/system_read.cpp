// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The pass of system_read.h.
//
// EDG fields used (third_party/edg/src/il_def.h):
//   il_header.primary_source_file; a_source_file::first_child_file and ::next (the include tree, in include order), ::full_name (150: NULL for a
//   record that a #line directive, a linemarker or `#pragma GCC system_header` made), ::file_name (the display name), ::first_seq_number (the
//   sequence number of a file's first line; the line before it is the `#include` directive in the file that includes it, which the lexer reads
//   one line at a time), ::from_system_include_dir (218-225: the file was found in a system include directory, or is included by a file that has
//   the flag, by quotes or angle brackets).
#include "system_read.h"

#include <set>
#include <string>
#include <vector>

#include "diagnostics.h"
#include "edg_il.h"
#include "il_query.h"
#include "verify_config.h"

namespace cerastes {

namespace {

// A record on the walk.  `anchor`: the nearest ancestor that is a placed record the front end did not mark (the primary file, or a program file
// read normally): the file whose text holds the `#include` the user wrote.  `top`: the first marked record below `anchor` on the way down, the one
// that `#include` reached.  `covered`: an ancestor was already reported.
struct Frame
{
    a_source_file_ptr file {nullptr};
    a_source_file_ptr anchor {nullptr};
    a_source_file_ptr top {nullptr};
    bool covered {false};
    // The record is the primary file's continuation (see report_program_files_read_as_system): its children are read as the primary's.
    bool continuation {false};
};

void report_file(a_source_file_ptr f, a_source_file_ptr anchor, a_source_file_ptr top)
{
    const std::vector<std::string> args {f->file_name != nullptr ? f->file_name : f->full_name};
    // At the `#include` that reached it: the line before the first line of `top`, which must lie in `anchor`.
    if (anchor != nullptr && top != nullptr && top->first_seq_number > 1U)
    {
        const a_seq_number seq {top->first_seq_number - 1U};
        if (physical_file(seq) == anchor)
        {
            a_source_position at {};
            at.seq = seq;
            at.column = 1;
            report(Diag::program_file_read_as_system, at, args);
            return;
        }
    }
    // No include line is known: the file's first position, else none.
    if (f->first_seq_number != 0U && physical_file(f->first_seq_number) == f)
    {
        a_source_position at {};
        at.seq = f->first_seq_number;
        at.column = 1;
        report(Diag::program_file_read_as_system, at, args);
        return;
    }
    report_at(Diag::program_file_read_as_system, DiagPos(), args);
}

} // namespace

bool report_program_files_read_as_system()
{
    const VerifyConfig& cfg {verify_config()};
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr)
    {
        return false;
    }
    auto program_file = [&](a_source_file_ptr f)
    {
        // A record with no file name (a #line directive, a linemarker, a pragma) is refused where the verified file holds it (item 4).
        return f->full_name != nullptr && f->from_system_include_dir &&
               is_program_file(cfg.system_dirs, cfg.cerastes_header, cfg.library_dirs, cfg.vlibc_source_dirs,
                               f->full_name);
    };
    // Positive identification of the tree's shape.  The walk follows the include records below the primary file and below its *continuations*: a
    // linemarker that resumes the primary file (`# 4 "<the primary's name>" 2`, the shape of preprocessor output; a standard `#line` never clones: it
    // makes a record with no `full_name`) makes the
    // front end clone the primary's record and link the copy as `primary->next` (clone_current_input_file, lexical.c:8369-8427: a struct copy, so
    // `full_name` is pointer-equal to the primary's); the files included after that point hang below the clone.  A top-level sibling with the
    // primary's own `full_name` is that continuation, and its include lines are the program's own unmarked text (the directive itself is refused
    // afterwards by `line_directive_in_verify`, which runs because this pass then reports nothing, and which finds the pair's opener, a record with no
    // `full_name`, by walking this same tree (question 634); the clone is never reported itself, even
    // when a linemarker's flag 3 marked it).  Any other top-level record is a shape the walk does not know: `internal_inconsistency` (Audit SYS S4,
    // SYS2 S1).  The driver's command line has no preinclude and implicit inclusion puts its records below the primary (lexical.c:8208-8218).
    std::vector<a_source_file_ptr> roots {primary};
    std::set<a_source_file_ptr> seen {primary};
    for (a_source_file_ptr c {primary->next}; c != nullptr; c = c->next)
    {
        if (primary->full_name == nullptr || c->full_name != primary->full_name || !seen.insert(c).second)
        {
            verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
            report_at(Diag::internal_inconsistency, DiagPos(),
                      {"the include tree has a top-level file record that is not the primary file's continuation"});
            return true;
        }
        roots.push_back(c);
    }
    bool any {false};
    if (program_file(primary))
    {
        // Never true (nothing includes the primary file, and only a Microsoft preinclude forces the flag): kept as a net.
        report_file(primary, nullptr, nullptr);
        return true;
    }
    std::vector<Frame> stack;
    auto push_children = [&](const Frame& parent)
    {
        std::vector<Frame> kids;
        const a_source_file_ptr f {parent.file};
        const bool placed {f->full_name != nullptr};
        // A continuation of the primary file is never marked here: it is the program's own text, whatever a linemarker's flags say.
        const bool marked {placed && !parent.continuation && f->from_system_include_dir};
        for (a_source_file_ptr c {f->first_child_file}; c != nullptr; c = c->next)
        {
            Frame k;
            k.file = c;
            // A record without a file name is transparent: its children are included by the file it was made in.
            k.anchor = (placed && !marked && !parent.continuation) ? f : parent.anchor;
            k.top = (placed && !marked) ? nullptr : (marked && parent.top == nullptr) ? f : parent.top;
            k.covered = parent.covered;
            kids.push_back(k);
        }
        // Include order, deterministically: the first child is popped first.
        for (auto it {kids.rbegin()}; it != kids.rend(); ++it)
        {
            stack.push_back(*it);
        }
    };
    // The first root's children are popped first: push the roots last to first.
    for (auto it {roots.rbegin()}; it != roots.rend(); ++it)
    {
        Frame root;
        root.file = *it;
        // `physical_file` names the primary's own record for every line of the primary file, a continuation's too
        root.anchor = primary;
        root.continuation = *it != primary;
        push_children(root);
    }
    while (!stack.empty())
    {
        Frame t {stack.back()};
        stack.pop_back();
        if (!seen.insert(t.file).second)
        {
            verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
            report_at(Diag::internal_inconsistency, DiagPos(), {"the include tree has a file record twice"});
            return true;
        }
        if (!t.covered && program_file(t.file))
        {
            report_file(t.file, t.anchor, t.top == nullptr ? t.file : t.top);
            any = true;
            t.covered = true;
        }
        push_children(t);
    }
    return any;
}

} // namespace cerastes
