// Reads each file named on the command line with pp_identifiers (C++ rules for .hpp/no extension/c++ dirs, else C) and prints its round 7 hazards.
// usage: scan_hazards <c|cxx> file...   output: file:line:col kind name
#include <fstream>
#include <iostream>
#include <iterator>
#include "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/src/backend/pp_scan.h"
int main(int argc, char** argv)
{
    const bool cxx = std::string(argv[1]) == "cxx";
    for (int k = 2; k < argc; ++k)
    {
        std::ifstream in(argv[k], std::ios::binary);
        std::string t((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::vector<cerastes::PpIdentifier> ids;
        cerastes::PpHazards hz;
        std::string why;
        bool ok = cerastes::pp_identifiers(t, cxx, ids, why, nullptr, nullptr, std::string(), &hz);
        if (!ok)
            std::cout << argv[k] << ": INCOMPLETE " << why << "\n";
        for (auto& h : hz.empty_middle)
            std::cout << argv[k] << ":" << h.line << ":" << h.col << " empty_middle " << h.name << "\n";
        for (auto& h : hz.unterminated)
            std::cout << argv[k] << ":" << h.line << ":" << h.col << " unterminated " << h.name << "\n";
    }
}
