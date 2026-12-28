void f(int x) {
    enum L { A = sizeof(int                             ) }; enum L e = A; (void)e;
}
