#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
#include "imu.h"

cy_stc_scb_i2c_context_t scb1_i2c_context;
int16_t QMI8658AData[3];
int16_t QMI8658ANGdata[3];

void I2C_Init(void)
{
    Cy_SCB_I2C_Init(scb_1_HW, &scb_1_config, &scb1_i2c_context);
    Cy_SCB_I2C_Enable(scb_1_HW);
}

void Qmi8658_write_reg(uint8_t reg, uint8_t writeval)
{
    cy_en_scb_i2c_status_t status;
    uint32_t timeout = 100UL;

    status = Cy_SCB_I2C_MasterSendStart(SCB1, QMI8658A_ADDR, CY_SCB_I2C_WRITE_XFER,
                                        timeout, &scb1_i2c_context);
    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterWriteByte(SCB1, reg, timeout, &scb1_i2c_context);
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterWriteByte(SCB1, writeval, timeout, &scb1_i2c_context);
    }

    if ((status == CY_SCB_I2C_SUCCESS) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_NAK) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK))
    {
        (void)Cy_SCB_I2C_MasterSendStop(SCB1, timeout, &scb1_i2c_context);
    }
}

void Qmi8658_read_reg(uint8_t reg, uint8_t *readval)
{
    cy_en_scb_i2c_status_t status;
    uint8_t buffer = 0;
    uint32_t timeout = 100UL;

    status = Cy_SCB_I2C_MasterSendStart(SCB1, QMI8658A_ADDR, CY_SCB_I2C_WRITE_XFER,
                                        timeout, &scb1_i2c_context);
    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterWriteByte(SCB1, reg, timeout, &scb1_i2c_context);
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterSendReStart(SCB1, QMI8658A_ADDR, CY_SCB_I2C_READ_XFER,
                                              timeout, &scb1_i2c_context);
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterReadByte(SCB1, CY_SCB_I2C_NAK, &buffer,
                                           timeout, &scb1_i2c_context);
    }

    if ((status == CY_SCB_I2C_SUCCESS) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_NAK) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK))
    {
        status = Cy_SCB_I2C_MasterSendStop(SCB1, timeout, &scb1_i2c_context);
        if (status == CY_SCB_I2C_SUCCESS)
        {
            *readval = buffer;
        }
    }
}

static int16_t Qmi8658_read_axis(uint8_t low_reg)
{
    uint8_t low = 0;
    uint8_t high = 0;

    Qmi8658_read_reg(low_reg, &low);
    Qmi8658_read_reg((uint8_t)(low_reg + 1U), &high);

    return (int16_t)(((uint16_t)high << 8) | low);
}

void Qmi8658_init(void)
{
    uint8_t id = 0;
    uint8_t retry = 20;

    Qmi8658_read_reg(REG_WHO_AM_I, &id);
    while ((id != 0x05U) && (retry > 0U))
    {
        Cy_SysLib_Delay(50);
        Qmi8658_read_reg(REG_WHO_AM_I, &id);
        retry--;
    }

    if (id != 0x05U)
    {
        return;
    }

    Qmi8658_write_reg(REG_RESET, 0xB0U);
    Cy_SysLib_Delay(10);

    Qmi8658_write_reg(REG_CTRL1, 0x40U);
    Qmi8658_write_reg(REG_CTRL2, 0x95U);
    Qmi8658_write_reg(REG_CTRL3, 0xD5U);
    Qmi8658_write_reg(REG_CTRL7, 0x03U);
}

void Qmi8658_Read_AccAndGry(void)
{
    uint8_t enabled = 0;

    Qmi8658_read_reg(REG_CTRL7, &enabled);
    if (enabled != 0x03U)
    {
        return;
    }

    QMI8658AData[0] = Qmi8658_read_axis(AX_L);
    QMI8658AData[1] = Qmi8658_read_axis(AY_L);
    QMI8658AData[2] = Qmi8658_read_axis(AZ_L);

    QMI8658ANGdata[0] = Qmi8658_read_axis(GX_L);
    QMI8658ANGdata[1] = Qmi8658_read_axis(GY_L);
    QMI8658ANGdata[2] = Qmi8658_read_axis(GZ_L);
}
