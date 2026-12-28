void f(int x) {
    enum L { A = sizeof(_Generic(x, int: 0, default: 0L)) }; enum L e = A; (void)e;
}
