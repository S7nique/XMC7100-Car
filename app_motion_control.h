#ifndef APP_MOTION_CONTROL_H_
#define APP_MOTION_CONTROL_H_

#include "originbot_platform.h"

#define ENCODER_CNT_PER_ROUND_BEFORE_REDUCTION       (13)
#define REDUCTION_RATIO                              (45)
#define ENCODER_CNT_PER_ROUND                        (2340)
#define WHEEL_CIRCUMFERENCE_CM                       (21.36283f)
#define SPD_MM_S_MAX                                 (1360.0f)
#define ENCODER_CNT_10MS_2_SPD_MM_S                  (100.0f * WHEEL_CIRCUMFERENCE_CM * 10.0f / ENCODER_CNT_PER_ROUND)

void Get_Motor_Speed(int *leftSpeed, int *rightSpeed);
void Motion_Set_PWM(int motor_Left, int motor_Right);
void Motion_Send_Data(void);
void Motion_Control_10ms(void);
void Motion_Test_SpeedSet(uint8_t index_l, uint16_t left, uint8_t index_r, uint16_t right);
void Motion_Emergency_Stop(void);

#endif /* APP_MOTION_CONTROL_H_ */
