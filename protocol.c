#include "protocol.h"

#include <stddef.h>
#include "app_motion_control.h"
#include "originbot_platform.h"
#include "pid.h"

#define FRAME_OVERHEAD             5U
#define MOTION_PAYLOAD_LEN         6U
#define PID_PAYLOAD_LEN            6U
#define BEEP_LED_PAYLOAD_LEN       6U

static u8 s_rx_buffer[PTO_MAX_BUF_LEN];
static u8 s_rx_index;
static u8 s_rx_flag;
static u8 s_new_cmd_flag;
static u8 s_new_cmd_length;

u8 *Get_RxBuffer(void)
{
    return s_rx_buffer;
}

u8 Get_CMD_Length(void)
{
    return s_new_cmd_length;
}

u8 Is_Recv_New_Cmd(void)
{
    return s_new_cmd_flag;
}

void Clear_CMD_Flag(void)
{
#if ENABLE_CLEAR_RXBUF
    for (u8 i = 0; i < s_new_cmd_length; i++)
    {
        s_rx_buffer[i] = 0;
    }
#endif
    s_new_cmd_length = 0;
    s_new_cmd_flag = 0;
}

void Clear_RxBuffer(void)
{
    for (u8 i = 0; i < PTO_MAX_BUF_LEN; i++)
    {
        s_rx_buffer[i] = 0;
    }

    s_rx_index = 0;
    s_rx_flag = 0;
    s_new_cmd_length = 0;
}

void Parse_Cmd_Data(u8 *data_buf, u8 num)
{
    if ((data_buf == NULL) || (num < FRAME_OVERHEAD) || (num > PTO_MAX_BUF_LEN))
    {
        return;
    }

    if ((data_buf[0] != 0x55U) || (data_buf[num - 1U] != 0xBBU))
    {
        return;
    }

    u8 payload_len = data_buf[2];
    if ((u8)(payload_len + FRAME_OVERHEAD) != num)
    {
        return;
    }

#if ENABLE_CHECKSUM
    int sum = 0;

    for (u8 i = 3; i < (num - 2); i++)
    {
        sum += data_buf[i];
    }

    if (((u8)sum) != data_buf[num - 2])
    {
        return;
    }
#endif

    switch (data_buf[1])
    {
    case FUNC_MOTION:
    {
        if (payload_len != MOTION_PAYLOAD_LEN)
        {
            return;
        }

        u8 index_l = data_buf[3];
        u16 left = ((u16)data_buf[5] << 8) | data_buf[4];
        u8 index_r = data_buf[6];
        u16 right = ((u16)data_buf[8] << 8) | data_buf[7];

        Motion_Test_SpeedSet(index_l, left, index_r, right);
        break;
    }

    case FUNC_BEEP_LED:
    {
        if (payload_len != BEEP_LED_PAYLOAD_LEN)
        {
            return;
        }

        if (data_buf[3])
        {
            if (data_buf[4])
            {
                LED_ON();
            }
            else
            {
                LED_OFF();
            }
        }

        if (data_buf[5])
        {
            if (data_buf[6])
            {
                BUZZER_ON();
            }
            else
            {
                BUZZER_OFF();
            }
        }

        if (data_buf[7] && data_buf[8])
        {
            jy901_calibration();
        }
        break;
    }

    case FUNC_SET_LEFT_PID:
    {
        if (payload_len != PID_PAYLOAD_LEN)
        {
            return;
        }

        u16 kp_recv = ((u16)data_buf[4] << 8) | data_buf[3];
        u16 ki_recv = ((u16)data_buf[6] << 8) | data_buf[5];
        u16 kd_recv = ((u16)data_buf[8] << 8) | data_buf[7];

        Left_Pid_Update_Value((float)kp_recv / 1000.0f,
                              (float)ki_recv / 1000.0f,
                              (float)kd_recv / 1000.0f);
        break;
    }

    case FUNC_SET_RIGHT_PID:
    {
        if (payload_len != PID_PAYLOAD_LEN)
        {
            return;
        }

        u16 kp_recv = ((u16)data_buf[4] << 8) | data_buf[3];
        u16 ki_recv = ((u16)data_buf[6] << 8) | data_buf[5];
        u16 kd_recv = ((u16)data_buf[8] << 8) | data_buf[7];

        Right_Pid_Update_Value((float)kp_recv / 1000.0f,
                               (float)ki_recv / 1000.0f,
                               (float)kd_recv / 1000.0f);
        break;
    }

    default:
        break;
    }
}

void Upper_Data_Receive(u8 rx_temp)
{
    if (s_new_cmd_flag)
    {
        return;
    }

    switch (s_rx_flag)
    {
    case 0:
        if (rx_temp == 0x55U)
        {
            s_rx_buffer[0] = 0x55U;
            s_rx_flag = 1;
        }
        else
        {
            s_rx_buffer[0] = 0;
        }
        break;

    case 1:
        if (rx_temp == FUNC_MOTION ||
            rx_temp == FUNC_BEEP_LED ||
            rx_temp == FUNC_SET_LEFT_PID ||
            rx_temp == FUNC_SET_RIGHT_PID)
        {
            s_rx_buffer[1] = rx_temp;
            s_rx_flag = 2;
            s_rx_index = 2;
        }
        else
        {
            s_rx_flag = 0;
            s_rx_buffer[0] = 0;
            s_rx_buffer[1] = 0;
        }
        break;

    case 2:
        s_new_cmd_length = (u8)(rx_temp + 5U);
        if ((s_new_cmd_length > PTO_MAX_BUF_LEN) || (s_new_cmd_length < FRAME_OVERHEAD))
        {
            s_rx_index = 0;
            s_rx_flag = 0;
            s_rx_buffer[0] = 0;
            s_rx_buffer[1] = 0;
            s_new_cmd_length = 0;
            break;
        }
        s_rx_buffer[s_rx_index++] = rx_temp;
        s_rx_flag = 3;
        break;

    case 3:
        s_rx_buffer[s_rx_index++] = rx_temp;
        if (s_rx_index >= s_new_cmd_length)
        {
            if (s_rx_buffer[s_new_cmd_length - 1] == 0xBBU)
            {
                s_new_cmd_flag = 1;
            }
            s_rx_index = 0;
            s_rx_flag = 0;
        }
        break;

    default:
        s_rx_index = 0;
        s_rx_flag = 0;
        break;
    }
}
