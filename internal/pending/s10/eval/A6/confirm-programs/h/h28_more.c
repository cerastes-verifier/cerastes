#include <cerastes.h>
int main(int argc, char **argv) { if (argc >= 1) {
CERASTES_CHECK(argv[0] != nullptr);
CERASTES_CHECK(argv[argc] == nullptr);
CERASTES_CHECK(argv[0] == nullptr); } return 0; }
