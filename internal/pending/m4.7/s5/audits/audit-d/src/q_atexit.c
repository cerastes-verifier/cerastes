#include <cerastes.h>
#include <stdlib.h>

void bye(void) { }
int main(void) { return atexit(bye); }
