#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg_pins.h"
#include "cycfg_peripherals.h"
#include "imu.h"

cy_stc_scb_i2c_context_t scb1_i2c_context;
int16_t QMI8658AData[3];
int16_t QMI8658ANGdata[3];

static bool s_i2c_ready;
static bool s_qmi8658_online;
static uint8_t s_qmi8658_addr;
static uint8_t s_qmi8658_whoami;
static uint8_t s_qmi8658_last_error = QMI8658_ERR_NOT_READY;

static void qmi8658_set_error(uint8_t error)
{
    s_qmi8658_last_error = error;
    if (error != QMI8658_ERR_NONE)
    {
        s_qmi8658_online = false;
    }
}

void I2C_Init(void)
{
    cy_en_scb_i2c_status_t status = Cy_SCB_I2C_Init(scb_1_HW, &scb_1_config,
                                                    &scb1_i2c_context);

    if (status == CY_SCB_I2C_SUCCESS)
    {
        Cy_SCB_I2C_Enable(scb_1_HW);
        s_i2c_ready = true;
        s_qmi8658_last_error = QMI8658_ERR_NONE;
    }
    else
    {
        s_i2c_ready = false;
        qmi8658_set_error(QMI8658_ERR_I2C_INIT);
    }
}

static bool Qmi8658_write_reg_addr(uint8_t addr, uint8_t reg, uint8_t writeval)
{
    cy_en_scb_i2c_status_t status;
    uint32_t timeout = 100UL;
    bool started = false;

    if (!s_i2c_ready)
    {
        qmi8658_set_error(QMI8658_ERR_I2C_INIT);
        return false;
    }

    status = Cy_SCB_I2C_MasterSendStart(scb_1_HW, addr, CY_SCB_I2C_WRITE_XFER,
                                        timeout, &scb1_i2c_context);
    if ((status == CY_SCB_I2C_SUCCESS) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_NAK) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK))
    {
        started = true;
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterWriteByte(scb_1_HW, reg, timeout,
                                            &scb1_i2c_context);
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterWriteByte(scb_1_HW, writeval, timeout,
                                            &scb1_i2c_context);
    }

    if (started)
    {
        (void)Cy_SCB_I2C_MasterSendStop(scb_1_HW, timeout, &scb1_i2c_context);
    }

    if (status != CY_SCB_I2C_SUCCESS)
    {
        qmi8658_set_error(QMI8658_ERR_WRITE);
        return false;
    }

    return true;
}

bool Qmi8658_write_reg(uint8_t reg, uint8_t writeval)
{
    if (s_qmi8658_addr == 0U)
    {
        qmi8658_set_error(QMI8658_ERR_NOT_READY);
        return false;
    }

    return Qmi8658_write_reg_addr(s_qmi8658_addr, reg, writeval);
}

static bool Qmi8658_read_reg_addr(uint8_t addr, uint8_t reg, uint8_t *readval)
{
    cy_en_scb_i2c_status_t status;
    uint8_t buffer = 0;
    uint32_t timeout = 100UL;
    bool started = false;

    if (readval == NULL)
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    if (!s_i2c_ready)
    {
        qmi8658_set_error(QMI8658_ERR_I2C_INIT);
        return false;
    }

    status = Cy_SCB_I2C_MasterSendStart(scb_1_HW, addr, CY_SCB_I2C_WRITE_XFER,
                                        timeout, &scb1_i2c_context);
    if ((status == CY_SCB_I2C_SUCCESS) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_NAK) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK))
    {
        started = true;
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterWriteByte(scb_1_HW, reg, timeout,
                                            &scb1_i2c_context);
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterSendReStart(scb_1_HW, addr, CY_SCB_I2C_READ_XFER,
                                              timeout, &scb1_i2c_context);
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterReadByte(scb_1_HW, CY_SCB_I2C_NAK, &buffer,
                                           timeout, &scb1_i2c_context);
    }

    if (started)
    {
        (void)Cy_SCB_I2C_MasterSendStop(scb_1_HW, timeout, &scb1_i2c_context);
    }

    if (status != CY_SCB_I2C_SUCCESS)
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    *readval = buffer;
    return true;
}

bool Qmi8658_read_reg(uint8_t reg, uint8_t *readval)
{
    if (s_qmi8658_addr == 0U)
    {
        qmi8658_set_error(QMI8658_ERR_NOT_READY);
        return false;
    }

    return Qmi8658_read_reg_addr(s_qmi8658_addr, reg, readval);
}

