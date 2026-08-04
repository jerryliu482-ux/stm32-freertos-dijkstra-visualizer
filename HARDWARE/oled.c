#include "oled.h"
#include "oledfont.h"
#include "stm32f10x.h"

// Screen buffer
static uint8_t OLED_GRAM[128][8];

// Delay function for I2C simulation
static void OLED_Delay(uint32_t count)
{
    for(; count > 0; count--);
}

//---------------I2C Software Simulation---------------
static void I2C_Start(void)//I2C起始信号
{
    OLED_SDA_Set();
    OLED_SCL_Set();
    OLED_Delay(1);
    OLED_SDA_Clr();
    OLED_Delay(1);
    OLED_SCL_Clr();
}

static void I2C_Stop(void)//I2C停止信号
{
    OLED_SCL_Clr();
    OLED_SDA_Clr();
    OLED_Delay(1);
    OLED_SCL_Set();
    OLED_SDA_Set();
    OLED_Delay(1);
}

static void I2C_Wait_Ack(void)//等待从机应答
{
    uint8_t ucErrTime = 0;
    OLED_SDA_Set();
    OLED_Delay(1);
    OLED_SCL_Set();
    OLED_Delay(1);
    while (OLED_SDA_Read())//检测SDA低电平
    {
        ucErrTime++;
        if (ucErrTime > 250)
        {
            I2C_Stop();
            return;
        }
    }
    OLED_SCL_Clr();
}

static void I2C_Send_Byte(uint8_t dat)//发送单字节
{
    uint8_t i;
    OLED_SCL_Clr();
    for (i = 0; i < 8; i++)
    {
        if ((dat & 0x80) >> 7)
            OLED_SDA_Set();
        else
            OLED_SDA_Clr();
        dat <<= 1;
        OLED_Delay(1);
        OLED_SCL_Set();
        OLED_Delay(1);
        OLED_SCL_Clr();
        OLED_Delay(1);
    }
}

static void OLED_WR_Byte(uint8_t dat, uint8_t cmd)//封装完整的I2C传输流程
    //向SSD1306写入数据或者命令(cmd为1时表示数据，cmd为2时表示命令)
{
    I2C_Start();
    I2C_Send_Byte(0x78); // Slave address
    I2C_Wait_Ack();
    if (cmd == OLED_DATA)
        I2C_Send_Byte(0x40);
    else
        I2C_Send_Byte(0x00);
    I2C_Wait_Ack();
    I2C_Send_Byte(dat);
    I2C_Wait_Ack();
    I2C_Stop();
}

void OLED_Refresh_Gram(void)
{
    uint8_t i, n;
    for (i = 0; i < 8; i++)//遍历8页
    {
        OLED_WR_Byte(0xb0 + i, OLED_CMD); // 页起始地址
        OLED_WR_Byte(0x00, OLED_CMD);     // 列地址低4位Set display position - column low address
        OLED_WR_Byte(0x10, OLED_CMD);     // 列地址高四位Set display position - column high address
         //连续数据写入       
        I2C_Start();
        I2C_Send_Byte(0x78);//设备地址
        I2C_Wait_Ack();
        I2C_Send_Byte(0x40);//连续数据模式 oled控制器会自动递增列地址
        I2C_Wait_Ack();
        for (n = 0; n < 128; n++)
        {
            I2C_Send_Byte(OLED_GRAM[n][i]);
            I2C_Wait_Ack();
        }//一次发送整页128字节数据
        I2C_Stop();
    }
}//将STM32内存中的显存缓冲区(OLED_GRAM)内容传输到OLED控制器的GDDRAM中，实现屏幕更新。

//全屏刷新数据量128*8=1024字节 I2c(100khz)传输时间100ms左右 视觉上无完整刷新


