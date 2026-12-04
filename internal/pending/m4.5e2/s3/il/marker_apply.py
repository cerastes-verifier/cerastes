# The marker experiment (session 3, question 516), reusable: python3 marker_apply.py <copy-of-src-dir>   (the copy holds vir/ and viper/)
# 1. Builder::range_atom and global_atom's array form give every range atom with no offset the constant 7777;
# 2. check.cpp's C0a offset rules, the marker-beside-offset rule and the pure-own-offset rule are switched off;
# 3. the self-test prints one MARK line per lowering case (range atoms, check refused, internal errors and their sites).
import sys
M=sys.argv[1].rstrip('/')+'/'
def sub(path, a, b, n=1):
    s=open(M+path).read()
    assert s.count(a)==n,(path,a[:60],s.count(a))
    open(M+path,'w').write(s.replace(a,b))
sub('vir/vir.cpp',"""    e->amount = amount;
    if (e->c == nullptr && ptr != nullptr && count != nullptr && !ptr->c_text.empty() && !count->c_text.empty())
    {
        e->c_text = std::string(kind == AtomKind::OwnsRange ? "owns_range(" : "reads_range(") + ptr->c_text + ", " +
                    count->c_text + ")";
    }
    return e;""","""    e->amount = amount;
    if (e->c == nullptr && ptr != nullptr && count != nullptr && !ptr->c_text.empty() && !count->c_text.empty())
    {
        e->c_text = std::string(kind == AtomKind::OwnsRange ? "owns_range(" : "reads_range(") + ptr->c_text + ", " +
                    count->c_text + ")";
    }
    if (e->c == nullptr) // MARKER-EXPERIMENT
    {
        Expr* mk {fresh(p_, Expr::Kind::Const, Type::integer(p_.int_type_of(32, true)), e->loc)};
        mk->value = "7777";
        mk->c_text = "7777";
        e->c = mk;
        ++cerastes_marker_count;
    }
    return e;""")
sub('vir/vir.cpp',"""        e->b = n;
        e->c_text = std::string(kind == AtomKind::Owns ? "owns(" : "reads(") + global_addr->global->c_name + ")";
        return e;""","""        e->b = n;
        e->c_text = std::string(kind == AtomKind::Owns ? "owns(" : "reads(") + global_addr->global->c_name + ")";
        {
            Expr* mk {fresh(p_, Expr::Kind::Const, Type::integer(p_.int_type_of(32, true)), e->loc)}; // MARKER-EXPERIMENT
            mk->value = "7777";
            mk->c_text = "7777";
            e->c = mk;
            ++cerastes_marker_count;
        }
        return e;""")
s=open(M+'vir/vir.cpp').read(); i=s.index('namespace cerastes')
open(M+'vir/vir.cpp','w').write(s[:i]+'long cerastes_marker_count {0}; // MARKER-EXPERIMENT\n'+s[i:])
sub('vir/check.cpp',"""        in_count_ = saved_count;
        if (e.c != nullptr)
        {
            // (a range atom outside""","""        in_count_ = saved_count;
        if (false && e.c != nullptr) // MARKER-EXPERIMENT: the offset operand's own rules are off
        {
            // (a range atom outside""")
# (C3 Step B3 removed the marker-beside-offset refusal from check.cpp: nothing to switch off)
sub('vir/check.cpp',"            if (is_range_atom(a.atom) && !range_offset_is_zero(a))","            if (false && is_range_atom(a.atom) && !range_offset_is_zero(a)) // MARKER-EXPERIMENT")
sub('viper/selftest.cpp',"#include <regex>","#include <regex>\n#include <set>\nextern long cerastes_marker_count; // MARKER-EXPERIMENT")
sub('viper/selftest.cpp',"""    Kit k;
    c.build(k);
    std::vector<Diag> diags {check_program(k.prog)};
    if (!diags.empty())
    {
        problem""","""    Kit k;
    cerastes_marker_count = 0; // MARKER-EXPERIMENT
    c.build(k);
    {   // MARKER-EXPERIMENT: one line per case: its range atoms, whether check_program refuses, the lowering's internal errors (raw lowering if refused)
        const long ranges {cerastes_marker_count};
        const std::vector<Diag> dd {check_program(k.prog)};
        Kit k2;
        c.build(k2);
        k2.lower_options.skip_check = !dd.empty();
        const LowerResult lr0 {lower_program(k2.prog, k2.lower_options)};
        std::set<std::string> sites;
        for (const Diag& x : lr0.errors)
        {
            const size_t at {x.reason.find("reached ")};
            sites.insert(at == std::string::npos ? x.reason.substr(0U, 60U) : x.reason.substr(at + 8U, x.reason.find(" (record") - at - 8U));
        }
        std::string sl;
        for (const std::string& t : sites)
        {
            sl += "|" + t;
        }
        std::printf("MARK %s ranges=%ld check_refused=%d errors=%zu%s\\n", c.name.c_str(), ranges, dd.empty() ? 0 : 1, lr0.errors.size(), sl.c_str());
    }
    std::vector<Diag> diags {check_program(k.prog)};
    if (!diags.empty())
    {
        problem""")
