#include "originbot_platform.h"

#include <stdlib.h>
#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
#include "Con_uart.h"
#include "imu.h"

#define M1_COUNTER_HW       tcpwm_0_group_0_cnt_21_HW
#define M1_COUNTER_NUM      tcpwm_0_group_0_cnt_21_NUM
#define M2_COUNTER_HW       tcpwm_0_group_0_cnt_51_HW
#define M2_COUNTER_NUM      tcpwm_0_group_0_cnt_51_NUM

static volatile uint8_t s_10ms_ticks;
static int s_encoder_a_now;
static int s_encoder_b_now;
static uint32_t s_encoder_a_last;
static uint32_t s_encoder_b_last;
static uint8_t s_battery_ok = 1;

static void pwm_init_and_start(TCPWM_Type *base, uint32_t cnt_num,
                               const cy_stc_tcpwm_pwm_config_t *config)
{
    Cy_TCPWM_PWM_Init(base, cnt_num, config);
    Cy_TCPWM_PWM_Enable(base, cnt_num);
    Cy_TCPWM_TriggerStart_Single(base, cnt_num);
}

static void pwm_set_raw(TCPWM_Type *base, uint32_t cnt_num, uint32_t value)
{
    uint32_t period = Cy_TCPWM_Block_GetPeriod(base, cnt_num);

    if (value > period)
    {
        value = period;
    }

    Cy_TCPWM_Block_SetCC0Val(base, cnt_num, value);
    Cy_TCPWM_TriggerReloadOrIndex_Single(base, cnt_num);
}

static void pwm_set_from_motor_command(TCPWM_Type *base, uint32_t cnt_num, int command)
{
    uint32_t period = Cy_TCPWM_Block_GetPeriod(base, cnt_num);
    uint32_t magnitude = (uint32_t)abs(command);
    uint32_t compare = (period * magnitude) / MOTOR_MAX_PULSE;

    pwm_set_raw(base, cnt_num, compare);
}

static int32_t encoder_delta_16(uint32_t now, uint32_t last)
{
    int32_t delta = (int32_t)((now - last) & 0xFFFFUL);

    if (delta > 32767)
    {
        delta -= 65536;
    }

    return delta;
}

static void encoder_init(void)
{
    Cy_TCPWM_QuadDec_Init(M1_COUNTER_HW, M1_COUNTER_NUM, &tcpwm_0_group_0_cnt_21_config);
    Cy_TCPWM_QuadDec_Enable(M1_COUNTER_HW, M1_COUNTER_NUM);
    Cy_TCPWM_TriggerReloadOrIndex_Single(M1_COUNTER_HW, M1_COUNTER_NUM);

    Cy_TCPWM_QuadDec_Init(M2_COUNTER_HW, M2_COUNTER_NUM, &tcpwm_0_group_0_cnt_51_config);
    Cy_TCPWM_QuadDec_Enable(M2_COUNTER_HW, M2_COUNTER_NUM);
    Cy_TCPWM_TriggerReloadOrIndex_Single(M2_COUNTER_HW, M2_COUNTER_NUM);

    s_encoder_a_last = Cy_TCPWM_QuadDec_GetCounter(M1_COUNTER_HW, M1_COUNTER_NUM);
    s_encoder_b_last = Cy_TCPWM_QuadDec_GetCounter(M2_COUNTER_HW, M2_COUNTER_NUM);
}

void OriginBot_Platform_Init(void)
{
    init_cycfg_all();

    I2C_Init();

    pwm_init_and_start(tcpwm_0_group_0_cnt_24_HW, tcpwm_0_group_0_cnt_24_NUM,
                       &tcpwm_0_group_0_cnt_24_config);
    pwm_init_and_start(tcpwm_0_group_0_cnt_25_HW, tcpwm_0_group_0_cnt_25_NUM,
                       &tcpwm_0_group_0_cnt_25_config);
    pwm_init_and_start(tcpwm_0_group_0_cnt_52_HW, tcpwm_0_group_0_cnt_52_NUM,
                       &tcpwm_0_group_0_cnt_52_config);
    pwm_init_and_start(tcpwm_0_group_0_cnt_53_HW, tcpwm_0_group_0_cnt_53_NUM,
                       &tcpwm_0_group_0_cnt_53_config);

    Motor_Set_Pwm(MOTOR_ID_1, 0);
    Motor_Set_Pwm(MOTOR_ID_2, 0);
    LED_OFF();
    BUZZER_OFF();

    encoder_init();
    OriginBot_IMU_Init();
    UartDma_Ini_con();
}

