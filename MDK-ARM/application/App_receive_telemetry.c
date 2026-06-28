#include "App_receive_telemetry.h"

static Telem_Data  telem_data = {0};
static Telem_Status telem_status = TELEM_TIMEOUT;
static uint8_t     telem_buf[TX_PLOAD_WIDTH];

/**
 * @brief 接收遥测数据
 *        无人机在收到控制包后立刻回传遥测，这里轮询等待
 */
Telem_Status App_Receive_Telemetry(void)
{
    uint8_t status;
    uint16_t timeout = 500; /* 最多等 500us（轮询 500 次） */

    /* 短暂轮询等待遥测到达 */
    do
    {
        status = Int_SI24R1_Read_Reg(STATUS);
        if (status & RX_DR)
            break;
    } while (--timeout);

    /* 没收到数据 */
    if (!(status & RX_DR))
    {
        Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, RX_DR | TX_DS | MAX_RT);
        telem_status = TELEM_TIMEOUT;
        return TELEM_TIMEOUT;
    }

    /* 读取 payload */
    Int_SI24R1_Read_Buf(SI24R1_READ_REG + RD_RX_PLOAD, telem_buf, TX_PLOAD_WIDTH);
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, RX_DR);
    Int_SI24R1_Write_Reg(FLUSH_RX, 0xff);

    /* 帧头校验 */
    if (telem_buf[0] != 'd' || telem_buf[1] != 'a' || telem_buf[2] != 't')
    {
        telem_status = TELEM_CRC_ERROR;
        return TELEM_CRC_ERROR;
    }

    /* 校验和 */
    uint32_t sum = 0;
    for (uint8_t i = 0; i < 13; i++)
    {
        sum += telem_buf[i];
    }
    uint32_t reci_sum = ((uint32_t)telem_buf[13] << 24)
                      | ((uint32_t)telem_buf[14] << 16)
                      | ((uint32_t)telem_buf[15] << 8)
                      |  (uint32_t)telem_buf[16];
    if (sum != reci_sum)
    {
        telem_status = TELEM_CRC_ERROR;
        return TELEM_CRC_ERROR;
    }

    /* 解析遥测数据 */
    telem_data.pitch        = (int16_t)((telem_buf[3]  << 8) | telem_buf[4]);
    telem_data.roll         = (int16_t)((telem_buf[5]  << 8) | telem_buf[6]);
    telem_data.yaw          = (int16_t)((telem_buf[7]  << 8) | telem_buf[8]);
    telem_data.altitude     = (uint16_t)((telem_buf[9] << 8) | telem_buf[10]);
    telem_data.flight_state = telem_buf[11];
    telem_data.errors       = telem_buf[12];

    telem_status = TELEM_OK;
    return TELEM_OK;
}

const Telem_Data *App_GetTelemetry(void)
{
    return &telem_data;
}

Telem_Status App_GetTelemStatus(void)
{
    return telem_status;
}
