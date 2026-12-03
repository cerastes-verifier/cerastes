// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: the six update forms on a global pointer that is set to a global array (a pointer global's cell is owned by the contract), read back through the stepped pointer
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>
#include <stddef.h>

static int garr[3] = {1, 2, 3};
static int *gp = NULL;

int inc_post(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[1])
{
  gp = garr;
  gp++;
  return *gp;
}

int inc_pre(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[1])
{
  gp = garr;
  ++gp;
  return *gp;
}

int dec_post(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[1])
{
  gp = garr + 2;
  gp--;
  return *gp;
}

int dec_pre(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[1])
{
  gp = garr + 2;
  --gp;
  return *gp;
}

int add(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[2])
{
  gp = garr;
  gp += 2;
  return *gp;
}

int sub(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[0])
{
  gp = garr + 2;
  gp -= 2;
  return *gp;
}