void OriginBot_SysTick_10ms(void)
{
    if (s_10ms_ticks < 255)
    {
        s_10ms_ticks++;
    }
}

bool OriginBot_Consume_10ms_Flag(void)
{
    if (s_10ms_ticks == 0)
    {
        return false;
    }

    __disable_irq();
    s_10ms_ticks--;
    __enable_irq();

    return true;
}

void UART1_Put_Char(uint8_t data)
{
    while (Cy_SCB_UART_Put(Con_UART_HW, data) == 0UL)
    {
    }
}

void OriginBot_UART_Send_Frame(uint8_t func_id, const uint8_t *payload, uint8_t len)
{
    uint8_t checksum = 0;

    UART1_Put_Char(0x55);
    UART1_Put_Char(func_id);
    UART1_Put_Char(len);

    for (uint8_t i = 0; i < len; i++)
    {
        checksum = (uint8_t)(checksum + payload[i]);
        UART1_Put_Char(payload[i]);
    }

    UART1_Put_Char(checksum);
    UART1_Put_Char(0xBB);
}

void LED_ON(void)
{
    Cy_GPIO_Write(LED_PORT, LED_NUM, CYBSP_LED_STATE_ON);
}

void LED_OFF(void)
{
    Cy_GPIO_Write(LED_PORT, LED_NUM, CYBSP_LED_STATE_OFF);
}

void BUZZER_ON(void)
{
}

void BUZZER_OFF(void)
{
}

void Motor_Close_Brake(void)
{
    pwm_set_raw(tcpwm_0_group_0_cnt_24_HW, tcpwm_0_group_0_cnt_24_NUM,
                Cy_TCPWM_Block_GetPeriod(tcpwm_0_group_0_cnt_24_HW, tcpwm_0_group_0_cnt_24_NUM));
    pwm_set_raw(tcpwm_0_group_0_cnt_25_HW, tcpwm_0_group_0_cnt_25_NUM,
                Cy_TCPWM_Block_GetPeriod(tcpwm_0_group_0_cnt_25_HW, tcpwm_0_group_0_cnt_25_NUM));
    pwm_set_raw(tcpwm_0_group_0_cnt_52_HW, tcpwm_0_group_0_cnt_52_NUM,
                Cy_TCPWM_Block_GetPeriod(tcpwm_0_group_0_cnt_52_HW, tcpwm_0_group_0_cnt_52_NUM));
    pwm_set_raw(tcpwm_0_group_0_cnt_53_HW, tcpwm_0_group_0_cnt_53_NUM,
                Cy_TCPWM_Block_GetPeriod(tcpwm_0_group_0_cnt_53_HW, tcpwm_0_group_0_cnt_53_NUM));
}

void Motor_Set_Pwm(u8 id, int speed)
{
    if (speed > MOTOR_MAX_PULSE)
    {
        speed = MOTOR_MAX_PULSE;
    }
    else if (speed < -MOTOR_MAX_PULSE)
    {
        speed = -MOTOR_MAX_PULSE;
    }

    switch (id)
    {
    case MOTOR_ID_1:
        if (speed >= 0)
        {
            pwm_set_raw(tcpwm_0_group_0_cnt_24_HW, tcpwm_0_group_0_cnt_24_NUM, 0);
            pwm_set_from_motor_command(tcpwm_0_group_0_cnt_25_HW, tcpwm_0_group_0_cnt_25_NUM, speed);
        }
        else
        {
            pwm_set_from_motor_command(tcpwm_0_group_0_cnt_24_HW, tcpwm_0_group_0_cnt_24_NUM, speed);
            pwm_set_raw(tcpwm_0_group_0_cnt_25_HW, tcpwm_0_group_0_cnt_25_NUM, 0);
        }
        break;

    case MOTOR_ID_2:
        if (speed >= 0)
        {
            pwm_set_from_motor_command(tcpwm_0_group_0_cnt_53_HW, tcpwm_0_group_0_cnt_53_NUM, speed);
            pwm_set_raw(tcpwm_0_group_0_cnt_52_HW, tcpwm_0_group_0_cnt_52_NUM, 0);
        }
        else
        {
            pwm_set_raw(tcpwm_0_group_0_cnt_53_HW, tcpwm_0_group_0_cnt_53_NUM, 0);
            pwm_set_from_motor_command(tcpwm_0_group_0_cnt_52_HW, tcpwm_0_group_0_cnt_52_NUM, speed);
        }
        break;

    default:
        break;
    }
}

