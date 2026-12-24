
struct M { int k; int peek() const; };
extern "C" void tick() { M{1}.peek(); }
