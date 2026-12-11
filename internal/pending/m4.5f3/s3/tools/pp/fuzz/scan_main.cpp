#include <fstream>
#include <iostream>
#include <iterator>
#include "../../../../../src/backend/pp_scan.h"
int main(int argc, char** argv)
{
    std::ifstream in(argv[2], std::ios::binary);
    std::string t((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::vector<cerastes::PpIdentifier> ids;
    std::string why;
    bool ok = cerastes::pp_identifiers(t, std::string(argv[1]) == "cxx", ids, why);
    int n = 0; bool piece1 = false, piece2 = false;
    for (auto& i : ids) { if (i.name == "__COUNTER__") ++n; if (i.name == "__COUN") { piece1 = true; } if (i.name == "TER__") { piece2 = true; } if (argc > 3) std::cout << i.line << ":" << i.col << " " << i.name << "\n"; }
    std::cout << (ok ? n + (piece1 && piece2 ? 100 : 0) : 100) << "\n";
}
