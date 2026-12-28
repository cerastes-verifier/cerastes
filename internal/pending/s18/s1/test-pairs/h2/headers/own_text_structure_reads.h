#ifndef OWN_TEXT_STRUCTURE_READS_H
#define OWN_TEXT_STRUCTURE_READS_H
#include <cerastes.h>

struct widget;

void widget_look(struct widget *w)
    CERASTES_REQUIRES(cerastes_reads(*w))
    CERASTES_ENSURES(cerastes_reads(*w));
#endif
