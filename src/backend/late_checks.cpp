// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// See late_checks.h.
//
// EDG fields used (third_party/edg/src/il_def.h): il_header.primary_source_file; a_source_file::first_child_file and ::next (the
// include tree, in include order), ::full_name (NULL for a record that a #line directive, a linemarker or a pragma made),
// ::file_name and ::first_seq_number (the line before it is the `#include` directive's last line in the including file).
#include "late_checks.h"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "annotation_checks.h"
#include "diagnostics.h"
#include "edg_il.h"
#include "il_query.h"
#include "macro_channel.h"
#include "pp_scan.h"

namespace cerastes {

namespace {

// ---- the files the front end read ------------------------------------------------------------------------------------------

// The physical line of a sequence number, and the record of the file that holds it
std::pair<a_source_file_ptr, unsigned long> physical_line(a_seq_number seq)
{
    a_source_file_ptr f {nullptr};
    a_line_number line {0U};
    a_boolean at_end {FALSE};
    conv_seq_to_physical_file_and_line(seq, &f, &line, &at_end);
    return {f, static_cast<unsigned long>(line)};
}

// One time that the front end read a file.  `path`: the line of the `#include` in each file above it, from the primary file's down,
// so that `path` followed by a line number is that line's place in the order of translation.
struct FileRecord
{
    a_source_file_ptr file {nullptr};
    std::vector<unsigned long> path;
};

// Every record of a file with a name, in the order of translation.  The shape of the tree was checked by the earlier gate that
// walks it (system_read.cpp).
void walk_records(a_source_file_ptr f, const std::vector<unsigned long>& path, std::vector<FileRecord>& out)
{
    if (f->full_name != nullptr)
    {
        out.push_back({f, path});
    }
    for (a_source_file_ptr c {f->first_child_file}; c != nullptr; c = c->next)
    {
        unsigned long line {0U};
        if (c->first_seq_number > 1U)
        {
            const auto [in, at] {physical_line(c->first_seq_number - 1U)};
            line = in == f ? at : 0UL;
        }
        std::vector<unsigned long> below {path};
        below.push_back(line);
        walk_records(c, below, out);
    }
}

std::vector<FileRecord> file_records()
{
    std::vector<FileRecord> out;
    if (il_header.primary_source_file != nullptr)
    {
        walk_records(il_header.primary_source_file, {}, out);
    }
    return out;
}

// An error and its place in the order of translation: the path of the file's record, the line and the column
struct Late
{
    std::vector<unsigned long> order;
    LateError error;
};

// A file of the program: neither a system file nor a file of vlibc's shim
bool program_record(const FileRecord& r)
{
    return !is_system_file(r.file->full_name) && !is_library_file(r.file->full_name);
}

std::string read_text(const char* path, bool& ok)
{
    std::ifstream in(path, std::ios::binary);
    ok = static_cast<bool>(in);
    return std::string {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

DiagPos place(a_source_file_ptr f, unsigned long line, unsigned long col)
{
    DiagPos p;
    p.known = true;
    p.file = f->file_name != nullptr ? f->file_name : f->full_name;
    p.full_name = f->full_name;
    p.line = line;
    p.col = col;
    return p;
}

std::vector<unsigned long> order_of(std::vector<unsigned long> path, unsigned long line, unsigned long col)
{
    path.push_back(line);
    path.push_back(col);
    return path;
}

void add(std::vector<Late>& out, Diag tag, std::vector<unsigned long> order, const DiagPos& at, const std::string& what)
{
    LateError error;
    error.error = rendered_error(tag, at, {what});
    out.push_back({std::move(order), std::move(error)});
}

// ---- (1) `#include_next` in a file of the program ----------------------------------------------------------------------------

// gcc and the front end begin the search of an `#include_next` at the start of the search list where the including file was not
// found through a searched directory, Clang after the including file's place.  Every directive of that name that any reading of a
// file of the program shows, in a skipped group too.
void include_next_of_the_program(const std::vector<FileRecord>& records, std::vector<Late>& out)
{
    const bool cplusplus {il_header.source_language != sl_C};
    std::set<std::string> done;
    for (const FileRecord& r : records)
    {
        if (!program_record(r) || !done.insert(canonical_path(r.file->full_name)).second)
        {
            continue;
        }
        bool ok {false};
        const std::string text {read_text(r.file->full_name, ok)};
        std::vector<std::vector<PpDirective>> readings;
        std::string why {"the file cannot be read"};
        if (!ok || !pp_directives(text, cplusplus, readings, why))
        {
            add(out, Diag::preprocessor_scan_incomplete, order_of(r.path, 1U, 1U), place(r.file, 1U, 1U), why);
            continue;
        }
        std::set<std::pair<unsigned long, unsigned long>> found; // line and column
        for (const std::vector<PpDirective>& reading : readings)
        {
            for (const PpDirective& d : reading)
            {
                if (d.name == "include_next")
                {
                    found.insert({d.line, d.col});
                }
            }
        }
        for (const auto& [line, col] : found)
        {
            add(out, Diag::ambiguous_source_text, order_of(r.path, line, col), place(r.file, line, col),
                "`#include_next` in a file of the program (where that file was not found through a searched directory, GCC "
                "begins the search at its start and Clang after the file's place; write `#include`)");
        }
    }
}

// ---- (2) whether a function of the platform's can throw ------------------------------------------------------------------------

// What one declaration, as it is written, says
enum class Throws
{
    can,
    cannot,
    unsaid, // a destructor's without a specification
    unknown
};

// `declared`: the type as the declaration writes it (a_src_seq_secondary_decl::declared_type, il_def.h:2152; a definition's
// a_routine::declared_type).  The specification is a_routine_type_supplement::exception_specification (il_def.h:7730).
Throws throws_of(a_type_ptr declared, a_routine_ptr r)
{
    const bool dealloc {r->special_kind == sfk_operator &&
                        (r->variant.opname_kind == onk_delete || r->variant.opname_kind == onk_array_delete)};
    const bool dtor {r->special_kind == sfk_destructor};
    // without a specification a deallocation function cannot throw
    const Throws absent {dealloc ? Throws::cannot : dtor ? Throws::unsaid : Throws::can};
    if (declared == nullptr)
    {
        return Throws::unknown;
    }
    a_type_ptr t {skip_typerefs(declared)};
    if (t == nullptr || t->kind != tk_routine || t->variant.routine.extra_info == nullptr)
    {
        return Throws::unknown;
    }
    an_exception_specification_ptr e {t->variant.routine.extra_info->exception_specification};
    if (e == nullptr)
    {
        return absent;
    }
    if (e->compiler_generated)
    {
        return dealloc || dtor ? absent : Throws::unknown;
    }
    if (e->indeterminate || e->arg_cached || e->copy_from_prototype)
    {
        return Throws::unknown;
    }
    if (e->from_attribute)
    {
        return Throws::cannot;
    }
    if (e->is_noexcept)
    {
        if (e->variant.noexcept_arg != nullptr && e->variant.noexcept_arg->kind == ck_template_param)
        {
            return Throws::unknown;
        }
        return e->throw_any ? Throws::can : Throws::cannot;
    }
    return e->throw_any || e->variant.exception_specification_type_list != nullptr ? Throws::can : Throws::cannot;
}

// The `nothrow` attribute, which the specification does not show (ak_nothrow, il_def.h:3008)
bool has_nothrow(an_attribute_ptr a, bool primary_only)
{
    for (; a != nullptr; a = a->next)
    {
        if (a->kind == ak_nothrow && (!primary_only || a->on_primary_declaration))
        {
            return true;
        }
    }
    return false;
}

struct Declaration
{
    a_routine_ptr routine {nullptr};
    a_source_position pos {};
    Throws throws {Throws::unknown};
    bool nothrow {false};
};

// The function that a declaration declares: a function with C language linkage is the same one by its name, in whatever
// namespace; another by its entry.
using Function = std::pair<std::string, a_routine_ptr>;

Function function_of(a_routine_ptr r)
{
    a_type_ptr t {r->type != nullptr ? skip_typerefs(r->type) : nullptr};
    const bool c_linkage {r->source_corresp.name != nullptr && t != nullptr && t->kind == tk_routine &&
                          t->variant.routine.extra_info != nullptr &&
                          t->variant.routine.extra_info->routine_name_linkage == nlk_external &&
                          r->source_corresp.name_linkage == nlk_external};
    return c_linkage ? Function {r->source_corresp.name, nullptr} : Function {std::string(), r};
}

struct Declarations
{
    std::map<Function, std::vector<Declaration>> program;
    std::map<Function, std::vector<Declaration>> platform;
    std::vector<Function> order; // the functions of `program`, in the order of their first declaration there

    void add(a_routine_ptr r, const a_source_position& p, Throws throws, bool nothrow)
    {
        if (p.seq == 0U || r == nullptr)
        {
            return;
        }
        const Function f {function_of(r)};
        if (seq_in_verified_file(p.seq) && !seq_in_library_file(p.seq))
        {
            std::vector<Declaration>& list {program[f]};
            if (list.empty())
            {
                order.push_back(f);
            }
            list.push_back({r, p, throws, nothrow});
        }
        else
        {
            platform[f].push_back({r, p, throws, nothrow});
        }
    }
};

Declarations declarations_of_functions()
{
    Declarations d;
    const IlEntities e {collect_entities()};
    for (const auto& [r, list] : e.secondary_decls)
    {
        for (const IlEntities::SecondaryDecl& s : list)
        {
            d.add(r, s.position, throws_of(s.declared_type, r), has_nothrow(s.attributes, false));
        }
    }
    for (a_routine_ptr r : e.routines)
    {
        if (r->defined && r->declared_type != nullptr)
        {
            d.add(r, r->source_corresp.decl_position, throws_of(r->declared_type, r),
                  has_nothrow(r->source_corresp.attributes, true));
        }
    }
    auto function_template = [](a_template_ptr t)
    {
        return t->kind == templk_function || t->kind == templk_member_function;
    };
    std::set<a_template_ptr> with_entry;
    for (const auto& [t, s] : e.template_secondary_decls)
    {
        with_entry.insert(t);
        if (function_template(t) && t->prototype_instantiation.routine != nullptr)
        {
            a_routine_ptr r {t->prototype_instantiation.routine};
            d.add(r, s.position, throws_of(s.declared_type, r), has_nothrow(s.attributes, false));
        }
    }
    // A later declaration of a function template that is no definition has an entry of its own and no type: what it says cannot
    // be told
    for (a_template_ptr t : e.templates)
    {
        if (!function_template(t) || t->prototype_instantiation.routine == nullptr || with_entry.count(t) != 0U)
        {
            continue;
        }
        const a_template_ptr first {t->canonical_template != nullptr ? t->canonical_template : t};
        if (first->definition_template != t)
        {
            d.add(t->prototype_instantiation.routine, t->source_corresp.decl_position, Throws::unknown, false);
        }
    }
    return d;
}

// The order of a position of the IL
std::vector<unsigned long> order_at(const std::vector<FileRecord>& records, const a_source_position& p)
{
    const auto [file, line] {physical_line(p.seq)};
    for (const FileRecord& r : records)
    {
        if (r.file == file)
        {
            return order_of(r.path, line, p.column);
        }
    }
    return order_of({}, line, p.column);
}

void other_exception_specifications(const std::vector<FileRecord>& records, std::vector<Late>& out)
{
    if (il_header.source_language == sl_C)
    {
        return;
    }
    const Declarations d {declarations_of_functions()};
    std::set<std::pair<std::string, unsigned long>> lines;
    for (const Function& f : d.order)
    {
        const auto platform {d.platform.find(f)};
        if (platform == d.platform.end())
        {
            continue;
        }
        for (const Declaration& p : d.program.at(f))
        {
            const bool differs {std::any_of(platform->second.begin(), platform->second.end(),
                                            [&](const Declaration& q)
                                            {
                                                return p.throws == Throws::unknown || q.throws == Throws::unknown ||
                                                       p.throws != q.throws || p.nothrow != q.nothrow;
                                            })};
            if (!differs)
            {
                continue;
            }
            const DiagPos at {diag_position(p.pos)};
            if (lines.insert({at.full_name, at.line}).second)
            {
                const char* name {p.routine->source_corresp.name != nullptr ? p.routine->source_corresp.name : "?"};
                add(out, Diag::ambiguous_source_text, order_at(records, p.pos), at,
                    std::string("this declaration of \"") + name +
                        "\" and the header's do not say the same of whether it can throw, which is part of its type "
                        "(include the header and leave this declaration out, or write the header's `noexcept`)");
            }
        }
    }
}

// ---- (3) record 0083 item 10: the names of <cerastes.h> and of vlibc's headers ------------------------------------------------

// The defining files F of item 10: <cerastes.h> and the files of vlibc's shim directory, among those the front end read
struct Defining
{
    std::string header; // <cerastes.h>
    std::string shim;   // vlibc's shim directory
    std::set<std::string> read;

    bool holds(const std::string& canonical) const
    {
        return read.count(canonical) != 0U;
    }
};

// The names that only cerastes may see, each with the defining files that have it
using Names = std::map<std::string, std::set<std::string>>;

class NameCollector
{
public:
    explicit NameCollector(const Defining& d) : m_defining {d} {}

    // A definition or a declaration of `name` at `seq`: in a defining file it makes the name, in a system file of the platform's
    // it takes the name out, since a build has it from there
    void place(const char* name, a_seq_number seq)
    {
        if (name == nullptr || seq == 0U)
        {
            return;
        }
        const a_source_file_ptr f {physical_file(seq)};
        if (f == nullptr || f->full_name == nullptr)
        {
            return;
        }
        auto it {m_canonical.find(f)};
        if (it == m_canonical.end())
        {
            it = m_canonical.emplace(f, canonical_path(f->full_name)).first;
        }
        if (m_defining.holds(it->second))
        {
            m_names[name].insert(it->second);
        }
        else if (is_system_file(it->second))
        {
            m_platform.insert(name);
        }
    }

    Names names() const
    {
        Names out {m_names};
        for (const std::string& n : m_platform)
        {
            out.erase(n);
        }
        return out;
    }

private:
    const Defining& m_defining;
    std::map<a_source_file_ptr, std::string> m_canonical;
    Names m_names;
    std::set<std::string> m_platform;
};

bool at_global_scope(const a_source_correspondence& sc)
{
    return sc.parent_scope == nullptr || sc.parent_scope->kind == sck_file;
}

// Every macro of which the front end placed a definition, and every entity of the global namespace of which it placed a
// declaration, the first or a later one
void collect_names(const IlEntities& e, NameCollector& names)
{
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (!m->is_undef && !m->is_command_line_definition && !m->is_predefined)
        {
            names.place(m->source_corresp.name, m->source_corresp.decl_position.seq);
        }
    }
    std::map<a_template_ptr, std::vector<a_seq_number>> templates;
    for (const auto& [t, d] : e.template_secondary_decls)
    {
        templates[t].push_back(d.position.seq);
    }
    for (const auto& [entry, kind] : e.entities)
    {
        a_source_correspondence* sc {source_corresp_for_il_entry(entry, kind)};
        if (sc == nullptr || kind == iek_macro || kind == iek_template_parameter || kind == iek_label ||
            kind == iek_namespace || sc->name == nullptr || !at_global_scope(*sc))
        {
            continue;
        }
        names.place(sc->name, sc->decl_position.seq);
        auto later = [&](const auto& map, auto key)
        {
            const auto it {map.find(key)};
            if (it != map.end())
            {
                for (const auto& d : it->second)
                {
                    names.place(sc->name, d.seq);
                }
            }
        };
        if (kind == iek_routine)
        {
            const auto it {e.secondary_decls.find(reinterpret_cast<a_routine_ptr>(entry))};
            if (it != e.secondary_decls.end())
            {
                for (const IlEntities::SecondaryDecl& d : it->second)
                {
                    names.place(sc->name, d.position.seq);
                }
            }
        }
        else if (kind == iek_variable)
        {
            later(e.variable_secondary_decls, reinterpret_cast<a_variable_ptr>(entry));
        }
        else if (kind == iek_type)
        {
            const a_type_ptr t {reinterpret_cast<a_type_ptr>(entry)};
            later(e.type_secondary_decls, t);
            // the enumerators of an unscoped enumeration are names of the global namespace
            if (t->kind == tk_integer && t->variant.integer.enum_type && !t->variant.integer.is_scoped_enum)
            {
                for (a_constant_ptr c {t->variant.integer.enum_info.constant_list}; c != nullptr; c = c->next)
                {
                    names.place(c->source_corresp.name, c->source_corresp.decl_position.seq);
                }
            }
        }
        else if (kind == iek_template)
        {
            for (const a_seq_number seq : templates[reinterpret_cast<a_template_ptr>(entry)])
            {
                names.place(sc->name, seq);
            }
        }
    }
}

// An operator, a literal operator or a conversion at namespace scope in a defining file is reached without writing a name
bool declares_an_operator(const IlEntities& e, const Defining& defining)
{
    return std::any_of(e.routines.begin(), e.routines.end(),
                       [&](a_routine_ptr r)
                       {
                           const a_scope_ptr s {r->source_corresp.parent_scope};
                           return (r->special_kind == sfk_operator || r->special_kind == sfk_udl_operator ||
                                   r->special_kind == sfk_conversion) &&
                                  (s == nullptr || s->kind == sck_file || s->kind == sck_namespace) &&
                                  r->source_corresp.decl_position.seq != 0U &&
                                  defining.holds(physical_path(r->source_corresp.decl_position));
                       });
}

// An `#include` line of the program that names a defining file, as one reading of its file by the front end has it
struct IncludeLine
{
    std::set<std::string> files;     // the defining files that the line brings in a build
    std::vector<unsigned long> path; // its place in the order of translation
    SourcePlace place;
    bool processed {
        false}; // shown without the listing: it stands outside every conditional group of a file that was read
};

// The files that the line `#include <h>` or `"h"` brings in a build.  `opened`: the file that the front end's record says this
// line opened ("": none).  `guards`: the guards of vlibc's headers that their own files defined.
std::set<std::string> files_of_include(const std::string& word, const std::string& opened, const Defining& defining,
                                       const std::set<std::string>& guards)
{
    if (word.size() < 3U || (word.front() != '<' && word.front() != '"'))
    {
        return {};
    }
    const std::string name {word.substr(1U, word.size() - 2U)};
    std::string file;
    if (name == "cerastes.h")
    {
        file = defining.header;
    }
    else if (name == "vlibc/stdlib.h" || name == "vlibc/string.h" || name == "vlibc/cstdlib")
    {
        file = defining.shim + name.substr(5U);
    }
    else
    {
        return {};
    }
    // between quotes, only where the front end opened that file from this line
    if (word.front() == '"' && opened != file)
    {
        return {};
    }
    std::set<std::string> files {file};
    if ((name == "vlibc/stdlib.h" && guards.count("VLIBC_STDLIB_H") != 0U) ||
        (name == "vlibc/string.h" && guards.count("VLIBC_STRING_H") != 0U))
    {
        files.insert(defining.header);
    }
    return files;
}

// vlibc's headers bring <cerastes.h> only where their guard is their own: defined by the program or the command line, the body is
// skipped in a build too
std::set<std::string> own_guards(const Defining& defining)
{
    std::set<std::string> guards;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_undef || m->is_command_line_definition || m->is_predefined || m->source_corresp.name == nullptr ||
            m->source_corresp.decl_position.seq == 0U)
        {
            continue;
        }
        const std::string name {m->source_corresp.name};
        if ((name == "VLIBC_STDLIB_H" &&
             physical_path(m->source_corresp.decl_position) == defining.shim + "/stdlib.h") ||
            (name == "VLIBC_STRING_H" && physical_path(m->source_corresp.decl_position) == defining.shim + "/string.h"))
        {
            guards.insert(name);
        }
    }
    return guards;
}

// A file of the program for item 10: vlibc's own sources are none
bool scanned_record(const FileRecord& r)
{
    return program_record(r) && !is_vlibc_source_file(verify_config().vlibc_source_dirs, r.file->full_name);
}

std::vector<IncludeLine> include_lines(const std::vector<FileRecord>& records, const Defining& defining,
                                       const std::set<std::string>& guards)
{
    const bool cplusplus {il_header.source_language != sl_C};
    std::vector<IncludeLine> out;
    for (const FileRecord& r : records)
    {
        if (!scanned_record(r))
        {
            continue;
        }
        bool ok {false};
        const std::string text {read_text(r.file->full_name, ok)};
        std::vector<std::vector<PpDirective>> readings;
        std::string why;
        if (!ok || !pp_directives(text, cplusplus, readings, why) || readings.empty())
        {
            continue; // no line counts
        }
        // the file that each include line of this reading opened, by the line of the directive's end
        std::map<unsigned long, std::string> opened;
        for (a_source_file_ptr c {r.file->first_child_file}; c != nullptr; c = c->next)
        {
            if (c->full_name != nullptr && c->first_seq_number > 1U)
            {
                const auto [in, line] {physical_line(c->first_seq_number - 1U)};
                if (in == r.file)
                {
                    opened[line] = canonical_path(c->full_name);
                }
            }
        }
        // line -> what each reading of the text shows of it: the files, and whether it stands outside every conditional group
        struct Seen
        {
            std::set<std::string> files;
            size_t readings {0U};
            size_t outside {0U};
        };
        std::map<unsigned long, Seen> seen;
        for (const std::vector<PpDirective>& reading : readings)
        {
            int depth {0};
            for (const PpDirective& d : reading)
            {
                if (d.name == "if" || d.name == "ifdef" || d.name == "ifndef")
                {
                    ++depth;
                }
                else if (d.name == "endif")
                {
                    --depth;
                }
                else if (d.name == "include" && !d.words.empty())
                {
                    const auto child {opened.lower_bound(d.line)};
                    const std::string file {
                        child != opened.end() && child->first <= d.include_end_line ? child->second : std::string()};
                    const std::set<std::string> files {files_of_include(d.words.front(), file, defining, guards)};
                    if (files.empty())
                    {
                        continue;
                    }
                    Seen& s {seen[d.line]};
                    if (s.readings != 0U && s.files != files)
                    {
                        continue; // the readings differ in what the line names: it does not count
                    }
                    s.files = files;
                    ++s.readings;
                    s.outside += depth == 0 ? 1U : 0U;
                }
            }
        }
        for (const auto& [line, s] : seen)
        {
            if (s.readings == readings.size())
            {
                std::vector<unsigned long> path {r.path};
                path.push_back(line);
                out.push_back({s.files, path, {r.file->full_name, line}, s.outside == readings.size()});
            }
        }
    }
    return out;
}

std::string name_clause(const std::string& name, const std::set<std::string>& files, const Defining& defining)
{
    if (name == "cerastes")
    {
        return "behind a bare <stdlib.h> cerastes has the namespace of <cerastes.h> and the build does not, unless the program "
               "includes that header by its name: write `#include <cerastes.h>` before this place";
    }
    std::string header {"<cerastes.h>"};
    if (files.count(defining.header) == 0U && !files.empty())
    {
        header = "<vlibc" + files.begin()->substr(defining.shim.size()) + ">";
    }
    return "cerastes has it from " + header +
           " and the build does not, unless the program includes that header by its name: write "
           "`#include " +
           header + "` before this place";
}

// ---- (5) five functions that g++ and clang give different types ------------------------------------------------------------------

// glibc's <wchar.h> declares the two C++ overloads of these only for a compiler that says it is GCC 4.4 or later (decision 0011,
// amendment of 2026-12-28): over a pointer to const, g++'s returns a pointer to const, Clang's and the front end's one to
// non-const, so an overload chosen by the type is another function.  No such function has a contract: a call was refused before.
const std::set<std::string> kOtherTypes {"wcschr", "wcspbrk", "wcsrchr", "wcsstr", "wmemchr"};

// The names of item 10 and their defining files, the namespace among them; empty where no defining file was read
Names names_of_the_headers(Defining& defining, const std::vector<FileRecord>& records)
{
    for (const FileRecord& r : records)
    {
        const std::string c {canonical_path(r.file->full_name)};
        if (c == defining.header || path_is_under(c, defining.shim))
        {
            defining.read.insert(c);
        }
    }
    if (defining.read.empty())
    {
        return {};
    }
    const IlEntities e {collect_entities()};
    if (declares_an_operator(e, defining))
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(),
                  {"a header of cerastes declares an operator at namespace scope (record 0083 item 10)"});
        return {};
    }
    NameCollector collector {defining};
    collect_names(e, collector);
    Names names {collector.names()};
    // the namespace, which C has none of: its name stands in every written-out annotation, so it is read outside `[[ ]]` alone
    if (il_header.source_language != sl_C && defining.holds(defining.header))
    {
        names["cerastes"] = {defining.header};
    }
    return names;
}

