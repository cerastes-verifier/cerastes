#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>
namespace cxx { struct LibrarySwitch { const char* library; const char* name; const char* value; };
const std::vector<LibrarySwitch>& library_switches()
{
    static const std::vector<LibrarySwitch> list {
        {"libstdc++", "_GLIBCXX_USE_CXX11_ABI", "1"},
        {"libstdc++", "_GLIBCXX_DEBUG", nullptr},
        {"libstdc++", "_GLIBCXX_DEBUG_PEDANTIC", nullptr},
        {"libstdc++", "_GLIBCXX_PARALLEL", nullptr},
        {"libc++", "_LIBCPP_ABI_VERSION", "1"},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_UNIQUE_PTR", nullptr},
        {"libc++", "_LIBCPP_ABI_OPTIMIZED_FUNCTION", nullptr},
    };
    return list;
}

}
struct Checks { int bad {0}; void expect(bool ok, const std::string& m) { if (!ok) { ++bad; std::cout << "  RED: " << m << "\n"; } } };
int main(int, char** argv) { Checks c;
    // The list of switches is <cerastes.h>'s (item 6): what its two check macros test.
    {
        std::ifstream in {std::string(argv[1])};
        std::set<std::string> header;
        std::string library;
        for (std::string line; std::getline(in, line);)
        {
            if (line.find("define CERASTES_BUILT_WITH_LIBSTDCXX(") != std::string::npos)
            {
                library = "libstdc++";
            }
            else if (line.find("define CERASTES_BUILT_WITH_LIBCXX(") != std::string::npos)
            {
                library = "libc++";
            }
            if (library.empty())
            {
                continue;
            }
            // `CERASTES_BUILD_VALUE_(<library>, <name>, <value>);` and `CERASTES_BUILD_UNSET_(<library>, <name>);`
            const std::size_t value_at {line.find("CERASTES_BUILD_VALUE_(")};
            if (value_at != std::string::npos || line.find("CERASTES_BUILD_UNSET_(") != std::string::npos)
            {
                std::vector<std::string> words;
                std::istringstream args {line.substr(line.find(',') + 1U, line.rfind(')') - line.find(',') - 1U)};
                for (std::string word; std::getline(args, word, ',');)
                {
                    word.erase(0U, word.find_first_not_of(' '));
                    words.push_back(word);
                }
                if (words.size() == (value_at != std::string::npos ? 2U : 1U))
                {
                    header.insert(library + " " + words.front() + (words.size() == 2U ? "=" + words.back() : ""));
                }
            }
            if (!line.ends_with('\\'))
            {
                library.clear();
            }
        }
        std::set<std::string> table_of_driver;
        for (const cxx::LibrarySwitch& s : cxx::library_switches())
        {
            table_of_driver.insert(std::string(s.library) + " " + s.name +
                                   (s.value == nullptr ? std::string() : std::string("=") + s.value));
        }
        for (const std::string& e : table_of_driver)
        {
            c.expect(header.contains(e), "<cerastes.h> does not test the driver's switch: " + e);
        }
        for (const std::string& e : header)
        {
            c.expect(table_of_driver.contains(e), "the driver does not know the switch of <cerastes.h>: " + e);
        }
    }


std::cout << (c.bad ? "red" : "GREEN") << "\n"; }
