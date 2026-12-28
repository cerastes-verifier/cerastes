// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The passes of system_read.h.
//
// EDG fields used (third_party/edg/src/il_def.h):
//   il_header.primary_source_file; a_source_file::first_child_file and ::next (the include tree, in include order), ::full_name (150: NULL for a
//   record that a #line directive, a linemarker or `#pragma GCC system_header` made), ::file_name (the display name), ::first_seq_number (the
//   sequence number of a file's first line; the line before it is the `#include` directive in the file that includes it, which the lexer reads
//   one line at a time), ::from_system_include_dir (218-225: the file was found in a system include directory, or is included by a file that has
//   the flag, by quotes or angle brackets).  il_header.macros (a `a_macro` for each `#define` and `#undef`: ::is_undef,
//   ::is_command_line_definition, ::is_predefined, ::text "#define NAME list", source_corresp.decl_position).
#include "system_read.h"

#include <cstddef>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "diagnostics.h"
#include "edg_il.h"
#include "il_query.h"
#include "verify_config.h"

namespace cerastes {

namespace {

// One file record of the include tree.  `parent`: the index of the record that includes it, its own index for a root (the primary file, and
// each continuation of it).
struct IncludeRecord
{
    a_source_file_ptr file {nullptr};
    std::size_t parent {0U};
};

// Every file record of the unit, in include order, a record before the ones it includes: the walk that both passes share.  False, with the
// report made, where the tree is not of the shape the walk knows.
bool walk_include_records(std::vector<IncludeRecord>& out)
{
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr)
    {
        return true;
    }
    auto shape = [](const char* what)
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(), {what});
        return false;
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
            return shape("the include tree has a top-level file record that is not the primary file's continuation");
        }
        roots.push_back(c);
    }
    // A record to be visited and the index of the one that includes it (kRoot: a root).
    constexpr std::size_t kRoot {static_cast<std::size_t>(-1)};
    std::vector<std::pair<a_source_file_ptr, std::size_t>> stack;
    // The first root's records are popped first: push the roots last to first.
    for (auto it {roots.rbegin()}; it != roots.rend(); ++it)
    {
        stack.emplace_back(*it, kRoot);
    }
    std::set<a_source_file_ptr> visited;
    while (!stack.empty())
    {
        const auto [file, parent] {stack.back()};
        stack.pop_back();
        if (!visited.insert(file).second)
        {
            return shape("the include tree has a file record twice");
        }
        const std::size_t at {out.size()};
        out.push_back({file, parent == kRoot ? at : parent});
        std::vector<a_source_file_ptr> kids;
        for (a_source_file_ptr c {file->first_child_file}; c != nullptr; c = c->next)
        {
            kids.push_back(c);
        }
        // Include order, deterministically: the first child is popped first.
        for (auto it {kids.rbegin()}; it != kids.rend(); ++it)
        {
            stack.emplace_back(*it, at);
        }
    }
    return true;
}

// At the `#include` that reached `f`: the line before the first line of `top`, which must lie in `anchor`; else the file's first position,
// else none.
void report_at_include(Diag tag, const std::vector<std::string>& args, a_source_file_ptr f, a_source_file_ptr anchor,
                       a_source_file_ptr top)
{
    if (anchor != nullptr && top != nullptr && top->first_seq_number > 1U)
    {
        const a_seq_number seq {top->first_seq_number - 1U};
        if (physical_file(seq) == anchor)
        {
            a_source_position at {};
            at.seq = seq;
            at.column = 1;
            report(tag, at, args);
            return;
        }
    }
    // No include line is known: the file's first position, else none.
    if (f->first_seq_number != 0U && physical_file(f->first_seq_number) == f)
    {
        a_source_position at {};
        at.seq = f->first_seq_number;
        at.column = 1;
        report(tag, at, args);
        return;
    }
    report_at(tag, DiagPos(), args);
}

const char* display_name(a_source_file_ptr f)
{
    return f->file_name != nullptr ? f->file_name : f->full_name;
}

// A record on the walk of report_program_files_read_as_system.  `anchor`: the nearest ancestor that is a placed record the front end did not
// mark (the primary file, or a program file read normally): the file whose text holds the `#include` the user wrote.  `top`: the first marked
// record below `anchor` on the way down, the one that `#include` reached.  `covered`: an ancestor was already reported.
struct Frame
{
    a_source_file_ptr file {nullptr};
    a_source_file_ptr anchor {nullptr};
    a_source_file_ptr top {nullptr};
    bool covered {false};
    // The record is the primary file's continuation: its children are read as the primary's.
    bool continuation {false};
};