// Fills `late` with the reads, in the program's text, of the names of item 10 and of (5).  One pass over the text and over the
// front end's macro records for both.  A read of item 10 carries the include lines that the listing could still excuse it by.
void reads_of_names(const std::vector<FileRecord>& records, std::vector<Late>& late, VerifyOutput& out)
{
    const VerifyConfig& cfg {verify_config()};
    Defining defining {cfg.cerastes_header, cfg.library_dirs.empty() ? std::string() : cfg.library_dirs.front(), {}};
    const Names names {cfg.library_dirs.empty() ? Names {} : names_of_the_headers(defining, records)};
    const bool cplusplus {il_header.source_language != sl_C};
    if (names.empty() && !cplusplus)
    {
        return;
    }
    std::map<std::string, const FileRecord*> earliest; // canonical path -> the first reading of the file
    for (const FileRecord& r : records)
    {
        earliest.emplace(canonical_path(r.file->full_name), &r);
    }
    const std::vector<IncludeLine> includes {names.empty() ? std::vector<IncludeLine> {}
                                                           : include_lines(records, defining, own_guards(defining))};
    if (cfg.include_evidence)
    {
        for (const IncludeLine& i : includes)
        {
            if (i.processed)
            {
                out.evidenced_includes.push_back(i.place);
            }
        }
    }
    NameReads target;
    for (const auto& [name, files] : names)
    {
        target.names.insert(name);
    }
    if (cplusplus)
    {
        target.names.insert(kOtherTypes.begin(), kOtherTypes.end());
    }
    target.noun = "the name ";
    target.clause = [&](const std::string& name)
    {
        const auto it {names.find(name)};
        if (it != names.end())
        {
            return name_clause(name, it->second, defining);
        }
        return std::string {
            "it is a function of the C library to which g++ and clang give different types over one library (over "
            "a pointer to const, g++'s returns a pointer to const, and clang's and cerastes's one to non-const), "
            "so cerastes would verify another program than the one that is built: do not name it in a file that "
            "cerastes verifies"};
    };
    target.skipped = [](const char* full)
    {
        return is_library_file(full) || is_vlibc_source_file(verify_config().vlibc_source_dirs, full);
    };
    target.writes = true;
    target.plain_outside_attributes = "cerastes";
    target.every_read = true;
    // the names that the command line itself defines: such a definition is refused whatever the program includes
    std::set<std::string> defined_on_command_line;
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        if (m->is_command_line_definition && !m->is_undef && m->source_corresp.name != nullptr)
        {
            defined_on_command_line.insert(m->source_corresp.name);
        }
    }
    const auto sink = [&](const DiagPos& at, const std::string& what, const std::string& name)
    {
        const auto files {names.find(name)};
        auto brings = [&](const IncludeLine& i)
        {
            return files != names.end() && std::any_of(files->second.begin(), files->second.end(),
                                                       [&](const std::string& f)
                                                       {
                                                           return i.files.count(f) != 0U;
                                                       });
        };
        LateError error;
        std::vector<unsigned long> order;
        if (at.known)
        {
            const std::string full {canonical_path(at.full_name)};
            if (!full.empty() && (is_system_file(full) || is_library_file(full) ||
                                  is_vlibc_source_file(verify_config().vlibc_source_dirs, full)))
            {
                return; // the text of no file of the program
            }
            std::vector<unsigned long> read; // the place of the read in the order of translation
            const auto r {earliest.find(full)};
            if (r != earliest.end())
            {
                read = r->second->path;
                read.push_back(at.line);
                order = order_of(r->second->path, at.line, at.col);
                error.read = {r->second->file->full_name, at.line};
            }
            for (const IncludeLine& i : includes)
            {
                if (!brings(i) || read.empty() || !(i.path < read))
                {
                    continue;
                }
                if (i.processed)
                {
                    return; // the build reads the header before this place
                }
                error.includes.push_back(i.place);
            }
        }
        else if (defined_on_command_line.count(name) == 0U)
        {
            // a name in a replacement list of the command line has no place: a line of the program that brings the header,
            // wherever it stands, excuses it
            for (const IncludeLine& i : includes)
            {
                if (!brings(i))
                {
                    continue;
                }
                if (i.processed)
                {
                    return;
                }
                error.includes.push_back(i.place);
            }
        }
        error.one_a_line = at.known;
        error.error = files != names.end() ? rendered_error(Diag::verifier_header_name, at, {what})
                                           : rendered_text_error(Diag::config_macro_read, at,
                                                                 what + " (decision 0011, amendment of 2026-12-28)");
        late.push_back({order, std::move(error)});
    };
    collect_name_reads(name_reads(target), target, sink);
}

