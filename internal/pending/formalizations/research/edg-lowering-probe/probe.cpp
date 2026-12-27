struct Shape {
    virtual int area() const = 0;
    virtual ~Shape() {}
};
struct Sq : Shape {
    int s;
    explicit Sq(int s_) : s(s_) {}
    int area() const override { return s * s; }
};
struct Box {
    int v;
    Box(int x) : v(x) {}
    ~Box() { v = -1; }
};
static const int& pick(const Box& b) { return b.v; }
int main() {
    Shape* p = new Sq(3);
    int a = p->area();
    delete p;
    const int& r = pick(Box(7));
    return a + r;
}
