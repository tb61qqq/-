#include "app.h"
#include "delay.h"
#include "motor.h"
#include "card.h"
#include "OLED.h"

#define DISPLAY_REFRESH_MS  200   

static void display_poll(void)
{
    static u16 tick = 0;

    tick += POLL_PERIOD_MS;
    if (tick < DISPLAY_REFRESH_MS) {
        return;
    }
    tick = 0;

    OLED_ShowString(1, 1, "Speed:");//速度
    OLED_ShowNum(1, 7, motor_get_speed(), 3);
    OLED_ShowString(2, 1, "Punch:");//打卡点
    OLED_ShowNum(2, 7, card_get_punch_count(), 3);
}

int main(void)
{
    delay_init();
    OLED_Init();    
    motor_init();   
    card_init();    

    while (1) {
        motor_poll();  //缓慢启动
        card_poll();    //读卡器播报
        display_poll(); //oled
        delay_ms(POLL_PERIOD_MS);
    }
}