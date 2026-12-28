// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The reader of pp_events.h.
//
// The interface is the fork's (third_party/edg/src/macro.h, EDG_PREPROCESSING_EVENTS): `request_preprocessing_events`,
// `first_preprocessing_event`, `a_preprocessing_event` (kind, position, the chain `invocations`, outermost first, and for an
// attribute its family, namespace and name) and `a_preprocessing_macro_invocation` (macro_name, position: where it was invoked;
// definition_position: null for a macro of the command line or of the front end).  A source position (basics.h) holds two places:
// `seq`/`column` (in the file, the outermost invocation's for text of a macro) and `orig_seq`/`orig_column` (where the token was
// written; 0 for text of a predefined or command-line macro, and it equals `seq` outside every macro).
#include "pp_events.h"

#include <cstddef>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "accepted_attributes.h"
#include "diagnostics.h"
#include "edg_il.h"
#include "il_query.h"
#include "pp_reasons.h"
#include "render.h"
#include "verify_config.h"

#include "attribute.h"
#include "macro.h"

#if !defined(EDG_PREPROCESSING_EVENTS) || EDG_PREPROCESSING_EVENTS < 2
#error "cerastes reads the front end's preprocessing events, version 2 (EDG_PREPROCESSING_EVENTS, the fork's macro.h)"
#endif

