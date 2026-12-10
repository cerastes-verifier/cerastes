// cerastes::seq<T> as an ordinary library type: declared, never defined (like cerastes::owns)
namespace cerastes {
template <class T>
class seq
{
public:
    seq() noexcept;
    template <class... U>
    seq(U... elems) noexcept;
    decltype(sizeof 0) size() const noexcept;
    bool empty() const noexcept;
    const T& operator[](decltype(sizeof 0) i) const noexcept;
    const T& front() const noexcept;
    const T& back() const noexcept;
    seq first(decltype(sizeof 0) n) const noexcept;
    seq last(decltype(sizeof 0) n) const noexcept;
    seq subseq(decltype(sizeof 0) from, decltype(sizeof 0) to) const noexcept;
    bool contains(const T& x) const noexcept;
    friend seq operator+(const seq& a, const seq& b) noexcept;
    friend bool operator==(const seq& a, const seq& b) noexcept;
};
} // namespace cerastes

struct node { node* next; int value; };

// a "pure" getter-like function over a sequence: an ordinary inline function to other compilers
inline cerastes::seq<int> values(const node* n)
{
    return n == nullptr ? cerastes::seq<int>{} : cerastes::seq<int>{n->value} + values(n->next);
}
inline int sum(cerastes::seq<int> s)
{
    return s.empty() ? 0 : s.front() + sum(s.last(s.size() - 1));
}

int total(const node* n)
{
    int r = 0;
    for (; n != nullptr; n = n->next)
    {
        r += n->value;
    }
    return r;
}

int main() { node a{nullptr, 2}; return total(&a) - 2; }