void Encoder_Update_Count(u8 encoder_id)
{
    if (encoder_id == ENCODER_ID_A)
    {
        uint32_t now = Cy_TCPWM_QuadDec_GetCounter(M1_COUNTER_HW, M1_COUNTER_NUM);
        int32_t delta = encoder_delta_16(now, s_encoder_a_last);

        s_encoder_a_now -= delta;
        s_encoder_a_last = now;
    }
    else if (encoder_id == ENCODER_ID_B)
    {
        uint32_t now = Cy_TCPWM_QuadDec_GetCounter(M2_COUNTER_HW, M2_COUNTER_NUM);
        int32_t delta = encoder_delta_16(now, s_encoder_b_last);

        s_encoder_b_now += delta;
        s_encoder_b_last = now;
    }
}

int Encoder_Get_Count_Now(u8 encoder_id)
{
    if (encoder_id == ENCODER_ID_A)
    {
        return s_encoder_a_now;
    }

    if (encoder_id == ENCODER_ID_B)
    {
        return s_encoder_b_now;
    }

    return 0;
}

u8 Bat_Update_Power_State(void)
{
    s_battery_ok = 1;
    return s_battery_ok;
}

u8 Bat_Is_Low_Power(void)
{
    return (s_battery_ok == 0U);
}

void Sensor_Send_Data(void)
{
    uint8_t payload[6] = {0};
    int battery = ORIGINBOT_DEFAULT_BATTERY_Z100;

    payload[0] = (uint8_t)(battery / 100);
    payload[1] = (uint8_t)(battery % 100);
    payload[2] = Qmi8658_Is_Online() ? 1U : 0U;
    payload[3] = Qmi8658_Get_Address();
    payload[4] = Qmi8658_Get_WhoAmI();
    payload[5] = Qmi8658_Get_LastError();
    OriginBot_UART_Send_Frame(0x06, payload, sizeof(payload));
}

void OriginBot_IMU_Init(void)
{
    Qmi8658_init();
}

void OriginBot_IMU_Update(void)
{
    Qmi8658_Read_AccAndGry();
}

void jy901_calibration(void)
{
    Qmi8658_init();
}

static uint8_t imu_byte(const int16_t *data, uint8_t index)
{
    uint8_t axis = (uint8_t)(index / 2U);

    if ((index & 1U) == 0U)
    {
        return (uint8_t)(data[axis] & 0xFF);
    }

    return (uint8_t)(((uint16_t)data[axis] >> 8) & 0xFF);
}

void Acc_Send_Data(void)
{
    uint8_t payload[6];

    for (uint8_t i = 0; i < sizeof(payload); i++)
    {
        payload[i] = imu_byte(QMI8658AData, i);
    }

    OriginBot_UART_Send_Frame(0x03, payload, sizeof(payload));
}

void Gyro_Send_Data(void)
{
    uint8_t payload[6];

    for (uint8_t i = 0; i < sizeof(payload); i++)
    {
        payload[i] = imu_byte(QMI8658ANGdata, i);
    }

    OriginBot_UART_Send_Frame(0x04, payload, sizeof(payload));
}

void Angle_Send_Data(void)
{
    uint8_t payload[6] = {0};

    OriginBot_UART_Send_Frame(0x05, payload, sizeof(payload));
}

void IMU_Diag_Send_Data(void)
{
    uint8_t payload[12] = {0};

    Qmi8658_Fill_Diag_Payload(payload, sizeof(payload));
    OriginBot_UART_Send_Frame(0x0A, payload, sizeof(payload));
}