namespace cerastes {

namespace {

// What the file of a sequence number is.  `platform`: a system file that is neither <cerastes.h> nor vlibc's.  `verified` is also
// the answer for a file that cannot be placed (il_query.h, fail closed), and `none` for no position.
enum class FileClass
{
    none,
    platform,
    cerastes_header,
    vlibc,
    verified
};

// Whether the record is <cerastes.h>'s; one answer per record (every position of a system header asks).
bool is_cerastes_header(a_source_file_ptr f)
{
    if (f == nullptr || f->full_name == nullptr)
    {
        return false;
    }
    static std::map<a_source_file_ptr, bool> cache;
    auto it {cache.find(f)};
    if (it == cache.end())
    {
        it = cache.emplace(f, canonical_path(f->full_name) == verify_config().cerastes_header).first;
    }
    return it->second;
}

FileClass file_class(a_seq_number seq)
{
    if (seq == 0U)
    {
        return FileClass::none;
    }
    if (seq_in_verified_file(seq))
    {
        return seq_in_library_file(seq) || seq_in_vlibc_source_file(seq) ? FileClass::vlibc : FileClass::verified;
    }
    return is_cerastes_header(physical_file(seq)) ? FileClass::cerastes_header : FileClass::platform;
}

const char* file_class_name(FileClass c)
{
    switch (c)
    {
        case FileClass::none:
            return "no position";
        case FileClass::platform:
            return "system";
        case FileClass::cerastes_header:
            return "<cerastes.h>";
        case FileClass::vlibc:
            return "vlibc";
        case FileClass::verified:
            return "verified file";
    }
    return "?";
}

// Every position that `p` carries lies in a system file that is neither <cerastes.h> nor vlibc's.  Asked positively: a null
// position or one that cannot be classed is not.
bool platform_position(const a_source_position& p)
{
    return file_class(p.seq) == FileClass::platform && file_class(p.orig_seq) == FileClass::platform;
}

// The class of a macro by where it is defined; a null definition position is a macro of the command line or of the front end.
std::string macro_class(const a_preprocessing_macro_invocation& m)
{
    if (m.definition_position.seq == 0U)
    {
        return "command line or predefined";
    }
    return file_class(m.definition_position.seq) == FileClass::platform
               ? "system file"
               : file_class_name(file_class(m.definition_position.seq));
}

// The operator stands outside every macro.  An empty chain says so, but since version 2 of the events (record 0084, E) the
// chain of a pragma operator also holds the macros of its operand, so that a chain that is not empty no longer says that a
// macro holds the operator.  Its two places do: for text of a macro `seq`/`column` are the outermost invocation's and
// `orig_seq`/`orig_column` those of the token in the macro's own text, and outside every macro the two are equal.  A
// `__COUNTER__` event has no operand: its chain means what it did.
bool outside_every_macro(const a_preprocessing_event& e)
{
    return e.n_invocations == 0U || (e.kind != ppek_counter_expansion && e.position.seq == e.position.orig_seq &&
                                     e.position.column == e.position.orig_column);
}

// How many invocations of the chain say where the operator stands: outside every macro none does.
std::size_t holding_invocations(const a_preprocessing_event& e)
{
    return outside_every_macro(e) ? 0U : e.n_invocations;
}

// Whether the event is a pragma operator's, which has the positions of its operand's tokens (macro.h, a_preprocessing_event)
bool has_operand(const a_preprocessing_event& e)
{
    return e.kind == ppek_pragma_operator || e.kind == ppek_microsoft_pragma_operator;
}

// Record 0084 C5: the "(", the operand's first and last token and the ")" of a pragma operator, and the places where those tokens
// were written, lie in system files.  A null position (a token that the front end did not scan, or one that it made out of a macro
// of the command line or of its own) does not.
bool platform_operand(const a_preprocessing_event& e)
{
    return !has_operand(e) || (platform_position(e.lparen_position) && platform_position(e.operand_position) &&
                               platform_position(e.operand_end_position) && platform_position(e.rparen_position));
}

// Record 0074, item 18, the amendment's rule 2: an event that the program's text had no part in.  An operator that stands
// outside every macro is refused in a system file too, whatever made its operand: the program can supply the operand
// without a macro (a header that ends in a bare `_Pragma` takes the program's own `("...")` behind the `#include`), no scan
// reads a system header, and a whole operator there as a header's last text binds to the program's loop (record 0017 item
// 4).  Record 0084 C5: since version 2 of the events the chain also holds the macros of the operand, and the operator's place
// says nothing of where the operand came from, so that the operand's positions are asked too (`platform_operand`): a system
// macro that ends in the operator, or a `_Pragma (` that such a macro leaves open, takes the program's operand.  What the
// event does not show is a header that ends inside a macro's argument, which the program goes on with (an invocation has only
// its name's position): the driver's check of the annotated reading closes that and the other split forms (two_readings.h,
// split_pragma_operator).  That check also closes the one form that this gate accepts alone beside these: `_Pragma(`, the
// string and `)` from three system headers in turn.  A `__pragma` operator is refused: its operand's middle tokens have no position.  A whole operator
// inside a system macro as a header's last text (`DO(GCC ivdep)`) stays accepted (record 0017 item 4; the rule is owed to M8).
bool accepted_pp_event(const a_preprocessing_event& e)
{
    if (e.kind == ppek_microsoft_pragma_operator || outside_every_macro(e) || !platform_position(e.position) ||
        !platform_operand(e))
    {
        return false;
    }
    for (std::size_t i {0U}; i < e.n_invocations; ++i)
    {
        const a_preprocessing_macro_invocation& m {e.invocations[i]};
        if (!platform_position(m.position) || !platform_position(m.definition_position))
        {
            return false;
        }
    }
    return true;
}

// Record 0084 C5: the operator is a system header's, the macros of the chain are all defined in system files, and a token of
// the operand is written in a file of the program: the program writes the operand, in whole or in part.  Only the written places
// are asked (`orig_seq`): the other places of a system macro's operand are the program's where the program invokes the macro.
bool operand_from_program(const a_preprocessing_event& e)
{
    const auto written_by_program = [](const a_source_position& p)
    {
        return file_class(p.orig_seq) == FileClass::verified;
    };
    if (!has_operand(e) || outside_every_macro(e) || file_class(e.position.orig_seq) != FileClass::platform ||
        !(written_by_program(e.lparen_position) || written_by_program(e.operand_position) ||
          written_by_program(e.operand_end_position) || written_by_program(e.rparen_position)))
    {
        return false;
    }
    for (std::size_t i {0U}; i < e.n_invocations; ++i)
    {
        if (!platform_position(e.invocations[i].definition_position))
        {
            return false;
        }
    }
    return true;
}

// The message's text for such an operator (the other two are pp_reasons.h's)
const char* const kStateChangeSystemOperator {
    "takes its operand, in whole or in part, from the program while its operator is a system header's, so another compiler may "
    "run a pragma that no check of cerastes has seen: it is not allowed in a program cerastes verifies"};

bool inside_annotation(const a_preprocessing_event& e)
{
    for (std::size_t i {0U}; i < holding_invocations(e); ++i)
    {
        if (file_class(e.invocations[i].definition_position.seq) == FileClass::cerastes_header)
        {
            return true;
        }
    }
    return false;
}

std::string operator_name(const a_preprocessing_event& e)
{
    switch (e.kind)
    {
        case ppek_counter_expansion:
            return "__COUNTER__";
        case ppek_pragma_operator:
            return "_Pragma";
        case ppek_microsoft_pragma_operator:
            return "__pragma";
        case ppek_unregistered_attribute:
            break;
    }
    internal_error("cerastes: an event that is not an operator was read as one");
}

// The subject of the message of `preprocessor_state_change`.
std::string event_subject(const a_preprocessing_event& e)
{
    const std::string op {"\"" + operator_name(e) + "\""};
    if (inside_annotation(e))
    {
        return op + " inside an annotation";
    }
    if (outside_every_macro(e) && platform_position(e.position))
    {
        return op + " outside every macro in a system header";
    }
    for (std::size_t i {0U}; i < holding_invocations(e); ++i)
    {
        const std::string name {e.invocations[i].macro_name};
        if (name != operator_name(e))
        {
            return "the macro \"" + name + "\" (its expansion uses " + operator_name(e) + ")";
        }
    }
    return op;
}

using WholePosition = std::tuple<a_seq_number, unsigned long, a_seq_number, unsigned long>;

WholePosition whole(const a_source_position& p)
{
    return {p.seq, static_cast<unsigned long>(p.column), p.orig_seq, static_cast<unsigned long>(p.orig_column)};
}

// The records of the include tree from a root down to `want`; false when `want` is not below `node`.
bool include_path(a_source_file_ptr node, a_source_file_ptr want, std::vector<a_source_file_ptr>& path)
{
    path.push_back(node);
    if (node == want)
    {
        return true;
    }
    for (a_source_file_ptr c {node->first_child_file}; c != nullptr; c = c->next)
    {
        if (include_path(c, want, path))
        {
            return true;
        }
    }
    path.pop_back();
    return false;
}

// Where to report a refused event of which no position lies in a verified file: the `#include` of a verified file that reaches
// the file of `seq` (the line before the first line of the record that it includes); seq 0 when there is none.
a_seq_number include_line_reaching(a_seq_number seq)
{
    const a_source_file_ptr want {physical_file(seq)};
    if (want == nullptr)
    {
        return 0U;
    }
    for (a_source_file_ptr r {il_header.primary_source_file}; r != nullptr; r = r->next)
    {
        std::vector<a_source_file_ptr> path;
        if (!include_path(r, want, path))
        {
            continue;
        }
        for (std::size_t i {path.size() - 1U}; i > 0U; --i)
        {
            if (path[i]->first_seq_number > 1U && seq_in_verified_file(path[i]->first_seq_number - 1U))
            {
                return path[i]->first_seq_number - 1U;
            }
        }
    }
    return 0U;
}

// Reports `d` once at the outermost position of the event that lies in a verified file, else at the `#include` that reaches it,
// else without a position.  `candidates` are outermost first.
void report_event(Diag d, const std::vector<std::pair<a_seq_number, a_column_number>>& candidates,
                  const std::vector<std::string>& args)
{
    for (const auto& [seq, column] : candidates)
    {
        if (seq != 0U && seq_in_verified_file(seq))
        {
            // `orig_seq` stays 0, so the report stands at `seq` itself (diagnostics.cpp, diag_position)
            a_source_position at {};
            at.seq = seq;
            at.column = column;
            report(d, at, args);
            return;
        }
    }
    for (const auto& [seq, column] : candidates)
    {
        const a_seq_number line {seq != 0U ? include_line_reaching(seq) : 0U};
        if (line != 0U)
        {
            a_source_position at {};
            at.seq = line;
            at.column = 1;
            report(d, at, args);
            return;
        }
    }
    report_at(d, DiagPos(), args);
}

void report_pp_event(const a_preprocessing_event& e)
{
    std::vector<std::pair<a_seq_number, a_column_number>> candidates;
    candidates.emplace_back(e.position.seq, e.position.column);
    for (std::size_t i {0U}; i < holding_invocations(e); ++i)
    {
        const a_source_position& p {e.invocations[i].position};
        candidates.emplace_back(p.seq, p.column);
        candidates.emplace_back(p.orig_seq, p.orig_column);
    }
    candidates.emplace_back(e.position.orig_seq, e.position.orig_column);
    for (std::size_t i {0U}; i < holding_invocations(e); ++i)
    {
        const a_source_position& p {e.invocations[i].definition_position};
        candidates.emplace_back(p.seq, p.column);
    }
    // Record 0084 C5: the operand's tokens, behind every other candidate, so that they move no report that has a place in the
    // program: they count where an operator of a system header's macro takes its operand from the program.  Not for an operator
    // outside every macro, whose report stands at the `#include` with the words about its operand.
    if (has_operand(e) && !outside_every_macro(e))
    {
        for (const a_source_position* p :
             {&e.lparen_position, &e.operand_position, &e.operand_end_position, &e.rparen_position})
        {
            candidates.emplace_back(p->seq, p->column);
            candidates.emplace_back(p->orig_seq, p->orig_column);
        }
    }
    // An operator that a system header writes outside every macro is refused for its operand, which the event does not hold.
    const bool operand {outside_every_macro(e) && platform_position(e.position) && e.kind != ppek_counter_expansion &&
                        !inside_annotation(e)};
    const char* const expansion {operand_from_program(e) ? kStateChangeSystemOperator : kStateChangeExpansion};
    report_event(Diag::preprocessor_state_change, candidates,
                 {event_subject(e), operand ? kStateChangeOperand : expansion});
}

// ---- attributes (record 0011, the amendment) --------------------------------------------------------------------------

std::string attribute_namespace_of(const a_preprocessing_event& e)
{
    return e.attribute_namespace != nullptr ? e.attribute_namespace : "";
}

// (a): the name is on the list of allowed names, without a namespace or in `gnu`.
bool allowed_by_name(const a_preprocessing_event& e)
{
    const std::string ns {attribute_namespace_of(e)};
    return e.attribute_name != nullptr && (ns.empty() || ns == "gnu") && allowed_attribute_name(e.attribute_name);
}

// The position is known to lie in a system file (both places it carries), so the attribute is the platform's.
bool system_attribute(const a_preprocessing_event& e)
{
    return seq_is_in_system_file(e.position.seq) && seq_is_in_system_file(e.position.orig_seq);
}

bool accepted_by_entry(const a_preprocessing_event& e)
{
    if (e.attribute_name == nullptr || e.position.seq == 0U)
    {
        return false;
    }
    const std::string ns {attribute_namespace_of(e)};
    for (const AcceptedAttribute& a : accepted_attributes())
    {
        if (a.pos.seq != 0U && a.family == e.attribute_family && a.namespace_name == ns && a.name == e.attribute_name &&
            whole(a.pos) == whole(e.position))
        {
            return true;
        }
    }
    return false;
}

// Whether the front end knows the attribute (only the tag of the refusal depends on it).  It looks `[[gnu::x]]` (and, in
// Clang mode, `[[clang::x]]`) up as `__attribute__((x))` (attribute.c, get_attr_descr_for_attribute), which
// attribute_is_supported does not repeat: asked in the standard family, it knows no `gnu::` attribute.
bool known_to_front_end(const a_preprocessing_event& e)
{
    if (e.attribute_family != af_std && e.attribute_family != af_gnu && e.attribute_family != af_ms_declspec)
    {
        return true; // `alignas`
    }
    if (e.attribute_name == nullptr)
    {
        return false;
    }
    const std::string ns {attribute_namespace_of(e)};
    const bool std_syntax {e.attribute_family == af_std && !ms_extensions};
    const bool as_gnu {std_syntax && gnu_mode && gnu_version >= 40800 && (ns == "gnu" || ns == "__gnu__")};
    const bool as_clang {std_syntax && clang_mode && (ns == "clang" || ns == "_Clang")};
    if (attribute_is_supported(e.attribute_name, e.attribute_namespace,
                               as_gnu || as_clang ? af_gnu : e.attribute_family) != FALSE)
    {
        return true;
    }
    // from Clang 21 on the front end also reads a GNU attribute's name in the `clang` namespace
    // (attribute.c, attribute_namespace_satisfied)
    return as_clang && clang_version >= 210000 && attribute_is_supported(e.attribute_name, nullptr, af_gnu) != FALSE;
}

void report_attribute_event(const a_preprocessing_event& e)
{
    std::string text {"\"[["};
    if (e.attribute_namespace != nullptr)
    {
        text += e.attribute_namespace;
        text += "::";
    }
    text += e.attribute_name != nullptr ? e.attribute_name : "<unnamed>";
    text += "]]\" (an attribute that the front end drops here, or that cerastes does not read)";
    report_event(known_to_front_end(e) ? Diag::unsupported_attribute : Diag::unrecognized_attribute,
                 {{e.position.seq, e.position.column}, {e.position.orig_seq, e.position.orig_column}}, {text});
}

// ---- the list ---------------------------------------------------------------------------------------------------------

std::vector<a_preprocessing_event_ptr> g_events;
bool g_read {false};

// ---- the self-test hook `list_events` (record 0011 item 13) ------------------------------------------------------------

std::string place(a_seq_number seq, a_column_number column)
{
    if (seq == 0U)
    {
        return "none";
    }
    a_source_file_ptr f {nullptr};
    a_line_number line {0U};
    a_boolean at_end {FALSE};
    conv_seq_to_physical_file_and_line(seq, &f, &line, &at_end);
    return std::string(f != nullptr && f->file_name != nullptr ? f->file_name : "?") + ":" + std::to_string(line) +
           ":" + std::to_string(column) + " [" + file_class_name(file_class(seq)) + "]";
}

std::string both_places(const a_source_position& p)
{
    return place(p.seq, p.column) + ", written at " + place(p.orig_seq, p.orig_column);
}

// One line for each event and each member of its chain, in the order the front end recorded them.
void list_events()
{
    FILE* out {f_error != nullptr ? f_error : stderr};
    std::size_t number {0U};
    for (a_preprocessing_event_ptr e : g_events)
    {
        ++number;
        if (e->kind == ppek_unregistered_attribute)
        {
            const char* verdict {system_attribute(*e) ? "system file"
                                 : allowed_by_name(*e)
                                     ? "allowed by name"
                                     : "judged: needs an entry the encoder accepts, and no second event"};
            std::fprintf(out, "cerastes-event %zu: attribute family %d, \"%s%s%s\" at %s: %s\n", number,
                         static_cast<int>(e->attribute_family),
                         e->attribute_namespace != nullptr ? e->attribute_namespace : "",
                         e->attribute_namespace != nullptr ? "::" : "",
                         e->attribute_name != nullptr ? e->attribute_name : "<unnamed>",
                         both_places(e->position).c_str(), verdict);
            continue;
        }
        std::fprintf(out, "cerastes-event %zu: %s at %s: %s\n", number, operator_name(*e).c_str(),
                     both_places(e->position).c_str(),
                     accepted_pp_event(*e)   ? "accepted"
                     : inside_annotation(*e) ? "refused inside an annotation"
                                             : "refused as the program's own");
        for (std::size_t i {0U}; i < e->n_invocations; ++i)
        {
            const a_preprocessing_macro_invocation& m {e->invocations[i]};
            std::fprintf(out, "cerastes-event %zu: chain %zu: \"%s\" invoked at %s, defined at %s [a macro of: %s]\n",
                         number, i + 1U, m.macro_name, both_places(m.position).c_str(),
                         both_places(m.definition_position).c_str(), macro_class(m).c_str());
        }
    }
    std::fflush(out);
}

void require_read()
{
    if (!g_read)
    {
        internal_error("cerastes: the preprocessing events were judged without being read");
    }
}

} // namespace

void request_front_end_events()
{
    request_preprocessing_events();
}

void read_front_end_events()
{
    g_events.clear();
    for (a_preprocessing_event_ptr e {first_preprocessing_event()}; e != nullptr; e = e->next)
    {
        g_events.push_back(e);
    }
    // The self-test hook `unknown_event`: one event of a kind that this reader does not know, as a later merge could add.
    static a_preprocessing_event unknown {};
    if (verify_config().hook == "unknown_event")
    {
        unknown.kind = static_cast<a_preprocessing_event_kind>(99);
        g_events.push_back(&unknown);
    }
    // The self-test hooks of the last gate, which the scan reports ahead of on every program of the user's that reaches it:
    // until the gate runs, no report with one of the scan's two tags is recorded (report_evaluated_otherwise's
    // `preprocessor_scan_incomplete` included).  `refuse_pp_events` also judges every operator event as the program's own
    // (a system file's too) and adds one that has no position.
    if (verify_config().hook == "drop_pp_scan" || verify_config().hook == "refuse_pp_events")
    {
        drop_scan_reports(true);
    }
    static a_preprocessing_event unplaced {};
    if (verify_config().hook == "refuse_pp_events")
    {
        unplaced.kind = ppek_counter_expansion;
        g_events.push_back(&unplaced);
    }
    for (a_preprocessing_event_ptr e : g_events)
    {
        switch (e->kind)
        {
            case ppek_counter_expansion:
            case ppek_pragma_operator:
            case ppek_microsoft_pragma_operator:
            case ppek_unregistered_attribute:
                continue;
        }
        const std::string message {
            "cerastes: the front end recorded a preprocessing event of a kind that cerastes does not know: " +
            std::to_string(static_cast<int>(e->kind))};
        internal_error(message.c_str());
    }
    if (verify_config().hook == "list_events")
    {
        list_events();
    }
    g_read = true;
}

bool report_preprocessing_events()
{
    require_read();
    drop_scan_reports(false); // the gate's own report has one of the two tags
    const bool refuse_all {verify_config().hook == "refuse_pp_events"};
    if (reported_count() != 0U)
    {
        return false;
    }
    std::set<WholePosition> seen;
    for (a_preprocessing_event_ptr e : g_events)
    {
        if (e->kind == ppek_unregistered_attribute || (!refuse_all && accepted_pp_event(*e)) ||
            !seen.insert(whole(e->position)).second)
        {
            continue;
        }
        report_pp_event(*e);
    }
    return reported_count() != 0U;
}

bool report_unaccounted_attributes()
{
    require_read();
    if (reported_count() != 0U)
    {
        return false;
    }
    // (b): no second event of the same name at the same whole position, or the entry of one would answer for the other.
    std::map<std::pair<std::string, WholePosition>, std::size_t> events_at;
    for (a_preprocessing_event_ptr e : g_events)
    {
        if (e->kind == ppek_unregistered_attribute && e->attribute_name != nullptr)
        {
            ++events_at[{e->attribute_name, whole(e->position)}];
        }
    }
    std::set<WholePosition> seen;
    for (a_preprocessing_event_ptr e : g_events)
    {
        if (e->kind != ppek_unregistered_attribute || system_attribute(*e) || allowed_by_name(*e))
        {
            continue;
        }
        if (e->attribute_name != nullptr && events_at[{e->attribute_name, whole(e->position)}] == 1U &&
            accepted_by_entry(*e))
        {
            continue;
        }
        if (seen.insert(whole(e->position)).second)
        {
            report_attribute_event(*e);
        }
    }
    return reported_count() != 0U;
}

} // namespace cerastes
