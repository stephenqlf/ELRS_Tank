#include "crc8.h"



uint8_t _lut[256];
void get_lut(uint8_t poly)
{
    for (int idx=0; idx<256; ++idx)
    {
        uint8_t crc = idx;
        for (int shift=0; shift<8; ++shift)
        {
            crc = (crc << 1) ^ ((crc & 0x80) ? poly : 0);
        }
        _lut[idx] = crc & 0xff;
    }
}

uint8_t crccalc(uint8_t *data, uint8_t len)
{
	  get_lut(0xd5);   // _crc(0xd5) poly=213; CRServoF中CrsfSerial.cpp 中有oxd5值
    uint8_t crc = 0;
    while (len--)
    {
        crc = _lut[crc ^ *data++];
    }
    return crc;
}

int crs(uint8_t rawdata[]) //这里传入的是没有剔除第一个地址及第二个长度元素的原始数组，但是传入长度是数组第二个元素的值，即payload与第三元素（类型）的长度，这个长度+2即是整个数据帧的长度
{
	uint8_t length =rawdata[1];
	uint8_t frameCrcCode = rawdata[2 + length - 1]; //所以原始数组长度为长度+2，最后一个元素下标为这个和减去1
	
  uint8_t CalculateCrc = crccalc(& rawdata[2], length - 1);
  if (CalculateCrc == frameCrcCode) //检验无误，返回1
	  return 1;
	else
		return 0;
	
	
}


