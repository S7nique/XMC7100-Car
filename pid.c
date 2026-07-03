#include "pid.h"

attitude_t g_attitude;
struct pid_uint pid_Task_Left;
struct pid_uint pid_Task_Right;

static struct lowpass_filter s_lpf_left = {0.0f, 1.0f};
static struct lowpass_filter s_lpf_right = {0.0f, 1.0f};

void PID_Init(void)
{
    pid_Task_Left.Kp = (s32)(1024.0f * PID_KP_DEF);
    pid_Task_Left.Ki = (s32)(1024.0f * PID_KI_DEF);
    pid_Task_Left.Kd = (s32)(1024.0f * PID_KD_DEF);
    pid_Task_Left.Ur = 1024 * MOTOR_MAX_PULSE;
    pid_Task_Left.Adjust = 0;
    pid_Task_Left.En = 1;
    pid_Task_Left.speedSet = 0;
    pid_Task_Left.speedNow = 0;
    reset_Uk(&pid_Task_Left);

    pid_Task_Right = pid_Task_Left;
    reset_Uk(&pid_Task_Right);
}

void reset_Uk(struct pid_uint *p)
{
    p->U_kk = 0;
    p->ekk = 0;
    p->ekkk = 0;
}

void reset_PID(struct pid_uint *p)
{
    reset_Uk(p);
    p->Adjust = 0;
    p->speedNow = 0;
    p->speedSet = 0;
}

s32 PID_common(int set, int feedback, struct pid_uint *p, struct lowpass_filter *lpf)
{
    int ek = feedback - set;
    s32 u_k = p->U_kk +
              p->Kp * (ek - p->ekk) +
              p->Ki * ek +
              p->Kd * (ek - 2 * p->ekk + p->ekkk);

    u_k = (s32)(lpf->y_k + lpf->alpha * ((float)u_k - lpf->y_k));
    lpf->y_k = (float)u_k;

    p->U_kk = u_k;
    p->ekkk = p->ekk;
    p->ekk = ek;

    if (u_k > p->Ur)
    {
        u_k = p->Ur;
    }
    else if (u_k < -p->Ur)
    {
        u_k = -p->Ur;
    }

    return u_k >> 10;
}

void Pid_Ctrl(int *leftMotor, int *rightMotor, float yaw)
{
    (void)yaw;

    int left = *leftMotor;
    int right = *rightMotor;

    if (pid_Task_Left.En == 1)
    {
        pid_Task_Left.Adjust = (s16)(-PID_common(pid_Task_Left.speedSet,
                                                 pid_Task_Left.speedNow,
                                                 &pid_Task_Left,
                                                 &s_lpf_left));
    }
    else
    {
        pid_Task_Left.Adjust = 0;
        reset_Uk(&pid_Task_Left);
    }

    if (pid_Task_Right.En == 1)
    {
        pid_Task_Right.Adjust = (s16)(-PID_common(pid_Task_Right.speedSet,
                                                  pid_Task_Right.speedNow,
                                                  &pid_Task_Right,
                                                  &s_lpf_right));
    }
    else
    {
        pid_Task_Right.Adjust = 0;
        reset_Uk(&pid_Task_Right);
    }

    left += pid_Task_Left.Adjust;
    right += pid_Task_Right.Adjust;

    if (left > MOTOR_MAX_PULSE)
    {
        left = MOTOR_MAX_PULSE;
    }
    else if (left < -MOTOR_MAX_PULSE)
    {
        left = -MOTOR_MAX_PULSE;
    }

    if (right > MOTOR_MAX_PULSE)
    {
        right = MOTOR_MAX_PULSE;
    }
    else if (right < -MOTOR_MAX_PULSE)
    {
        right = -MOTOR_MAX_PULSE;
    }

    *leftMotor = left;
    *rightMotor = right;
}

static void update_pid_value(struct pid_uint *pid, float kp, float ki, float kd)
{
    if (kp > 10.0f || ki > 10.0f || kd > 10.0f)
    {
        return;
    }

    pid->Kp = (s32)(1024.0f * kp);
    pid->Ki = (s32)(1024.0f * ki);
    pid->Kd = (s32)(1024.0f * kd);
    reset_Uk(pid);
}

void Left_Pid_Update_Value(float kp, float ki, float kd)
{
    update_pid_value(&pid_Task_Left, kp, ki, kd);
}

void Right_Pid_Update_Value(float kp, float ki, float kd)
{
    update_pid_value(&pid_Task_Right, kp, ki, kd);
}
