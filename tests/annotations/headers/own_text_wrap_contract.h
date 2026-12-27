#ifndef OWN_TEXT_WRAP_CONTRACT_H
#define OWN_TEXT_WRAP_CONTRACT_H
extern "C" int cap(void)
    CERASTES_ENSURES(r, r == lim);
#endif
