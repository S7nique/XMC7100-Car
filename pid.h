#ifndef PID_H_
#define PID_H_

#include "originbot_platform.h"

#define PID_KP_DEF             (0.8f)
#define PID_KI_DEF             (0.002f)
#define PID_KD_DEF             (1.0f)

struct pid_uint
{
    s32 U_kk;
    s32 ekk;
    s32 ekkk;
    s32 Ur;
    s32 Kp;
    s32 Ki;
    s32 Kd;
    u8 En;
    s16 Adjust;
    s16 speedSet;
    s16 speedNow;
};

typedef struct
{
    float roll;
    float pitch;
    float yaw;
} attitude_t;

struct lowpass_filter
{
    float y_k;
    float alpha;
};

extern struct pid_uint pid_Task_Left;
extern struct pid_uint pid_Task_Right;
extern attitude_t g_attitude;

void PID_Init(void);
void reset_Uk(struct pid_uint *p);
void reset_PID(struct pid_uint *p);
s32 PID_common(int set, int feedback, struct pid_uint *p, struct lowpass_filter *lpf);
void Pid_Ctrl(int *leftMotor, int *rightMotor, float yaw);
void Left_Pid_Update_Value(float kp, float ki, float kd);
void Right_Pid_Update_Value(float kp, float ki, float kd);

#endif /* PID_H_ */
