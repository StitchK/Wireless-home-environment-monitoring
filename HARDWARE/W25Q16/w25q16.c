#include "includes.h"

//void w25q16_init(void)
//{
//	GPIO_InitTypeDef GPIO_InitStructure;
//    SPI_InitTypeDef SPI_InitStructure;
//	//使能硬件时钟，端口A、B、SPI1
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
//	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE);

//	
//	//将PA5~PA7配置为复用功能模式
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 ;//5 6 7 号引脚
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能模式
//	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//Push Pull（推挽输出模式） GPIO_OType_OD（Open Drain，开漏模式）
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;//速度越高，响应时间越短，但是功耗越高。
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;//不需要使能上下拉电阻
//	GPIO_Init(GPIOA, &GPIO_InitStructure);
//	
//	//将PA5~PA7连接到SPI1
//	GPIO_PinAFConfig(GPIOA,GPIO_PinSource5,GPIO_AF_SPI1);
//	GPIO_PinAFConfig(GPIOA,GPIO_PinSource6,GPIO_AF_SPI1);
//	GPIO_PinAFConfig(GPIOA,GPIO_PinSource7,GPIO_AF_SPI1);
//	
//	//将PB0配置为输出模式
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 ;//0 号引脚
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//输出模式
//	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//Push Pull（推挽输出模式） GPIO_OType_OD（Open Drain，开漏模式）
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;//速度越高，响应时间越短，但是功耗越高。
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;//不需要使能上下拉电阻
//	GPIO_Init(GPIOB, &GPIO_InitStructure);
//	
//	//PB0是连接到w25q128的CS引脚，空闲状态为高电平，看时序图
//	W25Q16_CS=1;
//	
//	delay_ms(1);
//	
//	//配置SPI1相关的参数

//	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;//两线全双工
//	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;//配置为主机角色，特征就是发起时钟信号
//	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;//看从机数据手册
////	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;//看从机数据手册,CPOL=1
////	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;//看从机数据手册,CPHA=1
//	SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
//	SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
//	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;//SS引脚软件控制
//	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;//看从机数据手册，支持最高的速率，SPI1是挂载到APB2的总线（84MHz）；当前SPI FLASH可以支持这高速率，但是RFID模块不可以
//	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;//看从机数据手册,最高有效位优先传输
//	//SPI_InitStructure.SPI_CRCPolynomial = 123;//面向于两片M4通信，这是非标准的SPI通信，面向M4特殊的SPI通信
//	SPI_Init(SPI1, &SPI_InitStructure);

//	SPI_Cmd(SPI1, ENABLE);

//}

//uint8_t SPI1_SendByte(uint8_t byte)
//{
//	  /*等待SPI1的发送缓冲区为空，如果为空，才能发送新的字节 */
//	  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);

//	  /*基于SPI1发送字节 */
//	  SPI_I2S_SendData(SPI1, byte);

//	  /*等待接收一个字节完毕 */
//	  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);

//	  /*返回接收到的一个字节 */
//	  return SPI_I2S_ReceiveData(SPI1);
//}


////按照从机W25Q128时序图编程
//void w25q16_read_id(uint8_t *mid,uint8_t *did)
//{
//	//片选引脚拉低，通信开始
//	W25Q16_CS=0;

//	//发送0x90指令
//	SPI1_SendByte(0x90);

//	//发送24bit的数据，该值全为0
//	SPI1_SendByte(0x00);
//	SPI1_SendByte(0x00);
//	SPI1_SendByte(0x00);
//	//SPI1_SendByte(0x00);
//	
//	//读取W25Q128返回的厂商ID，传递任意参数
//	*mid = SPI1_SendByte(0xFF);
//	
//	//读取W25Q128返回的设备ID，传递任意参数
//	*did = SPI1_SendByte(0xFF);
//	
//	//片选引脚拉高，通信结束
//	W25Q16_CS=1;
//}

//void w25q16_read(uint32_t addr,uint8_t *buf,uint32_t len)
//{
//	uint8_t *p=buf;
//	//片选引脚拉低，通信开始
//	W25Q16_CS=0;

//	//发送0x03指令
//	SPI1_SendByte(0x03);
//	
//	//发送24bit的地址
//	SPI1_SendByte(addr>>16);	
//	SPI1_SendByte(addr>>8);	
//	SPI1_SendByte(addr);

//	while(len--)
//	{
//		*p = SPI1_SendByte(0xFF);
//		
//		p++;
//	}
//	
//	//片选引脚拉高，通信结束
//	W25Q16_CS=1;	
//}


//void w25q16_write_enable(void)
//{

