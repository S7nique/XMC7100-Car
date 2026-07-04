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
static uint8_t s_qmi8658_ctrl1;
static uint8_t s_qmi8658_ctrl2;
static uint8_t s_qmi8658_ctrl3;
static uint8_t s_qmi8658_ctrl5;
static uint8_t s_qmi8658_ctrl7;
static uint8_t s_qmi8658_status0;
static uint8_t s_qmi8658_status1;
static uint8_t s_qmi8658_zero_samples;
static uint8_t s_qmi8658_last_raw[12];

#define QMI8658_ZERO_SAMPLE_LIMIT  5U
#define QMI8658_CTRL1_VALUE        0x60U
#define QMI8658_CTRL2_VALUE        0x23U
#define QMI8658_CTRL3_VALUE        0x53U
#define QMI8658_CTRL5_VALUE        0x11U
#define QMI8658_CTRL7_VALUE        0x03U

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

static bool Qmi8658_read_regs(uint8_t start_reg, uint8_t *buffer, uint8_t len)
{
    cy_en_scb_i2c_status_t status;
    uint32_t timeout = 100UL;
    bool started = false;

    if ((buffer == NULL) || (len == 0U))
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    if (!s_i2c_ready || (s_qmi8658_addr == 0U))
    {
        qmi8658_set_error(QMI8658_ERR_NOT_READY);
        return false;
    }

    status = Cy_SCB_I2C_MasterSendStart(scb_1_HW, s_qmi8658_addr,
                                        CY_SCB_I2C_WRITE_XFER, timeout,
                                        &scb1_i2c_context);
    if ((status == CY_SCB_I2C_SUCCESS) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_NAK) ||
        (status == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK))
    {
        started = true;
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterWriteByte(scb_1_HW, start_reg, timeout,
                                            &scb1_i2c_context);
    }

    if (status == CY_SCB_I2C_SUCCESS)
    {
        status = Cy_SCB_I2C_MasterSendReStart(scb_1_HW, s_qmi8658_addr,
                                              CY_SCB_I2C_READ_XFER, timeout,
                                              &scb1_i2c_context);
    }

    for (uint8_t i = 0; (i < len) && (status == CY_SCB_I2C_SUCCESS); i++)
    {
        uint32_t ack = (i + 1U < len) ? CY_SCB_I2C_ACK : CY_SCB_I2C_NAK;
        status = Cy_SCB_I2C_MasterReadByte(scb_1_HW, ack, &buffer[i],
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

    return true;
}

static bool qmi8658_raw_all_zero(const uint8_t *raw, uint8_t len)
{
    if (raw == NULL)
    {
        return true;
    }

    for (uint8_t i = 0; i < len; i++)
    {
        if (raw[i] != 0U)
        {
            return false;
        }
    }

    return true;
}

static bool Qmi8658_read_regs_fallback(uint8_t start_reg, uint8_t *buffer, uint8_t len)
{
    if ((buffer == NULL) || (len == 0U))
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    for (uint8_t i = 0; i < len; i++)
    {
        if (!Qmi8658_read_reg((uint8_t)(start_reg + i), &buffer[i]))
        {
            qmi8658_set_error(QMI8658_ERR_READ);
            return false;
        }
    }

    return true;
}

static void qmi8658_update_data_from_raw(const uint8_t *raw)
{
    QMI8658AData[0] = (int16_t)(((uint16_t)raw[1] << 8) | raw[0]);
    QMI8658AData[1] = (int16_t)(((uint16_t)raw[3] << 8) | raw[2]);
    QMI8658AData[2] = (int16_t)(((uint16_t)raw[5] << 8) | raw[4]);

    QMI8658ANGdata[0] = (int16_t)(((uint16_t)raw[7] << 8) | raw[6]);
    QMI8658ANGdata[1] = (int16_t)(((uint16_t)raw[9] << 8) | raw[8]);
    QMI8658ANGdata[2] = (int16_t)(((uint16_t)raw[11] << 8) | raw[10]);
}

bool Qmi8658_init(void)
{
    uint8_t id = 0;
    uint8_t ctrl7 = 0;
    const uint8_t addrs[] = {QMI8658A_ADDR, QMI8658B_ADDR};

    s_qmi8658_online = false;
    s_qmi8658_addr = 0U;
    s_qmi8658_whoami = 0U;
    s_qmi8658_ctrl1 = 0U;
    s_qmi8658_ctrl2 = 0U;
    s_qmi8658_ctrl3 = 0U;
    s_qmi8658_ctrl5 = 0U;
    s_qmi8658_ctrl7 = 0U;
    s_qmi8658_status0 = 0U;
    s_qmi8658_status1 = 0U;
    s_qmi8658_zero_samples = 0U;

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
    Cy_SysLib_Delay(100);

    if (!Qmi8658_write_reg(REG_CTRL1, QMI8658_CTRL1_VALUE) ||
        !Qmi8658_write_reg(REG_CTRL2, QMI8658_CTRL2_VALUE) ||
        !Qmi8658_write_reg(REG_CTRL3, QMI8658_CTRL3_VALUE) ||
        !Qmi8658_write_reg(REG_CTRL5, QMI8658_CTRL5_VALUE) ||
        !Qmi8658_write_reg(REG_CTRL7, QMI8658_CTRL7_VALUE))
    {
        return false;
    }

    Cy_SysLib_Delay(100);
    if (!Qmi8658_read_reg(REG_CTRL1, &s_qmi8658_ctrl1) ||
        !Qmi8658_read_reg(REG_CTRL2, &s_qmi8658_ctrl2) ||
        !Qmi8658_read_reg(REG_CTRL3, &s_qmi8658_ctrl3) ||
        !Qmi8658_read_reg(REG_CTRL5, &s_qmi8658_ctrl5) ||
        !Qmi8658_read_reg(REG_CTRL7, &s_qmi8658_ctrl7))
    {
        return false;
    }

    ctrl7 = s_qmi8658_ctrl7;
    if ((s_qmi8658_ctrl1 != QMI8658_CTRL1_VALUE) ||
        (s_qmi8658_ctrl2 != QMI8658_CTRL2_VALUE) ||
        (s_qmi8658_ctrl3 != QMI8658_CTRL3_VALUE) ||
        (s_qmi8658_ctrl5 != QMI8658_CTRL5_VALUE) ||
        (s_qmi8658_ctrl7 != QMI8658_CTRL7_VALUE))
    {
        qmi8658_set_error(QMI8658_ERR_CTRL_VERIFY);
        return false;
    }

    if ((ctrl7 & 0x03U) != 0x03U)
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
    uint8_t raw[12];
    uint8_t fallback_raw[12];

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
    s_qmi8658_ctrl7 = enabled;

    if (!Qmi8658_read_reg(REG_STATUS0, &s_qmi8658_status0) ||
        !Qmi8658_read_reg(REG_STATUS1, &s_qmi8658_status1))
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    if (!Qmi8658_read_regs(AX_L, raw, sizeof(raw)))
    {
        qmi8658_set_error(QMI8658_ERR_READ);
        return false;
    }

    if (qmi8658_raw_all_zero(raw, sizeof(raw)))
    {
        if (!Qmi8658_read_regs_fallback(AX_L, fallback_raw, sizeof(fallback_raw)))
        {
            qmi8658_set_error(QMI8658_ERR_READ);
            return false;
        }

        if (!qmi8658_raw_all_zero(fallback_raw, sizeof(fallback_raw)))
        {
            for (uint8_t i = 0; i < sizeof(raw); i++)
            {
                raw[i] = fallback_raw[i];
            }
        }
    }

    for (uint8_t i = 0; i < sizeof(raw); i++)
    {
        s_qmi8658_last_raw[i] = raw[i];
    }

    qmi8658_update_data_from_raw(raw);

    if ((QMI8658AData[0] == 0) && (QMI8658AData[1] == 0) &&
        (QMI8658AData[2] == 0) && (QMI8658ANGdata[0] == 0) &&
        (QMI8658ANGdata[1] == 0) && (QMI8658ANGdata[2] == 0))
    {
        if (s_qmi8658_zero_samples < 255U)
        {
            s_qmi8658_zero_samples++;
        }

        if (s_qmi8658_zero_samples >= QMI8658_ZERO_SAMPLE_LIMIT)
        {
            s_qmi8658_last_error = QMI8658_ERR_ZERO_SAMPLE;
            return false;
        }
    }
    else
    {
        s_qmi8658_zero_samples = 0U;
        s_qmi8658_last_error = QMI8658_ERR_NONE;
    }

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

uint8_t Qmi8658_Get_ZeroSampleCount(void)
{
    return s_qmi8658_zero_samples;
}

void Qmi8658_Fill_Diag_Payload(uint8_t *payload, uint8_t len)
{
    if ((payload == NULL) || (len < 16U))
    {
        return;
    }

    payload[0] = 0x02U;
    payload[1] = s_qmi8658_ctrl1;
    payload[2] = s_qmi8658_ctrl2;
    payload[3] = s_qmi8658_ctrl3;
    payload[4] = s_qmi8658_ctrl5;
    payload[5] = s_qmi8658_ctrl7;
    payload[6] = s_qmi8658_status0;
    payload[7] = s_qmi8658_status1;
    payload[8] = s_qmi8658_last_raw[0];
    payload[9] = s_qmi8658_last_raw[1];
    payload[10] = s_qmi8658_last_raw[2];
    payload[11] = s_qmi8658_last_raw[3];
    payload[12] = s_qmi8658_last_raw[4];
    payload[13] = s_qmi8658_last_raw[5];
    payload[14] = s_qmi8658_zero_samples;
    payload[15] = s_qmi8658_last_error;
}