static bool Qmi8658_read_axis(uint8_t low_reg, int16_t *value)
{
    uint8_t low = 0;
    uint8_t high = 0;

    if (value == NULL)
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    if (!Qmi8658_read_reg(low_reg, &low) ||
        !Qmi8658_read_reg((uint8_t)(low_reg + 1U), &high))
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    *value = (int16_t)(((uint16_t)high << 8) | low);
    return true;
}

bool Qmi8658_init(void)
{
    uint8_t id = 0;
    uint8_t ctrl7 = 0;
    const uint8_t addrs[] = {QMI8658A_ADDR, QMI8658B_ADDR};

    s_qmi8658_online = false;
    s_qmi8658_addr = 0U;
    s_qmi8658_whoami = 0U;

    if (!s_i2c_ready)
    {
        qmi8658_set_error(QMI8658_ERR_I2C_INIT);
        return false;
    }

    for (uint8_t i = 0; i < sizeof(addrs); i++)
    {
        uint8_t retry = 20U;

        while (retry > 0U)
        {
            if (Qmi8658_read_reg_addr(addrs[i], REG_WHO_AM_I, &id))
            {
                s_qmi8658_whoami = id;
                if (id == QMI8658_WHO_AM_I_EXPECTED)
                {
                    s_qmi8658_addr = addrs[i];
                    break;
                }
            }

            Cy_SysLib_Delay(20);
            retry--;
        }

        if (s_qmi8658_addr != 0U)
        {
            break;
        }
    }

    if (s_qmi8658_addr == 0U)
    {
        qmi8658_set_error((s_qmi8658_whoami == 0U) ? QMI8658_ERR_ADDR_NAK :
                                                    QMI8658_ERR_WHO_AM_I);
        return false;
    }

    if (!Qmi8658_write_reg(REG_RESET, 0xB0U))
    {
        return false;
    }
    Cy_SysLib_Delay(50);

    if (!Qmi8658_write_reg(REG_CTRL1, 0x40U) ||
        !Qmi8658_write_reg(REG_CTRL2, 0x95U) ||
        !Qmi8658_write_reg(REG_CTRL3, 0xD5U) ||
        !Qmi8658_write_reg(REG_CTRL7, 0x03U))
    {
        return false;
    }

    Cy_SysLib_Delay(10);
    if (!Qmi8658_read_reg(REG_CTRL7, &ctrl7) || ((ctrl7 & 0x03U) != 0x03U))
    {
        qmi8658_set_error(QMI8658_ERR_CTRL7);
        return false;
    }

    s_qmi8658_online = true;
    s_qmi8658_last_error = QMI8658_ERR_NONE;
    return true;
}

bool Qmi8658_Read_AccAndGry(void)
{
    uint8_t enabled = 0;
    int16_t acc[3];
    int16_t gyro[3];

    if (!s_qmi8658_online)
    {
        qmi8658_set_error(QMI8658_ERR_NOT_READY);
        return false;
    }

    if (!Qmi8658_read_reg(REG_CTRL7, &enabled) || ((enabled & 0x03U) != 0x03U))
    {
        qmi8658_set_error(QMI8658_ERR_CTRL7);
        return false;
    }

    if (!Qmi8658_read_axis(AX_L, &acc[0]) ||
        !Qmi8658_read_axis(AY_L, &acc[1]) ||
        !Qmi8658_read_axis(AZ_L, &acc[2]) ||
        !Qmi8658_read_axis(GX_L, &gyro[0]) ||
        !Qmi8658_read_axis(GY_L, &gyro[1]) ||
        !Qmi8658_read_axis(GZ_L, &gyro[2]))
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    QMI8658AData[0] = acc[0];
    QMI8658AData[1] = acc[1];
    QMI8658AData[2] = acc[2];

    QMI8658ANGdata[0] = gyro[0];
    QMI8658ANGdata[1] = gyro[1];
    QMI8658ANGdata[2] = gyro[2];

    s_qmi8658_last_error = QMI8658_ERR_NONE;
    return true;
}

bool Qmi8658_Is_Online(void)
{
    return s_qmi8658_online;
}

uint8_t Qmi8658_Get_Address(void)
{
    return s_qmi8658_addr;
}

uint8_t Qmi8658_Get_WhoAmI(void)
{
    return s_qmi8658_whoami;
}

uint8_t Qmi8658_Get_LastError(void)
{
    return s_qmi8658_last_error;
}
