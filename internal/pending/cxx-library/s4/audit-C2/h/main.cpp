// judges answers by the snapshot's choose_by_compiler: argv = file with lines "tag<TAB>out<TAB>err<TAB>named"
#include "cxx_library.h"
#include "tool_paths.h"
#include <climits>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
namespace cerastes { std::string canonical_path(const std::string& p){ if(p.empty()) return ""; char b[PATH_MAX]; return ::realpath(p.c_str(),b)?b:""; } }
static std::string slurp(const std::string& f){ std::ifstream i(f,std::ios::binary); return {std::istreambuf_iterator<char>(i),{}}; }
static std::vector<std::string> sp(const std::string& s,char c){ std::vector<std::string> o; std::string w; for(char k: s){ if(k==c){o.push_back(w);w.clear();} else w+=k;} o.push_back(w); return o; }
int main(int,char** v){ std::ifstream l(v[1]); std::string s; while(std::getline(l,s)){ auto f=sp(s,'\t'); cerastes::cxx::CompilerAnswer a; a.started=true; a.out=slurp(f[1]); a.err=slurp(f[2]);
 auto c=cerastes::cxx::choose_by_compiler("cc",a,f[3],cerastes::cxx::libraries(),sp(CERASTES_TOOL_C_SYS_INCLUDES,':'));
 std::cout<<f[0]<<"\t"<<(c.library?"ACCEPT "+c.library->value:"refuse "+c.refusal.substr(0,170))<<"\n"; } }