// ---- (8) functions with the GNU attribute `noreturn` -----------------------------------------------------------------------------

// Clang keeps the attribute in the function's type, GCC and the front end do not (on a pointer's declarator GCC keeps it too), so
// a comparison of two function types picks another overload (decision 0011, amendment of 2026-12-28, (8); question 2042).
// `[[noreturn]]` is not in the type for any of the three: every other spelling counts, `[[gnu::noreturn]]` among them
// (an_attribute::family and ::namespace_name, il_def.h).
bool is_type_noreturn(an_attribute_ptr a)
{
    return a->kind == ak_noreturn && (a->family != af_std || a->namespace_name != nullptr);
}

struct WalkedEntries
{
    std::vector<an_expr_node_ptr> nodes;
};

WalkedEntries* g_walked {nullptr};

void walked_entry(char* entry, an_il_entry_kind kind)
{
    if (kind == iek_expr_node)
    {
        g_walked->nodes.push_back(reinterpret_cast<an_expr_node_ptr>(entry));
    }
}

WalkedEntries walk_everything()
{
    WalkedEntries out;
    g_walked = &out;
    walk_file_scope_il(walked_entry, nullptr, nullptr, nullptr, nullptr, /*clear_fe_pointers=*/FALSE);
    for (a_memory_region_number region {FILE_SCOPE_REGION_NUMBER + 1}; region <= highest_used_region_number; ++region)
    {
        if (mem_region_table[region] != nullptr)
        {
            walk_routine_scope_il(region, walked_entry, nullptr, nullptr, nullptr, nullptr,
                                  /*clear_fe_pointers=*/FALSE);
        }
    }
    g_walked = nullptr;
    return out;
}