// The index of the first row of `rows` under one of whose directories the canonical path `path` lies, or -1.
int row_of(const std::vector<CxxLibraryRow>& rows, const std::string& path)
{
    for (std::size_t k {0U}; k < rows.size(); ++k)
    {
        for (const std::string& d : rows[k].dirs)
        {
            if (path_is_under(path, d))
            {
                return static_cast<int>(k);
            }
        }
    }
    return -1;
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
    std::vector<IncludeRecord> records;
    if (!walk_include_records(records))
    {
        return true;
    }
    if (program_file(primary))
    {
        // Never true (nothing includes the primary file, and only a Microsoft preinclude forces the flag): kept as a net.
        report_at_include(Diag::program_file_read_as_system, {display_name(primary)}, primary, nullptr, nullptr);
        return true;
    }
    bool any {false};
    std::vector<Frame> frames(records.size());
    for (std::size_t i {0U}; i < records.size(); ++i)
    {
        a_source_file_ptr file {records[i].file};
        if (records[i].parent == i)
        {
            // `physical_file` names the primary's own record for every line of the primary file, a continuation's too
            frames[i] = {file, primary, nullptr, false, file != primary};
            continue;
        }
        const Frame& parent {frames[records[i].parent]};
        const a_source_file_ptr f {parent.file};
        const bool placed {f->full_name != nullptr};
        // A continuation of the primary file is never marked here: it is the program's own text, whatever a linemarker's flags say.
        const bool marked {placed && !parent.continuation && f->from_system_include_dir};
        Frame k;
        k.file = file;
        // A record without a file name is transparent: its children are included by the file it was made in.
        k.anchor = (placed && !marked && !parent.continuation) ? f : parent.anchor;
        k.top = (placed && !marked) ? nullptr : (marked && parent.top == nullptr) ? f : parent.top;
        k.covered = parent.covered;
        if (!k.covered && program_file(k.file))
        {
            report_at_include(Diag::program_file_read_as_system, {display_name(k.file)}, k.file, k.anchor,
                              k.top == nullptr ? k.file : k.top);
            any = true;
            k.covered = true;
        }
        frames[i] = k;
    }
    return any;
}

bool report_cxx_libraries_read()
{
    VerifyConfig& cfg {verify_config()};
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr || cfg.cxx_libraries.empty())
    {
        return false;
    }
    std::vector<IncludeRecord> records;
    if (!walk_include_records(records))
    {
        return true;
    }
    // A record's `anchor` is the nearest ancestor whose text is the program's (not a system file and not a library file, by path): the file
    // whose `#include` line reaches it, through `top`, the record that line opened.
    struct Reached
    {
        a_source_file_ptr anchor {nullptr};
        a_source_file_ptr top {nullptr};
    };
    std::vector<Reached> reached(records.size());
    std::set<std::pair<a_source_file_ptr, a_seq_number>> reported; // one report for each `#include` line
    bool any {false};
    for (std::size_t i {0U}; i < records.size(); ++i)
    {
        a_source_file_ptr file {records[i].file};
        const bool root {records[i].parent == i};
        Reached r;
        if (!root)
        {
            const std::size_t up {records[i].parent};
            const bool from_root {records[up].parent == up};
            a_source_file_ptr parent {records[up].file};
            if (from_root)
            {
                // `physical_file` names the primary's own record for every line of the primary file, a continuation's too
                r = {primary, file};
            }
            else if (parent->full_name != nullptr &&
                     !is_system_file(cfg.system_dirs, cfg.cerastes_header, parent->full_name, cfg.library_dirs) &&
                     !is_library_file(cfg.library_dirs, parent->full_name))
            {
                r = {parent, file};
            }
            else
            {
                r = reached[up];
            }
        }
        reached[i] = r;
        if (file->full_name == nullptr)
        {
            continue; // a record of a `#line` directive: its text is its parent's
        }
        const int row {row_of(cfg.cxx_libraries, canonical_path(file->full_name))};
        if (row == 0)
        {
            cfg.out.read_cxx_library = true;
        }
        else if (row > 0)
        {
            any = true;
            const a_seq_number line {r.top != nullptr ? r.top->first_seq_number : 0U};
            if (reported.insert({r.anchor, line}).second)
            {
                report_at_include(Diag::other_cxx_library_read,
                                  {display_name(file), cfg.cxx_libraries[static_cast<std::size_t>(row)].label,
                                   cfg.cxx_libraries.front().label},
                                  file, r.anchor, r.top);
            }
        }
    }
    if (any || !cfg.out.read_cxx_library)
    {
        return any;
    }
    // The version the line prints is the row's: every definition of the version macro that a file of the chosen library made in this run
    // says the same (that definition, not the macro's last state).  A difference is a table out of date: never a program's fault.
    const CxxLibraryRow& row {cfg.cxx_libraries.front()};
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_undef || m->is_command_line_definition || m->is_predefined || m->text == nullptr ||
            m->source_corresp.name == nullptr || row.version_macro != m->source_corresp.name ||
            m->source_corresp.decl_position.seq == 0U)
        {
            continue;
        }
        const a_source_file_ptr f {physical_file(m->source_corresp.decl_position.seq)};
        if (f == nullptr || f->full_name == nullptr || row_of(cfg.cxx_libraries, canonical_path(f->full_name)) != 0)
        {
            continue;
        }
        if (!says_major_version(m->text, row.version_macro, row.major))
        {
            cfg.out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
            report_at(Diag::internal_inconsistency, DiagPos(),
                      {"the C++ library read is not the version of the table's row " + row.label + ": \"" +
                       std::string(m->text) + "\" in " + display_name(f)});
            return true;
        }
    }
    return false;
}

} // namespace cerastes
