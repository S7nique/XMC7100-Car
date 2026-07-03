/*
 * imu.c
 *
 *  Created on: 2025年7月7日
 *      Author: admin
 */
/*
 * imu.c
 *
 *  Created on: 2025年6月6日
 *      Author: nick
 */
/*
 * I2C.c
 *
 *  Created on: 2025年5月6日
 *      Author: admin
 */
#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
#include "imu.h"
cy_stc_scb_i2c_context_t scb1_i2c_context;
int16_t QMI8658AData[6];//陀螺仪加速度
int16_t QMI8658ANGdata[6];


void I2C_Init()
{
 Cy_SCB_I2C_Init(scb_1_HW, &scb_1_config, &scb1_i2c_context);
 Cy_SCB_I2C_Enable(scb_1_HW);
}
void Qmi8658_write_reg(uint8_t reg,uint8_t writeval)
{
	cy_en_scb_i2c_status_t status;
	/* Buffer to write to the slave */
	/* Wait 100 ms until operation completion */
	uint32_t timeout = 100UL;
	/* Send Start condition, address and receive ACK/NACK response from slave */
	status = Cy_SCB_I2C_MasterSendStart(SCB1, QMI8658A_ADDR, CY_SCB_I2C_WRITE_XFER, timeout, &scb1_i2c_context);

	if (CY_SCB_I2C_SUCCESS == status)
	{
	    /* Write data into the slave from the buffer */
	    status = Cy_SCB_I2C_MasterWriteByte(SCB1, reg, timeout, &scb1_i2c_context);
	    if(status == CY_SCB_I2C_SUCCESS)
	    {
	    	status = Cy_SCB_I2C_MasterWriteByte(SCB1, writeval, timeout, &scb1_i2c_context);
	    }
	}
	/* Check status of transaction */
	if ((status == CY_SCB_I2C_SUCCESS)           ||
	    (status == CY_SCB_I2C_MASTER_MANUAL_NAK) ||
	    (status == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK))
	{
	    /* Send Stop condition on the bus */
	    status = Cy_SCB_I2C_MasterSendStop(SCB1, timeout, &scb1_i2c_context);
	    if (status == CY_SCB_I2C_SUCCESS)
	    {
	        /* Stop was successfully executed on the bus after a non-acknowledged address,
	           a NAK during transfer, or a successful slave transaction */
	    }
	}
	else
	{
	    /* Other statuses do not require any actions */
	}
}
void Qmi8658_read_reg(uint8_t reg, uint8_t *readval)//
{
	// 读数据
	volatile cy_en_scb_i2c_status_t status;
	/* Buffer to write to the slave */
	/* Wait 100 ms until operation completion */
	uint8_t buffer=0;
	uint32_t timeout = 100UL;
	/* Send Start condition, address and receive ACK/NACK response from slave */
	status = Cy_SCB_I2C_MasterSendStart(SCB1, QMI8658A_ADDR, CY_SCB_I2C_WRITE_XFER, timeout, &scb1_i2c_context);
	if (CY_SCB_I2C_SUCCESS == status)
	{
		status = Cy_SCB_I2C_MasterWriteByte(SCB1, reg, timeout, &scb1_i2c_context);

		Cy_SCB_I2C_MasterSendReStart(SCB1, QMI8658A_ADDR, CY_SCB_I2C_READ_XFER, timeout, &scb1_i2c_context);
		if (CY_SCB_I2C_SUCCESS == status)
		{
	    //uint32_t cnt = 0UL;
	       cy_en_scb_i2c_command_t cmd = CY_SCB_I2C_NAK;
	    /* Read data from the slave into the buffer */
	    /* Read byte and generate ACK / or prepare for NACK */
	       status = Cy_SCB_I2C_MasterReadByte(SCB1, cmd, &buffer, timeout, &scb1_i2c_context);
	    }
	}
	/* Check status of transaction */
	if ((status == CY_SCB_I2C_SUCCESS)           ||
	    (status == CY_SCB_I2C_MASTER_MANUAL_NAK) ||
	    (status == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK))
	{
	    /* Send Stop condition on the bus */
	    status = Cy_SCB_I2C_MasterSendStop(SCB1, timeout, &scb1_i2c_context);

	    if (status == CY_SCB_I2C_SUCCESS)
	    {
	    	*readval=buffer;
	    }


	}
	else
	{
	    /* Other statuses do not require any actions.
	    * The received data should dropped.
	    */

	}
}

