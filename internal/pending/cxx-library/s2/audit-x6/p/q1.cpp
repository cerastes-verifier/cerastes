#include <cerastes.h>
#include <arpa/inet.h>
namespace n { using htons = int; int g() CERASTES_ENSURES(r, r == 3) { return htons(3); } }
int main() CERASTES_ENSURES(r, r == 3) { return n::g(); }