void OLED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(OLED_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin = OLED_SCL_PIN | OLED_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // Push-pull output
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(OLED_SCL_PORT, &GPIO_InitStructure);
    
    OLED_SCL_Set();
    OLED_SDA_Set();

    OLED_WR_Byte(0xAE, OLED_CMD); //关闭显示
	OLED_WR_Byte(0x00, OLED_CMD); //---set low column address
	OLED_WR_Byte(0x10, OLED_CMD); //---set high column address
	OLED_WR_Byte(0x40, OLED_CMD); //--set start line address  Set Mapping RAM Display Start Line (0x00~0x3F)
	OLED_WR_Byte(0x81, OLED_CMD); //设置对比度--set contrast control register
	OLED_WR_Byte(0xCF, OLED_CMD); // Set SEG Output Current Brightness
	OLED_WR_Byte(0xA1, OLED_CMD); //列--Set SEG/Column Mapping     0xa0左右反置 0xa1正常
	OLED_WR_Byte(0xC8, OLED_CMD); //行 Set COM/Row Scan Direction   0xc0上下反置 0xc8正常
	OLED_WR_Byte(0xA6, OLED_CMD); //--set normal display
	OLED_WR_Byte(0xA8, OLED_CMD); //--set multiplex ratio(1 to 64)
	OLED_WR_Byte(0x3f, OLED_CMD); //--1/64 duty
	OLED_WR_Byte(0xD3, OLED_CMD); //-set display offset	Shift Mapping RAM Counter
	OLED_WR_Byte(0x00, OLED_CMD); //-not offset
	OLED_WR_Byte(0xd5, OLED_CMD); //--set display clock divide ratio/oscillator frequency
	OLED_WR_Byte(0x80, OLED_CMD); //--set divide ratio, Set Clock as 100 Frames/Sec
	OLED_WR_Byte(0xD9, OLED_CMD); //--set pre-charge period
	OLED_WR_Byte(0xF1, OLED_CMD); //Set Pre-Charge as 15 Clocks & Discharge as 1 Clock
	OLED_WR_Byte(0xDA, OLED_CMD); //--set com pins hardware configuration
	OLED_WR_Byte(0x12, OLED_CMD);
	OLED_WR_Byte(0xDB, OLED_CMD); //--set vcomh
	OLED_WR_Byte(0x40, OLED_CMD); //Set VCOM Deselect Level
	OLED_WR_Byte(0x20, OLED_CMD); //-Set Page Addressing Mode (0x00/0x01/0x02)
	OLED_WR_Byte(0x02, OLED_CMD); //页面寻址模式
	OLED_WR_Byte(0x8D, OLED_CMD); //--电荷泵set Charge Pump enable/disable
	OLED_WR_Byte(0x14, OLED_CMD); //--set(0x14) enable
	OLED_WR_Byte(0xA4, OLED_CMD); // Disable Entire Display On (0xa4/0xa5)
	OLED_WR_Byte(0xA6, OLED_CMD); // Disable Inverse Display On (0xa6/a7) 
	OLED_WR_Byte(0xAF, OLED_CMD); //--开启显示
	
	OLED_Clear();
}

void OLED_Clear(void)//清屏
{
    uint8_t i, j;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 128; j++)
            OLED_GRAM[j][i] = 0;
    OLED_Refresh_Gram();
}

void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t)//绘制单个像素点
{
	uint8_t pos, bx, temp = 0;
	if (x > 127 || y > 63) return;//OLED 128 *64
	pos = 7 - y / 8;
	bx = y % 8;//x,y转换为显存位置
	temp = 1 << bx;
	if (t)
		OLED_GRAM[x][pos] |= temp;//亮
	else
		OLED_GRAM[x][pos] &= ~temp;//灭
}

void OLED_Fill(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t dot)
{
	uint8_t x, y;
	for (x = x1; x <= x2; x++)
	{
		for (y = y1; y <= y2; y++) OLED_DrawPoint(x, y, dot);//1点亮 0熄灭
	}
	OLED_Refresh_Gram();
}

