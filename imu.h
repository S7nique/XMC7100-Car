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
extern void I2C_Init();
extern void Qmi8658_write_reg(uint8_t reg,uint8_t writeval);
extern void Qmi8658_read_reg(uint8_t reg,uint8_t *readval);
extern void Qmi8658_init();
extern void Qmi8658_Read_AccAndGry();

extern int16_t QMI8658AData[6];
extern int16_t QMI8658ANGdata[6];
#define QMI8658A_ADDR 0x6A
#define REG_WHO_AM_I 0x00

#define REG_RESET 0x96
#define REG_CTRL1 0x02
#define REG_CTRL2 0x03
#define REG_CTRL3 0x04
#define REG_CTRL5 0x06
#define REG_CTRL7 0x08
#define REG_CTRL8 0x09
#define REG_CTRL9 0x10

#define AX_L 0x53
#define AX_H 0x54
#define AY_L 0x55
#define AY_H 0x56
#define AZ_L 0x57
#define AZ_H 0x58

#define GX_L 0x59
#define GX_H 0x60
#define GY_L 0x61
#define GY_H 0x62
#define GZ_L 0x63
#define GZ_H 0x64

#define REG_SENSOR_DATA 0x51   //SENSOR DATA BASE ADDRESS

//extern int16_t QMI8658AData[6];






#endif /* IMU_H_ */
