#include "app.h"
#include "delay.h"
#include "motor.h"
#include "card.h"
#include "OLED.h"

#define DISPLAY_REFRESH_MS  200   /* OLED刷新周期(ms), 比主循环慢, 避免I2C拖慢轮询 */

static void display_poll(void)
{
    static u16 tick = 0;

    tick += POLL_PERIOD_MS;
    if (tick < DISPLAY_REFRESH_MS) {
        return;
    }
    tick = 0;

    OLED_ShowString(1, 1, "Speed:");
    OLED_ShowNum(1, 7, motor_get_speed(), 3);
    OLED_ShowString(2, 1, "Punch:");
    OLED_ShowNum(2, 7, card_get_punch_count(), 3);
}

int main(void)
{
    delay_init();
    OLED_Init();    /* oled显示, 依赖delay_init */
    motor_init();   /* tb6612 */
    card_init();    /* 读卡+led */

    while (1) {
        motor_poll();   /* 缓慢启动 */
        card_poll();    /* 读卡加播报 */
        display_poll(); /* 刷新oled */
        delay_ms(POLL_PERIOD_MS);
    }
}