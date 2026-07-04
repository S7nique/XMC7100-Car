/*
 * imu.h
 *
 *  Created on: 2025年7月7日
 *      Author: admin
 */

#ifndef IMU_H_
#define IMU_H_

#include <stdbool.h>
#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
extern void I2C_Init(void);
extern bool Qmi8658_write_reg(uint8_t reg, uint8_t writeval);
extern bool Qmi8658_read_reg(uint8_t reg, uint8_t *readval);
extern bool Qmi8658_init(void);
extern bool Qmi8658_Read_AccAndGry(void);
extern bool Qmi8658_Is_Online(void);
extern uint8_t Qmi8658_Get_Address(void);
extern uint8_t Qmi8658_Get_WhoAmI(void);
extern uint8_t Qmi8658_Get_LastError(void);
extern uint8_t Qmi8658_Get_ZeroSampleCount(void);
extern void Qmi8658_Fill_Diag_Payload(uint8_t *payload, uint8_t len);

extern int16_t QMI8658AData[3];
extern int16_t QMI8658ANGdata[3];
#define QMI8658A_ADDR 0x6A
#define QMI8658B_ADDR 0x6B
#define QMI8658_WHO_AM_I_EXPECTED 0x05U

#define QMI8658_ERR_NONE          0x00U
#define QMI8658_ERR_I2C_INIT      0x01U
#define QMI8658_ERR_ADDR_NAK      0x02U
#define QMI8658_ERR_WHO_AM_I      0x03U
#define QMI8658_ERR_WRITE         0x04U
#define QMI8658_ERR_CTRL7         0x05U
#define QMI8658_ERR_READ          0x06U
#define QMI8658_ERR_NOT_READY     0x07U
#define QMI8658_ERR_ZERO_SAMPLE   0x08U
#define QMI8658_ERR_CTRL_VERIFY   0x09U

#define REG_WHO_AM_I 0x00

#define REG_STATUS0 0x2E
#define REG_STATUS1 0x2F

#define REG_RESET 0x60
#define REG_CTRL1 0x02
#define REG_CTRL2 0x03
#define REG_CTRL3 0x04
#define REG_CTRL5 0x06
#define REG_CTRL7 0x08
#define REG_CTRL8 0x09
#define REG_CTRL9 0x0A

#define AX_L 0x35
#define AX_H 0x36
#define AY_L 0x37
#define AY_H 0x38
#define AZ_L 0x39
#define AZ_H 0x3A

#define GX_L 0x3B
#define GX_H 0x3C
#define GY_L 0x3D
#define GY_H 0x3E
#define GZ_L 0x3F
#define GZ_H 0x40

#define REG_SENSOR_DATA 0x33   // SENSOR DATA BASE ADDRESS

//extern int16_t QMI8658AData[6];






#endif /* IMU_H_ */
