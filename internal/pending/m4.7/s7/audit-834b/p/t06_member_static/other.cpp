
struct M { int k; static int peek(); };
extern "C" void tick() { M::peek(); }
