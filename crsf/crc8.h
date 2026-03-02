#ifndef __CRC8_H
#define  __CRC8_H

#include <stdint.h>




    
		
		
		void get_lut(uint8_t poly);
    uint8_t crccalc(uint8_t *data, uint8_t len);
    int crs(uint8_t _rxBuf[]);
		
		
#endif
