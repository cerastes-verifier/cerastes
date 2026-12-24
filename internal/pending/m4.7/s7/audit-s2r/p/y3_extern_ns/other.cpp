namespace n { int peek(); }
extern "C" void tick() { n::peek(); }
