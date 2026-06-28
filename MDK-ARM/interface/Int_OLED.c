#include "Int_OLED.h"

/* ========== 6x8 ASCII 字体 ========== */
static const uint8_t F6x8[][6] = {
    {0x00,0x00,0x00,0x00,0x00,0x00}, /*   */
    {0x00,0x00,0x00,0x4F,0x00,0x00}, /* ! */
    {0x00,0x00,0x07,0x00,0x07,0x00}, /* " */
    {0x00,0x14,0x7F,0x14,0x7F,0x14}, /* # */
    {0x00,0x24,0x2A,0x7F,0x2A,0x12}, /* $ */
    {0x00,0x23,0x13,0x08,0x64,0x62}, /* % */
    {0x00,0x36,0x49,0x55,0x22,0x50}, /* & */
    {0x00,0x00,0x05,0x03,0x00,0x00}, /* ' */
    {0x00,0x00,0x1C,0x22,0x41,0x00}, /* ( */
    {0x00,0x00,0x41,0x22,0x1C,0x00}, /* ) */
    {0x00,0x08,0x2A,0x1C,0x2A,0x08}, /* * */
    {0x00,0x08,0x08,0x3E,0x08,0x08}, /* + */
    {0x00,0x00,0x50,0x30,0x00,0x00}, /* , */
    {0x00,0x08,0x08,0x08,0x08,0x08}, /* - */
    {0x00,0x00,0x60,0x60,0x00,0x00}, /* . */
    {0x00,0x20,0x10,0x08,0x04,0x02}, /* / */
    {0x00,0x3E,0x51,0x49,0x45,0x3E}, /* 0 */
    {0x00,0x00,0x42,0x7F,0x40,0x00}, /* 1 */
    {0x00,0x42,0x61,0x51,0x49,0x46}, /* 2 */
    {0x00,0x21,0x41,0x45,0x4B,0x31}, /* 3 */
    {0x00,0x18,0x14,0x12,0x7F,0x10}, /* 4 */
    {0x00,0x27,0x45,0x45,0x45,0x39}, /* 5 */
    {0x00,0x3C,0x4A,0x49,0x49,0x30}, /* 6 */
    {0x00,0x01,0x71,0x09,0x05,0x03}, /* 7 */
    {0x00,0x36,0x49,0x49,0x49,0x36}, /* 8 */
    {0x00,0x06,0x49,0x49,0x29,0x1E}, /* 9 */
    {0x00,0x00,0x36,0x36,0x00,0x00}, /* : */
    {0x00,0x00,0x56,0x36,0x00,0x00}, /* ; */
    {0x00,0x00,0x08,0x14,0x22,0x41}, /* < */
    {0x00,0x14,0x14,0x14,0x14,0x14}, /* = */
    {0x00,0x41,0x22,0x14,0x08,0x00}, /* > */
    {0x00,0x02,0x01,0x51,0x09,0x06}, /* ? */
    {0x00,0x32,0x49,0x79,0x41,0x3E}, /* @ */
    {0x00,0x7E,0x11,0x11,0x11,0x7E}, /* A */
    {0x00,0x7F,0x49,0x49,0x49,0x36}, /* B */
    {0x00,0x3E,0x41,0x41,0x41,0x22}, /* C */
    {0x00,0x7F,0x41,0x41,0x22,0x1C}, /* D */
    {0x00,0x7F,0x49,0x49,0x49,0x41}, /* E */
    {0x00,0x7F,0x09,0x09,0x01,0x01}, /* F */
    {0x00,0x3E,0x41,0x41,0x51,0x32}, /* G */
    {0x00,0x7F,0x08,0x08,0x08,0x7F}, /* H */
    {0x00,0x00,0x41,0x7F,0x41,0x00}, /* I */
    {0x00,0x20,0x40,0x41,0x3F,0x01}, /* J */
    {0x00,0x7F,0x08,0x14,0x22,0x41}, /* K */
    {0x00,0x7F,0x40,0x40,0x40,0x40}, /* L */
    {0x00,0x7F,0x02,0x04,0x02,0x7F}, /* M */
    {0x00,0x7F,0x04,0x08,0x10,0x7F}, /* N */
    {0x00,0x3E,0x41,0x41,0x41,0x3E}, /* O */
    {0x00,0x7F,0x09,0x09,0x09,0x06}, /* P */
    {0x00,0x3E,0x41,0x51,0x21,0x5E}, /* Q */
    {0x00,0x7F,0x09,0x19,0x29,0x46}, /* R */
    {0x00,0x46,0x49,0x49,0x49,0x31}, /* S */
    {0x00,0x01,0x01,0x7F,0x01,0x01}, /* T */
    {0x00,0x3F,0x40,0x40,0x40,0x3F}, /* U */
    {0x00,0x1F,0x20,0x40,0x20,0x1F}, /* V */
    {0x00,0x7F,0x20,0x18,0x20,0x7F}, /* W */
    {0x00,0x63,0x14,0x08,0x14,0x63}, /* X */
    {0x00,0x03,0x04,0x78,0x04,0x03}, /* Y */
    {0x00,0x61,0x51,0x49,0x45,0x43}, /* Z */
};