//	//片选引脚拉低，通信开始
//	W25Q16_CS=0;
//	
//	
//	//发送写使能指令
//	SPI1_SendByte(0x06);


//	//片选引脚拉高，通信结束
//	W25Q16_CS=1;	
//}


//void w25q16_write_disable(void)
//{

//	//片选引脚拉低，通信开始
//	W25Q16_CS=0;
//	
//	
//	//发送写失能指令
//	SPI1_SendByte(0x04);


//	//片选引脚拉高，通信结束
//	W25Q16_CS=1;	
//}

//uint8_t w25q16_read_status1(void)
//{
//	uint8_t sta;
//	
//	//片选引脚拉低，通信开始
//	W25Q16_CS=0;
//	

//	//发送读取状态寄存器1的指令
//	SPI1_SendByte(0x05);
//	
//	//读取状态寄存器1的数据
//	sta=SPI1_SendByte(0xFF);
//	
//	//片选引脚拉高，通信结束
//	W25Q16_CS=1;	
//	
//	return sta;

//}

//void w25q16_erase_sector(uint32_t sector_addr)
//{
//	uint8_t sta;
//	
//	//解除写保护
//	w25q16_write_enable();
//	
//	
//	//片选引脚拉低，通信开始
//	W25Q16_CS=0;

//	//发送扇区擦除指令
//	SPI1_SendByte(0x20);
//	
//	//发送24bit的地址
//	SPI1_SendByte(sector_addr>>16);	
//	SPI1_SendByte(sector_addr>>8);	
//	SPI1_SendByte(sector_addr);
//	
//	//片选引脚拉高，通信结束
//	W25Q16_CS=1;	
//	
//	while(1)
//	{
//		
//		sta = w25q16_read_status1();
//		//dgb_printf_safe("%02X\r\n",sta);
//		
//		if((sta & 0x01)==0)
//			break;
//		
//		//延时1ms，因为flash擦除是花比较长时间
//		delay_ms(1000);
//	
//	}

//	//添加写保护
//	w25q16_write_disable();
//}

//void w25q16_page_program(uint32_t addr,uint8_t *buf,uint32_t len)
//{
//	uint8_t sta;
//	uint8_t *p=buf;
//	
//	//解除写保护
//	w25q16_write_enable();
//	
//	
//	//片选引脚拉低，通信开始
//	W25Q16_CS=0;

//	//发送页编程指令
//	SPI1_SendByte(0x02);
//	
//	//发送24bit的地址
//	SPI1_SendByte(addr>>16);	
//	SPI1_SendByte(addr>>8);	
//	SPI1_SendByte(addr);
//	
//	//连续写入多个数据
//	while(len--)
//		SPI1_SendByte(*p++);
//		
//	
//	//片选引脚拉高，通信结束
//	W25Q16_CS=1;	
//	
//	while(1)
//	{
//		
//		sta = w25q16_read_status1();
//		
//		if((sta & 0x01)==0)
//			break;
//		
//		//延时1ms，因为flash擦除是花比较长时间
//		delay_ms(1);
//	
//	}

//	//添加写保护
//	w25q16_write_disable();
//}




//W25QXX 驱动代码	   
//STM32F4工程模板-库函数版本
//淘宝店铺：http://mcudev.taobao.com										  
////////////////////////////////////////////////////////////////////////////////// 	
 
u16 W25QXX_TYPE=W25Q16;	//默认是W25Q16
													 
//初始化SPI FLASH的IO口
void W25QXX_Init(void)
{ 
  GPIO_InitTypeDef  GPIO_InitStructure;
 
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);//使能GPIOB时钟
 

	  //GPIOB14
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;//PB0
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//输出
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//上拉
  GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化


	W25QXX_CS=1;			//SPI FLASH不选中
	SPI1_Init();		   			//初始化SPI
	SPI1_SetSpeed(SPI_BaudRatePrescaler_2);		//设置为42M时钟,高速模式 
	W25QXX_TYPE=W25QXX_ReadID();	//读取FLASH ID.
}  

