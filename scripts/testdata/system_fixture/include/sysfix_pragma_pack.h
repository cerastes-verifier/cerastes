// A system header (record 0075 item 10 (l): the fixture directory) that packs one structure of its own and pops the
// packing. The front end, as clang, expands macros in the pragma's words and GCC does not, so a program macro named `pop`
// would leave `sysfix_after` packed for the first two only.
#pragma pack(push, 1)
struct sysfix_packed
{
  char a;
  int b;
};
#pragma pack(pop)
struct sysfix_after
{
  char a;
  int b;
};
