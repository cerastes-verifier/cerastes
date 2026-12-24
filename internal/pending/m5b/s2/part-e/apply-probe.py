#!/usr/bin/env python3
"""PROBE (never committed): M5b session 2, Part E, the rows P, Pc, A and I and the event log.  Run in the lane's root.
CERASTES_PROBE=<rows, comma separated: P,Pc,A,I>   refusals in `cerastes verify` (I: --diag_error=pp_value_wraps)
CERASTES_EVLOG=<dir>                               one file per back-end run: every preprocessing event and IL attribute entry"""
from pathlib import Path

def sub(path, old, new, count=1):
    p = Path(path)
    t = p.read_text()
    assert t.count(old) == count, (path, old, t.count(old))
    p.write_text(t.replace(old, new))

sub("src/backend/diagnostics.def",
    'CERASTES_DIAG(contract_not_after_parameters, error,\n',
    'CERASTES_DIAG(probe_event, error, "PROBE preprocessing event %s")\n'
    'CERASTES_DIAG(probe_attribute, error, "PROBE attribute event %s has no IL entry")\n'
    'CERASTES_DIAG(contract_not_after_parameters, error,\n')

PROBE = r'''#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
#include <unistd.h>

#include "annotation_checks.h"
#include "diagnostics.h"
#include "encode.h"
#include "edg_il.h"
#include "il_query.h"
#include "macro.h"
#include "options.h"
#include "run_state.h"
#include "system_read.h"
#include "verify_config.h"
#include "walker.h"

// PROBE (never committed): M5b session 2, Part E.
namespace {

std::vector<an_attribute_ptr> g_probe_attrs;

void probe_collect(char* p, an_il_entry_kind k)
{
    if (k == iek_attribute)
    {
        g_probe_attrs.push_back(reinterpret_cast<an_attribute_ptr>(p));
    }
}

bool probe_row(const char* row)
{
    const char* e {std::getenv("CERASTES_PROBE")};
    const std::string all {e == nullptr ? "," : "," + std::string(e) + ","};
    return all.find("," + std::string(row) + ",") != std::string::npos;
}

std::string bare(const char* s)
{
    std::string n {s == nullptr ? "" : s};
    if (n.size() > 4U && n.compare(0U, 2U, "__") == 0 && n.compare(n.size() - 2U, 2U, "__") == 0)
    {
        n = n.substr(2U, n.size() - 4U);
    }
    return n;
}

bool probe_allowed(const char* ns, const char* name)
{
    const std::string s {bare(ns)};
    const std::string n {bare(name)};
    return (s.empty() || s == "gnu") &&
           (n == "maybe_unused" || n == "nodiscard" || n == "deprecated" || n == "likely" || n == "unlikely" ||
            n == "unused" || n == "warn_unused_result" || n == "fallthrough");
}

// file, line, sequence number, column, original sequence number and column, the front end's system flag, the class
std::string probe_where(const a_source_position& p)
{
    std::string file {"-"};
    unsigned long line {0U};
    bool system_flag {false};
    const char* cls {"none"};
    if (p.seq != 0U)
    {
        a_const_char* f {nullptr};
        a_const_char* full {nullptr};
        a_line_number l {0U};
        a_boolean at_end {FALSE};
        conv_seq_to_file_and_line(p.seq, &f, &full, &l, &at_end);
        line = l;
        a_source_file_ptr sf {cerastes::physical_file(p.seq)};
        if (sf != nullptr && sf->full_name != nullptr)
        {
            file = sf->full_name;
            system_flag = sf->from_system_include_dir;
        }
        else if (full != nullptr)
        {
            file = full;
        }
        if (cerastes::verify_config().on)
        {
            cls = cerastes::seq_in_library_file(p.seq)     ? "library"
                  : cerastes::in_verified_file(p)          ? "own"
                                                           : "system";
        }
        else
        {
            cls = "walk";
        }
    }
    return file + "\t" + std::to_string(line) + "\t" + std::to_string(p.seq) + "\t" + std::to_string(p.column) + "\t" +
           std::to_string(p.orig_seq) + "\t" + std::to_string(p.orig_column) + "\t" + (system_flag ? "1" : "0") + "\t" +
           cls;
}

void probe_events()
{
    const char* log_dir {std::getenv("CERASTES_EVLOG")};
    const bool refuse {cerastes::verify_config().on && (probe_row("P") || probe_row("Pc") || probe_row("A"))};
    if (log_dir == nullptr && !refuse)
    {
        return;
    }
    g_probe_attrs.clear();
    walk_file_scope_il(probe_collect, nullptr, nullptr, nullptr, nullptr, /*clear_fe_pointers=*/FALSE);
    for (a_memory_region_number region {FILE_SCOPE_REGION_NUMBER + 1}; region <= highest_used_region_number; ++region)
    {
        if (mem_region_table[region] != nullptr)
        {
            walk_routine_scope_il(region, probe_collect, nullptr, nullptr, nullptr, nullptr,
                                  /*clear_fe_pointers=*/FALSE);
        }
    }
    // the whole position (in a macro's argument (seq, column) is the invocation's, shared by every attribute in it) and the name
    using Place = std::tuple<unsigned long, unsigned long, unsigned long, unsigned long, std::string>;
    std::set<Place> entry_positions;
    for (an_attribute_ptr a : g_probe_attrs)
    {
        entry_positions.insert({a->position.seq, a->position.column, a->position.orig_seq, a->position.orig_column,
                                bare(a->name)});
    }
    std::FILE* log {nullptr};
    if (log_dir != nullptr)
    {
        std::string path {std::string(log_dir) + "/ev-XXXXXX"};
        const int fd {::mkstemp(path.data())};
        log = fd < 0 ? nullptr : ::fdopen(fd, "w");
        if (log == nullptr)
        {
            std::fprintf(stderr, "PROBE cannot write the event log\n");
            std::exit(3);
        }
        a_source_file_ptr primary {il_header.primary_source_file};
        std::fprintf(log, "F\t%s\t%s\n",
                     primary == nullptr || primary->full_name == nullptr ? "-" : primary->full_name,
                     cerastes::verify_config().on ? "verify" : "walk");
        for (an_attribute_ptr a : g_probe_attrs)
        {
            std::fprintf(log, "A\t%d\t%s\t%s\t%d\t%s\n", static_cast<int>(a->family),
                         a->namespace_name == nullptr ? "" : a->namespace_name, a->name == nullptr ? "" : a->name,
                         static_cast<int>(a->kind), probe_where(a->position).c_str());
        }
    }
    for (a_preprocessing_event_ptr ev {first_preprocessing_event()}; ev != nullptr; ev = ev->next)
    {
        std::string chain;
        bool from_header {false};
        std::string defs;
        for (sizeof_t i {0U}; i < ev->n_invocations; ++i)
        {
            const a_preprocessing_macro_invocation& m {ev->invocations[i]};
            std::string def_file {"-"};
            if (m.definition_position.seq != 0U)
            {
                a_source_file_ptr sf {cerastes::physical_file(m.definition_position.seq)};
                if (sf != nullptr && sf->full_name != nullptr)
                {
                    def_file = sf->full_name;
                }
            }
            const std::string tail {"/include/cerastes.h"};
            if (def_file.size() >= tail.size() &&
                def_file.compare(def_file.size() - tail.size(), tail.size(), tail) == 0)
            {
                from_header = true;
            }
            chain += std::string(i == 0U ? "" : " > ") + m.macro_name;
            defs += std::string(i == 0U ? "" : "|") + m.macro_name + "=" + def_file;
        }
        const bool attribute {ev->kind == ppek_unregistered_attribute};
        const bool in_own {cerastes::verify_config().on && ev->position.seq != 0U &&
                           cerastes::in_verified_file(ev->position) &&
                           !cerastes::seq_in_library_file(ev->position.seq)};
        const bool has_entry {attribute && entry_positions.count({ev->position.seq, ev->position.column,
                                                                  ev->position.orig_seq, ev->position.orig_column,
                                                                  bare(ev->attribute_name)}) != 0U};
        if (log != nullptr)
        {
            std::fprintf(log, "E\t%d\t%d\t%s\t%s\t%s\t%d\t%d\t%s\t%s\n", static_cast<int>(ev->kind),
                         attribute ? static_cast<int>(ev->attribute_family) : -1,
                         attribute && ev->attribute_namespace != nullptr ? ev->attribute_namespace : "",
                         attribute && ev->attribute_name != nullptr ? ev->attribute_name : "",
                         probe_where(ev->position).c_str(), has_entry ? 1 : 0, from_header ? 1 : 0,
                         chain.empty() ? "-" : chain.c_str(), defs.empty() ? "-" : defs.c_str());
        }
        if (!refuse)
        {
            continue;
        }
        if (!attribute)
        {
            if (probe_row("P") || (probe_row("Pc") && from_header))
            {
                cerastes::report(cerastes::Diag::probe_event, ev->position,
                                 {"kind " + std::to_string(static_cast<int>(ev->kind)) + ", chain " +
                                  (chain.empty() ? "(none)" : chain)});
            }
        }
        else if (probe_row("A") && in_own && !has_entry &&
                 !probe_allowed(ev->attribute_namespace, ev->attribute_name))
        {
            const std::string ns {ev->attribute_namespace == nullptr ? "" : std::string(ev->attribute_namespace) + "::"};
            cerastes::report(cerastes::Diag::probe_attribute, ev->position,
                             {ns + (ev->attribute_name == nullptr ? "?" : ev->attribute_name)});
        }
    }
    if (log != nullptr)
    {
        std::fclose(log);
    }
}

} // namespace

void back_end(void)
'''
p = Path("src/backend/back_end.cpp")
t = p.read_text()
start = t.index("#include <cstdio>")
end = t.index("void back_end(void)\n")
p.write_text(t[:start] + PROBE.replace("void back_end(void)\n", "") + t[end:])
sub("src/backend/back_end.cpp", "    cerastes::check_annotations();\n",
    "    probe_events();\n    cerastes::check_annotations();\n")

