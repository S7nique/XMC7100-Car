#include "cy_pdl.h"
#include "originbot_platform.h"
#include "app_motion_control.h"
#include "Con_uart.h"
#include "pid.h"
#include "protocol.h"

static uint8_t s_report_divider;

static void systick_10ms_callback(void)
{
    OriginBot_SysTick_10ms();
}

static void process_host_command(void)
{
    if (Is_Recv_New_Cmd())
    {
        Parse_Cmd_Data(Get_RxBuffer(), Get_CMD_Length());
        Clear_CMD_Flag();
    }
}

static void report_originbot_status_40ms(void)
{
    Bat_Update_Power_State();
    if (Bat_Is_Low_Power())
    {
        BUZZER_ON();
    }

    OriginBot_IMU_Update();
    Motion_Send_Data();
    Acc_Send_Data();
    Gyro_Send_Data();
    Angle_Send_Data();
    Sensor_Send_Data();
#if ENABLE_IMU_DIAG_FRAME
    IMU_Diag_Send_Data();
#endif
}

int main(void)
{
    OriginBot_Platform_Init();
    PID_Init();

    __enable_irq();

    Cy_SysTick_Init(CY_SYSTICK_CLOCK_SOURCE_CLK_IMO, 80000UL);
    Cy_SysTick_SetCallback(0, systick_10ms_callback);
    Cy_SysTick_Enable();

    for (;;)
    {
        process_host_command();
        Uart_Handle_con();

        while (OriginBot_Consume_10ms_Flag())
        {
#if ENABLE_MOTION_CONTROL
            Motion_Control_10ms();
#endif
            s_report_divider++;
            if (s_report_divider >= 4U)
            {
                s_report_divider = 0;
                report_originbot_status_40ms();
            }
        }
    }
}