void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode)
//显示单个字符
{
    uint8_t temp, t, t1;
    uint8_t y0 = y;//起始y坐标
    uint8_t FONT_WIDTH;//字符宽度
    //字体大小
    if (size == 8) {
        FONT_WIDTH = 6;//6*8字体宽度6像素
    } else {//扩展其他规格字体
        return;
    }
    
    //计算字符在字库中的索引
    chr = chr - ' '; // ASCII从空格开始

    for (t = 0; t < FONT_WIDTH; t++)
    {
        if (size == 8) {
            temp = OLED_F6x8[chr][t];
        }

        for (t1 = 0; t1 < 8; t1++)
        {
            if (temp & 0x01) {
                OLED_DrawPoint(x, y, mode);
            } else {
                OLED_DrawPoint(x, y, !mode);
            }
            temp >>= 1;
            y++;
        }
        x++;
        y = y0;
    }
}

void OLED_ShowString(uint8_t x, uint8_t y, const char *p, uint8_t size, uint8_t mode)
{
    uint8_t FONT_WIDTH;
    if (size == 8) {
        FONT_WIDTH = 6;
    } else {
        return;
    }

    while ((*p <= '~') && (*p >= ' ')) // 在oledfont字符列表范围内
    {
        if (x > (128 - FONT_WIDTH))//右边界
        {
            x = 0;
            y += size; // Move to next line
        }
        if (y > (64 - size))//下边界
        {
            y = 0;
            x = 0;
            OLED_Clear();
        }
        OLED_ShowChar(x, y, *p, size, mode);
        x += FONT_WIDTH;
        p++;
    }
    
} 
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)//布雷森汉姆
{
	int x,y,dx,dy,e;
	dx=x2-x1; 
	dy=y2-y1;
	
	if(dx>=0)
	{
		if(dy>=0) // dy>=0
		{
			if(dx>=dy) // k>=0 && k<=1
			{
				e=dy-dx/2;
				for(x=x1,y=y1;x<=x2;x++)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){y++;e-=dx;}
					e+=dy;
				}
			}
			else		// k>1
			{
				e=dx-dy/2;
				for(x=x1,y=y1;y<=y2;y++)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){x++;e-=dy;}
					e+=dx;
				}
			}
		}
		else		   // dy<0
		{
			dy=-dy;
			if(dx>=dy) // k<0 && k>=-1
			{
				e=dy-dx/2;
				for(x=x1,y=y1;x<=x2;x++)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){y--;e-=dx;}
					e+=dy;
				}
			}
			else		// k<-1
			{
				e=dx-dy/2;
				for(x=x1,y=y1;y>=y2;y--)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){x++;e-=dy;}
					e+=dx;
				}
			}
		}
	}
	else //dx<0
	{
		dx=-dx;
		if(dy >= 0) // dy>=0
		{
			if(dx>=dy) // k<=0 && k>=-1
			{
				e=dy-dx/2;
				for(x=x1,y=y1;x>=x2;x--)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){y++;e-=dx;}
					e+=dy;
				}
			}
			else		// k<-1
			{
				e=dx-dy/2;
				for(x=x1,y=y1;y<=y2;y++)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){x--;e-=dy;}
					e+=dx;
				}
			}
		}
		else		   // dy<0
		{
			dy=-dy;
			if(dx>=dy) // k>=0 && k<=1
			{
				e=dy-dx/2;
				for(x=x1,y=y1;x>=x2;x--)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){y--;e-=dx;}
					e+=dy;
				}
			}
			else		// k>1
			{
				e=dx-dy/2;
				for(x=x1,y=y1;y>=y2;y--)
				{
					OLED_DrawPoint(x,y,1);
					if(e>0){x--;e-=dy;}
					e+=dx;
				}
			}
		}
	}
}

void OLED_DrawRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)//画空心矩形
{
	OLED_DrawLine(x1,y1,x2,y1);
	OLED_DrawLine(x1,y1,x1,y2);
	OLED_DrawLine(x1,y2,x2,y2);
	OLED_DrawLine(x2,y1,x2,y2);
}