/* ========== 帧缓冲 128×64 = 1024 字节 ========== */
static uint8_t OLED_Buf[OLED_WIDTH * OLED_PAGES];

/* ========== 软件 I2C：用 GPIO 翻转模拟 SCL/SDA 时序 ========== */

#define SCL_H()  HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_SET)
#define SCL_L()  HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_RESET)
#define SDA_H()  HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_SET)
#define SDA_L()  HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_RESET)
#define SDA_RD() HAL_GPIO_ReadPin(OLED_SDA_PORT, OLED_SDA_PIN)

static void I2C_Delay(void)
{
    /* 约 5us，满足 SSD1306 标准模式 (100kHz) */
    for (volatile uint8_t i = 0; i < 30; i++) { __NOP(); }
}

static void I2C_Start(void)
{
    SDA_H(); I2C_Delay();
    SCL_H(); I2C_Delay();
    SDA_L(); I2C_Delay();
    SCL_L(); I2C_Delay();
}

static void I2C_Stop(void)
{
    SDA_L(); I2C_Delay();
    SCL_H(); I2C_Delay();
    SDA_H(); I2C_Delay();
}

static uint8_t I2C_WriteByte(uint8_t byte)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        if (byte & 0x80)
            SDA_H();
        else
            SDA_L();
        I2C_Delay();
        SCL_H(); I2C_Delay();
        SCL_L();
        byte <<= 1;
    }
    /* 读 ACK */
    SDA_H();
    I2C_Delay();
    SCL_H(); I2C_Delay();
    uint8_t ack = SDA_RD();
    SCL_L(); I2C_Delay();
    return ack; /* 0 = ACK, 1 = NACK */
}

/* ========== SSD1306 写命令/数据 ========== */

static void OLED_WriteCmd(uint8_t cmd)
{
    I2C_Start();
    I2C_WriteByte(OLED_ADDR);
    I2C_WriteByte(0x00); /* 控制字节：后面是命令 */
    I2C_WriteByte(cmd);
    I2C_Stop();
}

static void OLED_WriteDataBuf(const uint8_t *data, uint16_t len)
{
    I2C_Start();
    I2C_WriteByte(OLED_ADDR);
    I2C_WriteByte(0x40); /* 控制字节：后面是数据 */
    while (len--)
    {
        I2C_WriteByte(*data++);
    }
    I2C_Stop();
}

/* ========== GPIO 初始化 ========== */

static void OLED_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();

    gpio.Mode  = GPIO_MODE_OUTPUT_OD; /* 开漏输出，模拟 I2C */
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;

    gpio.Pin = OLED_SCL_PIN;
    HAL_GPIO_Init(OLED_SCL_PORT, &gpio);

    gpio.Pin = OLED_SDA_PIN;
    HAL_GPIO_Init(OLED_SDA_PORT, &gpio);

    SCL_H();
    SDA_H();
}

/* ========== 初始化 ========== */

