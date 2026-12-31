/* The system fixture (record 0075 item 10 (l)): class templates of a library header in an unnamed, in an inline and in an unnamed
   inside an inline namespace at file scope, whose names a program finds unqualified (record 0084 C9 (i)) */
namespace
{
template <class T> struct sysfix_in_unnamed { T a; };
}
inline namespace sysfix_v1
{
template <class T> struct sysfix_in_inline { T a; };
}
inline namespace sysfix_v2
{
namespace
{
template <class T> struct sysfix_in_both { T a; };
}
}
