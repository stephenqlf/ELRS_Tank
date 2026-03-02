
#ifndef __crsf_h
#define __crsf_h




#include "crc8.h"
#include "crsfProtocol.h"
#include "ardu.h"
#include "printf.h"




    extern uint8_t receive_buff[255];
    enum eFailsafeAction { fsaNoPulses, fsaHold };

    void write(uint8_t b);
    void queuePacket(uint8_t addr, uint8_t type, const void *payload, uint8_t len);
    // Return current channel value (1-based) in us
    int getChannel(unsigned int ch);
    void shiftRxBuffer(uint8_t cnt);
    void packetChannelsPacked(const crsf_header_t *p);
    void packetLinkStatistics(const crsf_header_t *p);
		int handleSerialData(uint8_t data[]);
		void processPacketIn(uint8_t rawdata[]) ;
		void packetChannelsPacked(const crsf_header_t *p);
		void packetLinkStatistics(const crsf_header_t *p);
		int getRealLength(uint8_t a[] );
		void USER_UART_IRQHandler(UART_HandleTypeDef *huart);
		void USER_UART_IDLECallback(UART_HandleTypeDef *huart);


#endif

