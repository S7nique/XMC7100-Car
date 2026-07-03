/*
 * imu.h
 *
 *  Created on: 2025年7月7日
 *      Author: admin
 */

#ifndef IMU_H_
#define IMU_H_

#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
extern void I2C_Init(void);
extern void Qmi8658_write_reg(uint8_t reg,uint8_t writeval);
extern void Qmi8658_read_reg(uint8_t reg,uint8_t *readval);
extern void Qmi8658_init(void);
extern void Qmi8658_Read_AccAndGry(void);

extern int16_t QMI8658AData[3];
extern int16_t QMI8658ANGdata[3];
#define QMI8658A_ADDR 0x6A
#define REG_WHO_AM_I 0x00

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