//读取W25QXX的状态寄存器
//BIT7  6   5   4   3   2   1   0
//SPR   RV  TB BP2 BP1 BP0 WEL BUSY
//SPR:默认0,状态寄存器保护位,配合WP使用
//TB,BP2,BP1,BP0:FLASH区域写保护设置
//WEL:写使能锁定
//BUSY:忙标记位(1,忙;0,空闲)
//默认:0x00
u8 W25QXX_ReadSR(void)   
{  
	u8 byte=0;   
	W25QXX_CS=0;                            //使能器件   
	SPI1_ReadWriteByte(W25X_ReadStatusReg);    //发送读取状态寄存器命令    
	byte=SPI1_ReadWriteByte(0Xff);             //读取一个字节  
	W25QXX_CS=1;                            //取消片选     
	return byte;   
} 
//写W25QXX状态寄存器
//只有SPR,TB,BP2,BP1,BP0(bit 7,5,4,3,2)可以写!!!
void W25QXX_Write_SR(u8 sr)   
{   
	W25QXX_CS=0;                            //使能器件   
	SPI1_ReadWriteByte(W25X_WriteStatusReg);   //发送写取状态寄存器命令    
	SPI1_ReadWriteByte(sr);               //写入一个字节  
	W25QXX_CS=1;                            //取消片选     	      
}   
//W25QXX写使能	
//将WEL置位   
void W25QXX_Write_Enable(void)   
{
	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_WriteEnable);      //发送写使能  
	W25QXX_CS=1;                            //取消片选     	      
} 
//W25QXX写禁止	
//将WEL清零  
void W25QXX_Write_Disable(void)   
{  
	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_WriteDisable);     //发送写禁止指令    
	W25QXX_CS=1;                            //取消片选     	      
} 		
//读取芯片ID
//返回值如下:				   
//0XEF13,表示芯片型号为W25Q80  
//0XEF14,表示芯片型号为W25Q16    
//0XEF15,表示芯片型号为W25Q32  
//0XEF16,表示芯片型号为W25Q64 
//0XEF17,表示芯片型号为W25Q128 	  
u16 W25QXX_ReadID(void)
{
	u16 Temp = 0;	  
	W25QXX_CS=0;				    
	SPI1_ReadWriteByte(0x90);//发送读取ID命令	    
	SPI1_ReadWriteByte(0x00); 	    
	SPI1_ReadWriteByte(0x00); 	    
	SPI1_ReadWriteByte(0x00); 	 			   
	Temp|=SPI1_ReadWriteByte(0xFF)<<8;  
	Temp|=SPI1_ReadWriteByte(0xFF);	 
	W25QXX_CS=1;				    
	return Temp;
}   		    
//读取SPI FLASH  
//在指定地址开始读取指定长度的数据
//pBuffer:数据存储区
//ReadAddr:开始读取的地址(24bit)
//NumByteToRead:要读取的字节数(最大65535)
void W25QXX_Read(u8* pBuffer,u32 ReadAddr,u16 NumByteToRead)   
{ 
 	u16 i;   										    
	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_ReadData);         //发送读取命令   
    SPI1_ReadWriteByte((u8)((ReadAddr)>>16));  //发送24bit地址    
    SPI1_ReadWriteByte((u8)((ReadAddr)>>8));   
    SPI1_ReadWriteByte((u8)ReadAddr);   
    for(i=0;i<NumByteToRead;i++)
	{ 
        pBuffer[i]=SPI1_ReadWriteByte(0XFF);   //循环读数  
    }
	W25QXX_CS=1;  				    	      
}  
//SPI在一页(0~65535)内写入少于256个字节的数据
//在指定地址开始写入最大256字节的数据
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!	 
void W25QXX_Write_Page(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite)
{
 	u16 i;  
    W25QXX_Write_Enable();                  //SET WEL 
	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_PageProgram);      //发送写页命令   
    SPI1_ReadWriteByte((u8)((WriteAddr)>>16)); //发送24bit地址    
    SPI1_ReadWriteByte((u8)((WriteAddr)>>8));   
    SPI1_ReadWriteByte((u8)WriteAddr);   
    for(i=0;i<NumByteToWrite;i++)SPI1_ReadWriteByte(pBuffer[i]);//循环写数  
	W25QXX_CS=1;                            //取消片选 
	W25QXX_Wait_Busy();					   //等待写入结束
} 
//无检验写SPI FLASH 
//必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
//具有自动换页功能 
//在指定地址开始写入指定长度的数据,但是要确保地址不越界!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大65535)
//CHECK OK
void W25QXX_Write_NoCheck(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite)   
{ 			 		 
	u16 pageremain;	   
	pageremain=256-WriteAddr%256; //单页剩余的字节数		 	    
	if(NumByteToWrite<=pageremain)pageremain=NumByteToWrite;//不大于256个字节
	while(1)
	{	   
		W25QXX_Write_Page(pBuffer,WriteAddr,pageremain);
		if(NumByteToWrite==pageremain)break;//写入结束了
	 	else //NumByteToWrite>pageremain
		{
			pBuffer+=pageremain;
			WriteAddr+=pageremain;	

			NumByteToWrite-=pageremain;			  //减去已经写入了的字节数
			if(NumByteToWrite>256)pageremain=256; //一次可以写入256个字节
			else pageremain=NumByteToWrite; 	  //不够256个字节了
		}
	};	    
} 
//写SPI FLASH  
//在指定地址开始写入指定长度的数据
//该函数带擦除操作!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)						
//NumByteToWrite:要写入的字节数(最大65535)   
u8 W25QXX_BUFFER[4096];		 
void W25QXX_Write(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite)   
{ 
	u32 secpos;
	u16 secoff;
	u16 secremain;	   
 	u16 i;    
	u8 * W25QXX_BUF;	  
   	W25QXX_BUF=W25QXX_BUFFER;	     
 	secpos=WriteAddr/4096;//扇区地址  
	secoff=WriteAddr%4096;//在扇区内的偏移
	secremain=4096-secoff;//扇区剩余空间大小   
 	//printf("ad:%X,nb:%X\r\n",WriteAddr,NumByteToWrite);//测试用
 	if(NumByteToWrite<=secremain)secremain=NumByteToWrite;//不大于4096个字节
	while(1) 
	{	
		W25QXX_Read(W25QXX_BUF,secpos*4096,4096);//读出整个扇区的内容
		for(i=0;i<secremain;i++)//校验数据
		{
			if(W25QXX_BUF[secoff+i]!=0XFF)break;//需要擦除  	  
		}
		if(i<secremain)//需要擦除
		{
			W25QXX_Erase_Sector(secpos);//擦除这个扇区
			for(i=0;i<secremain;i++)	   //复制
			{
				W25QXX_BUF[i+secoff]=pBuffer[i];	  
			}
			W25QXX_Write_NoCheck(W25QXX_BUF,secpos*4096,4096);//写入整个扇区  

		}else W25QXX_Write_NoCheck(pBuffer,WriteAddr,secremain);//写已经擦除了的,直接写入扇区剩余区间. 				   
		if(NumByteToWrite==secremain)break;//写入结束了
		else//写入未结束
		{
			secpos++;//扇区地址增1
			secoff=0;//偏移位置为0 	 

		   	pBuffer+=secremain;  //指针偏移
			WriteAddr+=secremain;//写地址偏移	   
		   	NumByteToWrite-=secremain;				//字节数递减
			if(NumByteToWrite>4096)secremain=4096;	//下一个扇区还是写不完
			else secremain=NumByteToWrite;			//下一个扇区可以写完了
		}	 
	};	 
}
//擦除整个芯片		  
//等待时间超长...
void W25QXX_Erase_Chip(void)   
{                                   
    W25QXX_Write_Enable();                  //SET WEL 
    W25QXX_Wait_Busy();   
  	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_ChipErase);        //发送片擦除命令  
	W25QXX_CS=1;                            //取消片选     	      
	W25QXX_Wait_Busy();   				   //等待芯片擦除结束
}   
//擦除一个扇区
//Dst_Addr:扇区地址 根据实际容量设置
//擦除一个山区的最少时间:150ms
void W25QXX_Erase_Sector(u32 Dst_Addr)   
{  
	//监视falsh擦除情况,测试用   
 	printf("fe:%x\r\n",Dst_Addr);	  
 	Dst_Addr*=4096;
    W25QXX_Write_Enable();                  //SET WEL 	 
    W25QXX_Wait_Busy();   
  	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_SectorErase);      //发送扇区擦除指令 
    SPI1_ReadWriteByte((u8)((Dst_Addr)>>16));  //发送24bit地址    
    SPI1_ReadWriteByte((u8)((Dst_Addr)>>8));   
    SPI1_ReadWriteByte((u8)Dst_Addr);  
	W25QXX_CS=1;                            //取消片选     	      
    W25QXX_Wait_Busy();   				   //等待擦除完成
}  
//等待空闲
void W25QXX_Wait_Busy(void)   
{   
	while((W25QXX_ReadSR()&0x01)==0x01);   // 等待BUSY位清空
}  
//进入掉电模式
void W25QXX_PowerDown(void)   
{ 
  	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_PowerDown);        //发送掉电命令  
	W25QXX_CS=1;                            //取消片选     	      
    delay_us(3);                               //等待TPD  
}   
//唤醒
void W25QXX_WAKEUP(void)   
{  
  	W25QXX_CS=0;                            //使能器件   
    SPI1_ReadWriteByte(W25X_ReleasePowerDown);   //  send W25X_PowerDown command 0xAB    
	W25QXX_CS=1;                            //取消片选     	      
    delay_us(3);                               //等待TRES1
}   