// A place in a file of the program: its file by canonical path, and line and column.  An empty file: none.
struct ProgramPlace
{
    std::string file;
    unsigned long line {0U};
    unsigned long col {0U};
};

ProgramPlace program_place(const a_source_position& p)
{
    if (p.seq == 0U)
    {
        return {};
    }
    const DiagPos at {diag_position(p)};
    if (!at.known)
    {
        return {};
    }
    const std::string full {canonical_path(at.full_name)};
    if (full.empty() || is_system_file(full) || is_library_file(full) ||
        is_vlibc_source_file(verify_config().vlibc_source_dirs, full))
    {
        return {};
    }
    return {full, at.line, at.col};
}

// The name of an entity, "" for none
std::string entity_name(const a_source_correspondence& sc)
{
    return sc.name != nullptr ? std::string {sc.name} : std::string {};
}

bool is_call(an_expr_operator_kind k)
{
    return k == eok_call || k == eok_dot_member_call || k == eok_points_to_member_call;
}

// The routine that a call node names directly, else nullptr
an_expr_node_ptr callee_of(an_expr_node_ptr n)
{
    if (n->kind != enk_operation || !is_call(n->variant.operation.kind))
    {
        return nullptr;
    }
    an_expr_node_ptr f {n->variant.operation.operands};
    if (f != nullptr && f->kind == enk_operation &&
        (f->variant.operation.kind == eok_dot_static || f->variant.operation.kind == eok_points_to_static))
    {
        f = f->variant.operation.operands != nullptr ? f->variant.operation.operands->next : nullptr;
    }
    return f != nullptr && f->kind == enk_routine ? f : nullptr;
}

