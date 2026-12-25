typedef void tick_fn(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot < 100)
    CERASTES_ENSURES(cerastes_owns(slot) && slot == cerastes_old(slot) + 1);