void Qmi8658_init(void)
{
	uint8_t id = 0;
	uint8_t retry = 20;
	Qmi8658_read_reg(REG_WHO_AM_I,&id);
	while((id != 0x05) && (retry > 0U))
	{
		Cy_SysLib_Delay(50);
		Qmi8658_read_reg(REG_WHO_AM_I,&id);//ask again
		retry--;
	}

	if (id != 0x05)
	{
		return;
	}

	Qmi8658_write_reg(REG_RESET,0xb0);  //reset IMU
	Cy_SysLib_Delay(10);//10ms

	Qmi8658_write_reg(REG_CTRL1,0x40);  //address increase auto
	Qmi8658_write_reg(REG_CTRL2,0x95);  //ACC 4g
	Qmi8658_write_reg(REG_CTRL3,0xd5);  //GRY 512dps 250Hz
	Qmi8658_write_reg(REG_CTRL7,0x03);  // enable ACC and IMU
}

void Qmi8658_Read_AccAndGry(void)
{
	uint8_t dataready=0;
	uint8_t bufferL=0;
	uint8_t bufferH=0;
	Qmi8658_read_reg(REG_CTRL7, &bufferL);                 //读状态寄存器
	if(bufferL == 0x03)                                                   //判断加速度和陀螺仪数据是否可读
	{
	    dataready = 1;
	}
    if(dataready == 1)
    {
    	Qmi8658_read_reg(AX_L,&bufferL);
        Qmi8658_read_reg(AX_H,&bufferH);
//        buffertemp= (bufferH<<8)|(bufferL);
        QMI8658AData[0]= bufferL;
        QMI8658AData[1]= bufferH;
        Qmi8658_read_reg(AY_L,&bufferL);
    	Qmi8658_read_reg(AY_H,&bufferH);
        QMI8658AData[2]= bufferL;
        QMI8658AData[3]= bufferH;
    	Qmi8658_read_reg(AZ_L,&bufferL);
    	Qmi8658_read_reg(AZ_H,&bufferH);
        QMI8658AData[4]= bufferL;
    	QMI8658AData[5]= bufferH;

    	Qmi8658_read_reg(GX_L,&bufferL);
    	Qmi8658_read_reg(GX_H,&bufferH);
    	QMI8658ANGdata[0]= bufferL;
    	QMI8658ANGdata[1]= bufferH;
    	Qmi8658_read_reg(GY_L,&bufferL);
    	Qmi8658_read_reg(GY_H,&bufferH);
    	QMI8658ANGdata[2]= bufferL;
    	QMI8658ANGdata[3]= bufferH;
    	Qmi8658_read_reg(GZ_L,&bufferL);
    	Qmi8658_read_reg(GZ_H,&bufferH);
    	QMI8658ANGdata[4]= bufferL;
    	QMI8658ANGdata[5]= bufferH;

    	dataready = 0;
    }

}
/*uint16_t CalculateChecksum(uint8_t *data, uint8_t length)
{
    uint8_t checksum = 0;
    for (uint8_t i = 0; i < length; i++) {
        checksum += data[i];  // 累加数据位
    }
    checksum &= 0xFF;         // 取低8位（与0xFF按位与）
    return checksum;
}

void IMU_Send_ACC_Data(void)    //发送加速度
{
	int16_t IMU_Send_ACC[10];
uint8_t check=CalculateChecksum((uint8_t *)QMI8658AData, 6);
  IMU_Send_ACC[0]=(0x55); // 帧头
  IMU_Send_ACC[1]=(0x03); // 标识位
  IMU_Send_ACC[2]=(0x06); // 数据位长度(字节数)

  IMU_Send_ACC[3]=(QMI8658AData[0]);
  IMU_Send_ACC[4]=(QMI8658AData[1]);
  IMU_Send_ACC[5]=(QMI8658AData[2]);
  IMU_Send_ACC[6]=(QMI8658AData[3]);
  IMU_Send_ACC[7]=(QMI8658AData[4]);
  IMU_Send_ACC[8]=(QMI8658AData[5]);
  IMU_Send_ACC[9]=(check);

  IMU_Send_ACC[10]=(0xBB); // 帧尾
  UART_DMA_SendArray(IMU_Send_ACC, 11);
}
void IMU_Send_ANGV_Data(void)    //角速度
{
	int16_t IMU_Send_AGV[10];
	uint8_t check=CalculateChecksum(QMI8658ANGdata, 6);
  IMU_Send_AGV[0]=(0x55); // 帧头
  IMU_Send_AGV[1]=(0x04); // 标识位
  IMU_Send_AGV[2]=(0x06); // 数据位长度(字节数)

  IMU_Send_AGV[3]=(QMI8658ANGdata[0]);
  IMU_Send_AGV[4]=(QMI8658ANGdata[1]);
  IMU_Send_AGV[5]=(QMI8658ANGdata[2]);
  IMU_Send_AGV[6]=(QMI8658ANGdata[3]);
  IMU_Send_AGV[7]=(QMI8658ANGdata[4]);
  IMU_Send_AGV[8]=(QMI8658ANGdata[5]);
  IMU_Send_AGV[9]=(check);
  IMU_Send_AGV[10]=(0xBB); // 帧尾
  UART_DMA_SendArray(IMU_Send_AGV, 11);
}*/




