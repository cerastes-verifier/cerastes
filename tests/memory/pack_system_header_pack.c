// expect: verified
// expect: native-ok
// mode: c23, c++20; platform: linux
// twin-exempt: the twin of a `#pragma pack` of the program is pack_reject_macro.c
// Pins: 0076 item 8, question 833: a system header's own `#pragma pack` and `#pragma pack()` (here `<linux/batadv_packet.h>`)
// are no pragma of a verified file and stay accepted
#include <linux/batadv_packet.h>
#include <cerastes.h>

int main(void)
{
  int x = 1;
  CERASTES_CHECK(x == 1);
  return x == 1 ? 0 : 1;
}
