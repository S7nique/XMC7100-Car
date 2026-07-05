#ifndef ORIGINBOT_PLATFORM_H_
#define ORIGINBOT_PLATFORM_H_

#include <stdbool.h>
#include "originbot_types.h"

#define ENABLE_MOTION_CONTROL       1
#define ENABLE_CHECKSUM             1
#define ENABLE_CLEAR_RXBUF          1
#define ENABLE_IMU_DIAG_FRAME       0

#define MOTOR_ID_1                  1
#define MOTOR_ID_2                  2
#define MOTOR_MAX_PULSE             3600

#define ENCODER_ID_A                2
#define ENCODER_ID_B                4

#define ORIGINBOT_DEFAULT_BATTERY_Z100 1200

void OriginBot_Platform_Init(void);
void OriginBot_SysTick_10ms(void);
bool OriginBot_Consume_10ms_Flag(void);

void UART1_Put_Char(uint8_t data);
void OriginBot_UART_Send_Frame(uint8_t func_id, const uint8_t *payload, uint8_t len);

void LED_ON(void);
void LED_OFF(void);
void BUZZER_ON(void);
void BUZZER_OFF(void);

void Motor_Set_Pwm(u8 id, int speed);
void Motor_Close_Brake(void);
void Encoder_Update_Count(u8 encoder_id);
int Encoder_Get_Count_Now(u8 encoder_id);

u8 Bat_Update_Power_State(void);
u8 Bat_Is_Low_Power(void);
void Sensor_Send_Data(void);

void OriginBot_IMU_Init(void);
void OriginBot_IMU_Update(void);
void jy901_calibration(void);
void Acc_Send_Data(void);
void Gyro_Send_Data(void);
void Angle_Send_Data(void);
void IMU_Diag_Send_Data(void);

#endif /* ORIGINBOT_PLATFORM_H_ */