sub("src/driver/verify_main.cpp", "extern int edg_main(int argc, char** argv);\n",
    "extern int edg_main(int argc, char** argv);\nextern void request_preprocessing_events(void);\n")
sub("src/driver/verify_main.cpp", '    edg.push_back("--diag_error=161,1675");\n',
    '    edg.push_back("--diag_error=161,1675");\n'
    '    // PROBE (never committed): row I.\n'
    '    if (const char* e {std::getenv("CERASTES_PROBE")};\n'
    '        e != nullptr && ("," + std::string(e) + ",").find(",I,") != std::string::npos)\n'
    '    {\n'
    '        edg.push_back("--diag_error=pp_value_wraps");\n'
    '    }\n')
sub("src/driver/verify_main.cpp", "    cerastes::install_diag_pragma_recorder();\n",
    "    cerastes::install_diag_pragma_recorder();\n"
    "    // PROBE (never committed): the events are asked for only for a row that reads them, or for the log.\n"
    '    if (std::getenv("CERASTES_PROBE") != nullptr || std::getenv("CERASTES_EVLOG") != nullptr)\n'
    "    {\n"
    "        request_preprocessing_events();\n"
    "    }\n")
sub("src/driver/main.cpp", "extern int edg_main(int argc, char** argv);\n",
    "extern int edg_main(int argc, char** argv);\nextern void request_preprocessing_events(void);\n")
sub("src/driver/main.cpp", "    std::atexit(cerastes::guard_back_end_ran);\n",
    "    std::atexit(cerastes::guard_back_end_ran);\n"
    "    // PROBE (never committed)\n"
    '    if (std::getenv("CERASTES_EVLOG") != nullptr)\n'
    "    {\n"
    "        request_preprocessing_events();\n"
    "    }\n")
sub("src/driver/main.cpp", "#include <string_view>\n", "#include <cstdlib>\n#include <string_view>\n")
print("applied")
