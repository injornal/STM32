#ifndef CMD_H_ 
#define CMD_H_ 

#include <stdint.h>

void cmd_init();
void cmd_process(uint8_t* buf, uint32_t len);

#endif  // CMD_H_