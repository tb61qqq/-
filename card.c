#include "card.h"
#include "app.h"
#include "sys.h"
#include "USART1.h"
#include "USART2.h"
#include "LED.h"

#define LED_ON_TICKS  (100 / POLL_PERIOD_MS)   /* 刷卡灯亮的时长 */

static u8 led_ticks = 0;
static u16 punch_cnt = 0;   /* 打卡次数 */

void card_init(void)
{
    usart1_card_init(115200);   /* 读卡线圈 8N1 */
    usart2_voice_init(9600);    /* 语音播报 */
    led_init();                 /* 刷卡指示灯 */
}

/* 刷到新卡读块, 文字就绪后转发给语音模块 */
void card_poll(void)
{
    u8 gbk[16];
    u8 n, i;

    if (usart1_card_uid_ok()) {          /* 0x90: 刷到一张新卡 */
        usart1_card_read_block(4);       /* 下发读块命令拿卡内文字 */
        usart1_card_uid_clr();
        punch_cnt++;            /* 每刷一次卡, 打卡次数 +1 */
        led_on();                        /* 亮 LED_ON_TICKS 个周期后灭, 不阻塞主循环 */
        led_ticks = LED_ON_TICKS;
    }
    if (led_ticks && --led_ticks == 0) {
        led_off();
    }

    if (usart1_card_text_ok()) {         /* 0x91: 文字就绪 */
        n = usart1_card_get_text(gbk);
        if (n > (u8)sizeof(gbk)) {
            n = (u8)sizeof(gbk);         /* 卡内文字超缓存时截断, 防越界 */
        }
        for (i = 0; i < n; i++) {
            usart2_voice_send_byte(gbk[i]);     /* 转发GBK给语音模块 */
        }
    }
}

u16 card_get_punch_count(void)
{
    return punch_cnt;
}