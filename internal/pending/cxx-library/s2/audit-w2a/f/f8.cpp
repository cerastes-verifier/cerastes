#include <stdlib.h>
#include "early2.h"
#include <cerastes.h>
int other(int cera, int stes) { return cera < stes ? 1 : 0; }
int pick(bool) { return 1; }
int pick(int) { return 2; }
int main() { return arm(); }
