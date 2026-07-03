#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#include "originbot_types.h"

#define FUNC_MOTION               0x01
#define FUNC_BEEP_LED             0x07
#define FUNC_SET_LEFT_PID         0x08
#define FUNC_SET_RIGHT_PID        0x09

#define PTO_MAX_BUF_LEN           15

void Upper_Data_Receive(u8 data);
void Parse_Cmd_Data(u8 *data_buf, u8 num);
void Clear_CMD_Flag(void);
void Clear_RxBuffer(void);
u8 *Get_RxBuffer(void);
u8 Get_CMD_Length(void);
u8 Is_Recv_New_Cmd(void);

#endif /* PROTOCOL_H_ */
