#include "app.h"
#include "delay.h"
#include "motor.h"
#include "card.h"

int main(void)
{
    delay_init();
    motor_init();   /* tb6612 */
    card_init();    /* 读卡+led */

    while (1) {
        motor_poll();   /* 缓慢启动 */
        card_poll();    /* 读卡加播报 */
        delay_ms(POLL_PERIOD_MS);
    }
}