// One report a line between this rule and that of the `noexcept` operand (the driver's): the error carries its line
void add_at_line(std::vector<Late>& out, std::vector<unsigned long> order, const DiagPos& at, const std::string& what)
{
    add(out, Diag::unsupported_expression, std::move(order), at, what);
    out.back().error.one_a_line = true;
    out.back().error.read = {canonical_path(at.full_name), at.line};
}

void noreturn_functions(const std::vector<FileRecord>& records, std::vector<Late>& out, NoreturnFacts& facts)
{
    if (il_header.source_language == sl_C)
    {
        return;
    }
    const IlEntities e {collect_entities()};
    // every list of attributes of a function or a function template, its declarations' included
    std::vector<std::pair<a_routine_ptr, an_attribute_ptr>> lists;
    for (a_routine_ptr r : e.routines)
    {
        lists.emplace_back(r, r->source_corresp.attributes);
    }
    for (const auto& [r, list] : e.secondary_decls)
    {
        for (const IlEntities::SecondaryDecl& d : list)
        {
            lists.emplace_back(r, d.attributes);
        }
    }
    for (a_template_ptr t : e.templates)
    {
        if (t->kind == templk_function || t->kind == templk_member_function)
        {
            lists.emplace_back(t->prototype_instantiation.routine, t->source_corresp.attributes);
        }
    }
    for (const auto& [t, d] : e.template_secondary_decls)
    {
        if (t->kind == templk_function || t->kind == templk_member_function)
        {
            lists.emplace_back(t->prototype_instantiation.routine, d.attributes);
        }
    }
    std::set<a_routine_ptr> marked;
    for (const auto& [r, first] : lists)
    {
        for (an_attribute_ptr a {first}; a != nullptr; a = a->next)
        {
            if (!is_type_noreturn(a))
            {
                continue;
            }
            const ProgramPlace at {program_place(a->position)};
            if (r != nullptr)
            {
                marked.insert(r);
                const std::string name {entity_name(r->source_corresp)};
                // the front end spells such a character as `\u00e9`, the program's text as itself: the driver's check of the
                // operands that the front end drops could not match the two
                if (!at.file.empty() &&
                    std::any_of(name.begin(), name.end(),
                                [](char ch)
                                {
                                    return ch == '\\' || static_cast<unsigned char>(ch) >= 0x80U;
                                }) &&
                    facts.reported.insert({at.file, at.line}).second)
                {
                    add_at_line(
                        out, order_at(records, a->position), diag_position(a->position),
                        "the GNU attribute `noreturn` on a function whose name holds a character outside ASCII: "
                        "Clang keeps the attribute in the function's type, GCC and cerastes do not (record 0011)");
                }
                // an operator (a lambda's among them), a conversion or a literal operator is named without its name
                if (!at.file.empty() &&
                    (r->special_kind == sfk_operator || r->special_kind == sfk_conversion ||
                     r->special_kind == sfk_udl_operator) &&
                    facts.reported.insert({at.file, at.line}).second)
                {
                    add_at_line(
                        out, order_at(records, a->position), diag_position(a->position),
                        "the GNU attribute `noreturn` on an operator, which is named without its name: Clang keeps the "
                        "attribute in the function's type, GCC and cerastes do not (record 0011)");
                }
            }
        }
    }
    // an instance of a marked template
    auto is_marked = [&](a_routine_ptr r)
    {
        if (r == nullptr)
        {
            return false;
        }
        if (marked.count(r) != 0U)
        {
            return true;
        }
        const a_template_ptr t {r->assoc_template};
        return t != nullptr && (t->kind == templk_function || t->kind == templk_member_function) &&
               marked.count(t->prototype_instantiation.routine) != 0U;
    };
    for (a_routine_ptr r : marked)
    {
        const std::string name {entity_name(r->source_corresp)};
        if (!name.empty() && r->special_kind != sfk_operator && r->special_kind != sfk_conversion &&
            r->special_kind != sfk_udl_operator)
        {
            facts.names.insert(name);
        }
    }
    if (marked.empty())
    {
        return;
    }
    // a mention of a marked function that is no call of it
    auto mention = [&](a_routine_ptr r, const a_source_position& p)
    {
        const ProgramPlace at {program_place(p)};
        if (!at.file.empty() && facts.reported.insert({at.file, at.line}).second)
        {
            add_at_line(
                out, order_at(records, p), diag_position(p),
                "`" + entity_name(r->source_corresp) +
                    "`, a function with the GNU attribute `noreturn`, named other than in a direct call: Clang keeps the "
                    "attribute in the function's type, GCC and cerastes do not (record 0011)");
        }
    };
    const WalkedEntries walked {walk_everything()};
    std::set<an_expr_node_ptr> callees;
    for (an_expr_node_ptr n : walked.nodes)
    {
        if (an_expr_node_ptr f {callee_of(n)})
        {
            callees.insert(f);
        }
    }
    auto routine_reference = [&](a_routine_ptr r, const a_source_position& p, bool callee)
    {
        if (!callee && is_marked(r))
        {
            mention(r, p);
        }
    };
    for (an_expr_node_ptr n : walked.nodes)
    {
        if (n->kind == enk_routine)
        {
            routine_reference(n->variant.routine.ptr, n->position, callees.count(n) != 0U);
        }
        else if (n->kind == enk_constant && n->variant.constant.ptr != nullptr)
        {
            const a_constant_ptr c {n->variant.constant.ptr};
            if (c->kind == ck_address && c->variant.address.kind == abk_routine)
            {
                routine_reference(c->variant.address.variant.routine, n->position, false);
            }
        }
    }
}

} // namespace

void collect_late_errors(VerifyOutput& out)
{
    const std::vector<FileRecord> records {file_records()};
    std::vector<Late> late;
    reads_of_names(records, late, out);
    include_next_of_the_program(records, late);
    other_exception_specifications(records, late);
    noreturn_functions(records, late, out.noreturn);
    std::stable_sort(late.begin(), late.end(),
                     [](const Late& a, const Late& b)
                     {
                         return a.order < b.order;
                     });
    for (Late& l : late)
    {
        out.late_errors.push_back(std::move(l.error));
    }
}

} // namespace cerastes
