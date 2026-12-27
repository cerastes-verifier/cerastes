struct P { int a, b; };
int take(P p);
int f()
{
    return take(P{21, 22});
}
