#ifndef CARD_H
#define CARD_H

#include "sys.h"

void card_init(void);
void card_poll(void);
u16  card_get_punch_count(void);   /* 打卡次数 */

#endif /* CARD_H */