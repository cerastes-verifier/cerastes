
template <class T> int peek(T); extern template int peek<int>(int);
extern "C" void tick() { peek<int>(1); }
