#ifndef MOTOR_H
#define MOTOR_H

#include "sys.h"

/* ===== 电机软启动参数 =====
 * MOTOR_MAX_SPEED : 匀速时的转速(0~999)，越大转越快
 * MOTOR_RAMP_STEP : 每次提速量(1~999)，越小启动越平滑
 * MOTOR_RAMP_DELAY: 每次提速间隔(ms)，越大启动越慢
 */
#define MOTOR_MAX_SPEED   550
#define MOTOR_RAMP_STEP   2
#define MOTOR_RAMP_DELAY  20

void motor_init(void);
void motor_poll(void);
u16  motor_get_speed(void);   /* 当前转速 0~MOTOR_MAX_SPEED */

#endif /* MOTOR_H */




