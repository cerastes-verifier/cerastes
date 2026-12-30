// reads lines "expect<TAB>text": expect R (refused) or A (accepted)
#include "two_readings.h"
#include "verify_config.h"
#include <iostream>
#include <string>
using namespace cerastes;
int main()
{
    using namespace written_name;
    constexpr unsigned tmpl {kTypeTemplate | kOtherEntity | kStdTemplate};
    constexpr unsigned cls {kAcceptedType | kOtherEntity};
    const BracedNames names {{"std", kNamespace | kLibraryNamespace}, {"app", kNamespace | kProgramNamespace}, {"vec", tmpl}, {"pair", tmpl},
        {"Node", cls}, {"loc", cls | kProgramLocal}, {"tr", cls | kInstanceName}, {"P", kTypeTemplate | kOtherEntity}, {"Shape", cls}, {"Hold", cls}, {"circle", cls | kScopedEnumerator}, {"both", cls | kScopedEnumerator | kProgramValue}, {"libe", cls | kLibraryMember}};
    std::string l; int bad {0};
    while (std::getline(std::cin, l))
    {
        if (l.size() < 3 || l[1] != '\t') continue;
        const std::string x {l.substr(2)};
        const auto d {written_list_findings("# 1 \"p.cpp\"\n" + x + "\n", names, [](const std::string&) { return false; }, [](const std::string&) { return false; })};
        const char got {d.empty() ? 'A' : 'R'};
        std::cout << (got == l[0] ? "  " : "!!") << " want " << l[0] << " got " << got << "  " << x << (d.empty() ? "" : "   [" + d.front().what.substr(0, 0) + "]") << "\n";
        bad += got != l[0];
    }
    std::cout << bad << " differ\n";
}
