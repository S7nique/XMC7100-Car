#include "app_motion_control.h"

#include <stdlib.h>
#include "pid.h"

static int s_motor_left;
static int s_motor_right;
static int s_left_speed_now;
static int s_right_speed_now;
static int s_left_speed_set;
static int s_right_speed_set;
static int s_left_encoder_last;
static int s_right_encoder_last;
static int s_left_encoder_accum;
static int s_right_encoder_accum;
static int s_record_time;

#define LOGICAL_LEFT_MOTOR_ID       MOTOR_ID_2
#define LOGICAL_RIGHT_MOTOR_ID      MOTOR_ID_1
#define LOGICAL_LEFT_ENCODER_ID     ENCODER_ID_B
#define LOGICAL_RIGHT_ENCODER_ID    ENCODER_ID_A

static uint16_t clamp_speed_magnitude(uint16_t speed)
{
    if (speed > (uint16_t)SPD_MM_S_MAX)
    {
        return (uint16_t)SPD_MM_S_MAX;
    }

    return speed;
}

void Get_Motor_Speed(int *leftSpeed, int *rightSpeed)
{
    Encoder_Update_Count(LOGICAL_LEFT_ENCODER_ID);
    int left_now = Encoder_Get_Count_Now(LOGICAL_LEFT_ENCODER_ID);

    Encoder_Update_Count(LOGICAL_RIGHT_ENCODER_ID);
    int right_now = Encoder_Get_Count_Now(LOGICAL_RIGHT_ENCODER_ID);

    int left_delta = left_now - s_left_encoder_last;
    int right_delta = right_now - s_right_encoder_last;

    *leftSpeed = (int)((float)left_delta * ENCODER_CNT_10MS_2_SPD_MM_S);
    *rightSpeed = (int)((float)right_delta * ENCODER_CNT_10MS_2_SPD_MM_S);

    s_left_encoder_accum += left_delta;
    s_right_encoder_accum += right_delta;
    s_record_time++;

    s_left_encoder_last = left_now;
    s_right_encoder_last = right_now;
}

void Motion_Set_PWM(int motor_Left, int motor_Right)
{
    Motor_Set_Pwm(LOGICAL_LEFT_MOTOR_ID, motor_Left);
    Motor_Set_Pwm(LOGICAL_RIGHT_MOTOR_ID, motor_Right);
}

void Motion_Control_10ms(void)
{
    Get_Motor_Speed(&s_left_speed_now, &s_right_speed_now);

    if (s_left_speed_set || s_right_speed_set)
    {
        pid_Task_Left.speedSet = (s16)s_left_speed_set;
        pid_Task_Right.speedSet = (s16)s_right_speed_set;
        pid_Task_Left.speedNow = (s16)s_left_speed_now;
        pid_Task_Right.speedNow = (s16)s_right_speed_now;

        Pid_Ctrl(&s_motor_left, &s_motor_right, g_attitude.yaw);
        Motion_Set_PWM(s_motor_left, s_motor_right);
    }
    else
    {
        s_motor_left = 0;
        s_motor_right = 0;
        Motion_Set_PWM(0, 0);
        reset_Uk(&pid_Task_Left);
        reset_Uk(&pid_Task_Right);
    }
}

void Motion_Send_Data(void)
{
    uint8_t payload[6] = {0};
    int time = (s_record_time > 0) ? s_record_time : 1;
    int left_speed = (int)((float)s_left_encoder_accum * ENCODER_CNT_10MS_2_SPD_MM_S / (float)time);
    int right_speed = (int)((float)s_right_encoder_accum * ENCODER_CNT_10MS_2_SPD_MM_S / (float)time);

    s_record_time = 0;
    s_left_encoder_accum = 0;
    s_right_encoder_accum = 0;

    payload[0] = (left_speed < 0) ? 0x00U : 0xFFU;
    uint16_t left_abs = clamp_speed_magnitude((uint16_t)abs(left_speed));
    payload[1] = (uint8_t)(left_abs & 0xFFU);
    payload[2] = (uint8_t)((left_abs >> 8) & 0xFFU);

    payload[3] = (right_speed < 0) ? 0x00U : 0xFFU;
    uint16_t right_abs = clamp_speed_magnitude((uint16_t)abs(right_speed));
    payload[4] = (uint8_t)(right_abs & 0xFFU);
    payload[5] = (uint8_t)((right_abs >> 8) & 0xFFU);

    OriginBot_UART_Send_Frame(0x02, payload, sizeof(payload));
}

void Motion_Test_SpeedSet(uint8_t index_l, uint16_t left, uint8_t index_r, uint16_t right)
{
    left = clamp_speed_magnitude(left);
    right = clamp_speed_magnitude(right);

    s_left_speed_set = (index_l == 0U) ? -left : left;
    s_right_speed_set = (index_r == 0U) ? -right : right;
}

void Motion_Emergency_Stop(void)
{
    s_left_speed_set = 0;
    s_right_speed_set = 0;
    s_motor_left = 0;
    s_motor_right = 0;
    Motion_Set_PWM(0, 0);
    reset_Uk(&pid_Task_Left);
    reset_Uk(&pid_Task_Right);
}
