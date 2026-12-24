
struct M { int k; }; int peek(const M &);
extern "C" void tick() { peek(M{1}); }
