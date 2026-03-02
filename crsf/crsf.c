
#include "crsf.h"
#include "main.h"
#include "usart.h"
#include "string.h"
#include "oldtype.h"
#include "printf.h"
 uint8_t HidSendBuff[11];
extern u32  Remoter_Ch1, Remoter_Ch2, Arm_ch6, xpeed;
extern  DMA_HandleTypeDef  hdma_usart2_rx;
int Rx_Available_Flag =0;
    // Packet timeout where buffer is flushed if no data is received in this time
		
		
		
		/*-------------------------- 自定义的串口中断处理函数---------------------*/
		
	int getRealLength(uint8_t a[])
{
  int i = 0;
  for (; i < 255; i++)
  {
    if (a[i] == '\0')
      break;
  }
  return i;
}


void USER_UART_IRQHandler(UART_HandleTypeDef *huart)
{
    if(USART2 == huart2.Instance)                                   //对比是哪个串口的中断
    {
        if(RESET != __HAL_UART_GET_FLAG(&huart2, UART_FLAG_IDLE))   //对比是否空闲中断
        {
            __HAL_UART_CLEAR_IDLEFLAG(&huart2);                     //清除空闲中断，否则会一直进入中断
					
           // printf(" UART6 Idle IQR Detected\r\n");
					
           
					
					USER_UART_IDLECallback(huart);                          //调用中断处理函数
        }
    }
}



void USER_UART_IDLECallback(UART_HandleTypeDef *huart)
{
    HAL_UART_DMAStop(&huart2);                                                     //停止本次传输
    
    uint8_t data_length  = 255 - __HAL_DMA_GET_COUNTER(&hdma_usart2_rx);   //计算接收到的数据长度,不懂用什么__HAL_DMA_GET_COUNTER
	  //uint8_t data_length  =getRealLength(receive_buff);

	
	
	
    //printf("Received data length is %d \r\n ",data_length);
	

	  //printf("frame length is %d \r\n",receive_buff[1]);
	
	   if(data_length  ==26) //校正无误，就拆包
		{
				
			
			 handleSerialData(receive_buff);
		  
		}
		else
		{
			 HAL_UART_Receive_DMA(&huart2, (uint8_t *)&receive_buff, 255);  //重新启动DMA传输,继续获取数据包            
			//printf("wrong package \r\n");
		
		}

    /* 处理串口读取到的数据 */

   



    //HAL_UART_Transmit(&huart1,receive_buff,data_length,0x200);                     //将接收到的数据从串口2发送出去,最后是数据长度和超时时间
		
		

    memset(receive_buff,0,data_length);                                            //memset 初始化内存块，在string.h中定义
	
    data_length = 0;
	  
    
}	
		
		
		
		
		
		
		
		
		
		


  /*-------------------------- 自定义的串口中断处理函数---------------------*/
  
 uint8_t _rxBuf[CRSF_MAX_PACKET_LEN+3];
    uint8_t _rxBufPos;

    crsfLinkStatistics_t _linkStatistics;
    uint32_t _baud;
    uint32_t _lastReceive;
    uint32_t _lastChannelsPacket;

    int _channels[CRSF_NUM_CHANNELS];



 int getChannel(unsigned int ch)
 {  
 return _channels[ch - 1];
 }
 
 
  const crsfLinkStatistics_t *getLinkStatistics()
	{
  return &_linkStatistics; 
	}
	
	


	int handleSerialData(uint8_t rawdata[]) //传入原始数据帧
	{
		if(crs(rawdata)  ==1) //校正无误，就拆包
		{
				 //printf("crc is right \r\n");//在本循环内就不需要再传输数据
			 
			processPacketIn(rawdata);
	
		  return 1;
		}
		else
		{
			             
			//printf("wrong package \r\n");
			return 0;
		}
		
		
	}
	
	void processPacketIn(uint8_t rawdata[]) //拆包
{
    const crsf_header_t *hdr =(crsf_header_t *)rawdata; //原来是= (crsf_header_t *)rawdata; 
    if (hdr->device_addr == CRSF_ADDRESS_FLIGHT_CONTROLLER)
    {
        switch (hdr->type)
        {
        case CRSF_FRAMETYPE_RC_CHANNELS_PACKED:
            packetChannelsPacked(hdr);
            break;
        case CRSF_FRAMETYPE_LINK_STATISTICS:
            packetLinkStatistics(hdr);
            break;
        }
				
			
				
    } // CRSF_ADDRESS_FLIGHT_CONTROLLER
		
	}

void packetChannelsPacked(const crsf_header_t *p)
{
    crsf_channels_t *ch = (crsf_channels_t *)&p->data;
    _channels[0] = ch->ch0;
    _channels[1] = ch->ch1;
    _channels[2] = ch->ch2;
    _channels[3] = ch->ch3;
    _channels[4] = ch->ch4;
    _channels[5] = ch->ch5;
    _channels[6] = ch->ch6;
    _channels[7] = ch->ch7;
    _channels[8] = ch->ch8;
    _channels[9] = ch->ch9;
    _channels[10] = ch->ch10;
    _channels[11] = ch->ch11;
    _channels[12] = ch->ch12;
    _channels[13] = ch->ch13;
    _channels[14] = ch->ch14;
    _channels[15] = ch->ch15;

    for (unsigned int i=0; i<CRSF_NUM_CHANNELS; ++i)
        {
					/*
					#define CRSF_CHANNEL_VALUE_MIN  172
					#define CRSF_CHANNEL_VALUE_1000 191
					#define CRSF_CHANNEL_VALUE_MID  992
					#define CRSF_CHANNEL_VALUE_2000 1792
					#define CRSF_CHANNEL_VALUE_MAX  1811
					*/
					
					_channels[i] = map(_channels[i], CRSF_CHANNEL_VALUE_MIN, CRSF_CHANNEL_VALUE_MAX, -1000, 1000); //joystick连续值的取值范围是多少？       //   Logical Minimum (0)  Logical Maximum (255)
				
						//printf("  %d  ", _channels[i]); //在串口1中显示读取到的值，比较费时间，调试时打开
				
					
					
				}
				
      	Rx_Available_Flag=1;

       //printf(" \r\n "); 
				
	}



void packetLinkStatistics(const crsf_header_t *p)
{
	//printf("command message \r\n");
    //const crsfLinkStatistics_t *link = (crsfLinkStatistics_t *)p->data;
    //memcpy(&_linkStatistics, link, sizeof(_linkStatistics));

  
}