void Int_OLED_Init(void)
{
    OLED_GPIO_Init();
    vTaskDelay(100);

    /* SSD1306 初始化序列 */
    OLED_WriteCmd(0xAE); /* 关闭显示 */
    OLED_WriteCmd(0xD5); OLED_WriteCmd(0x80); /* OSC 频率 */
    OLED_WriteCmd(0xA8); OLED_WriteCmd(0x3F); /* 多路复用 64 */
    OLED_WriteCmd(0xD3); OLED_WriteCmd(0x00); /* 偏移 0 */
    OLED_WriteCmd(0x40); /* 起始行 0 */
    OLED_WriteCmd(0x8D); OLED_WriteCmd(0x14); /* 电荷泵 */
    OLED_WriteCmd(0x20); OLED_WriteCmd(0x00); /* 水平寻址 */
    OLED_WriteCmd(0xA1); /* 段重映射 */
    OLED_WriteCmd(0xC8); /* COM 扫描方向 */
    OLED_WriteCmd(0xDA); OLED_WriteCmd(0x12); /* COM 引脚 */
    OLED_WriteCmd(0x81); OLED_WriteCmd(0xCF); /* 对比度 */
    OLED_WriteCmd(0xD9); OLED_WriteCmd(0xF1); /* 预充周期 */
    OLED_WriteCmd(0xDB); OLED_WriteCmd(0x40); /* VCOMH */
    OLED_WriteCmd(0xA4); /* 全屏点亮关 */
    OLED_WriteCmd(0xA6); /* 正常显示 */
    OLED_WriteCmd(0xAF); /* 开启显示 */

    Int_OLED_Clear();
    Int_OLED_Refresh();
}

/* ========== 清屏 ========== */

void Int_OLED_Clear(void)
{
    memset(OLED_Buf, 0, sizeof(OLED_Buf));
}

/* ========== 刷新 ========== */

void Int_OLED_Refresh(void)
{
    for (uint8_t page = 0; page < OLED_PAGES; page++)
    {
        OLED_WriteCmd(0xB0 + page);  /* 设置页地址 */
        OLED_WriteCmd(0x00);         /* 列低 4 位 */
        OLED_WriteCmd(0x10);         /* 列高 4 位 */
        OLED_WriteDataBuf(&OLED_Buf[page * OLED_WIDTH], OLED_WIDTH);
    }
}

/* ========== 显示字符串 (6×8 字体) ========== */

void Int_OLED_ShowString(uint8_t x, uint8_t y, const char *str)
{
    while (*str)
    {
        if (x > OLED_WIDTH - 6) { x = 0; y++; }
        if (y >= OLED_PAGES) break;

        uint8_t idx;
        char c = *str;
        if (c >= 'a' && c <= 'z') c -= 0x20; /* 小写转大写 */
        if (c < 0x20 || c > 0x5F) idx = 0;
        else idx = c - 0x20;

        for (uint8_t i = 0; i < 6; i++)
        {
            OLED_Buf[y * OLED_WIDTH + x + i] = F6x8[idx][i];
        }
        x += 6;
        str++;
    }
}

/* ========== 显示整数 ========== */

void Int_OLED_ShowNum(uint8_t x, uint8_t y, int32_t num, uint8_t len)
{
    char buf[12];
    uint8_t pos = len;
    uint8_t neg = (num < 0);
    uint32_t n  = neg ? (uint32_t)(-num) : (uint32_t)num;

    buf[pos] = '\0';
    do {
        buf[--pos] = '0' + (n % 10);
        n /= 10;
    } while (pos > (neg ? 1 : 0));

    if (neg) buf[--pos] = '-';

    /* 前导空格补齐 */
    while (pos > 0) buf[--pos] = ' ';

    Int_OLED_ShowString(x, y, buf);
}

/* ========== 显示浮点数 (1 位小数) ========== */

void Int_OLED_ShowFloat(uint8_t x, uint8_t y, float num, uint8_t intLen, uint8_t decLen)
{
    char buf[16] = {0};
    uint8_t pos = 0;

    if (num < 0) { buf[pos++] = '-'; num = -num; }

    int32_t intPart = (int32_t)num;
    int32_t decPart = (int32_t)((num - (float)intPart) * 10.0f + 0.5f);
    if (decPart >= 10) { decPart = 0; intPart++; }

    /* 整数部分 */
    char tmp[8]; uint8_t d = 0;
    if (intPart == 0) tmp[d++] = '0';
    else { while (intPart) { tmp[d++] = '0' + (intPart % 10); intPart /= 10; } }
    while (d--) buf[pos++] = tmp[d];

    buf[pos++] = '.';
    buf[pos++] = '0' + decPart;

    /* 前导空格补齐 */
    uint8_t total = (buf[0] == '-' ? 1 : 0) + intLen + 1 + decLen;
    if (pos < total)
    {
        uint8_t shift = total - pos;
        for (int8_t i = pos; i >= 0; i--) buf[i + shift] = buf[i];
        for (uint8_t i = 0; i < shift; i++) buf[i] = ' ';
    }

    buf[pos + (total > pos ? total - pos : 0)] = '\0';
    Int_OLED_ShowString(x, y, buf);
}
