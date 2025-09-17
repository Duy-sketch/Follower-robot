#ifndef tcrt5k_h
#define tcrt5k_h

#include "stm32f1xx_hal.h"
#include <stdint.h>   // để dùng uint8_t

typedef struct {
    GPIO_TypeDef *rp_port;   // cổng receiver pin
    uint16_t rp_pin;         // chân receiver pin
    GPIO_TypeDef *lp_port;   // cổng led pin (nếu có)
    uint16_t lp_pin;         // chân led pin
    uint8_t use_led;         // 1 = có LED pin, 0 = không
} TCRT5000_HandleTypeDef;

void TCRT5000_Init(TCRT5000_HandleTypeDef *htcrt, 
                   GPIO_TypeDef *rp_port, uint16_t rp_pin);

void TCRT5000_InitWithLed(TCRT5000_HandleTypeDef *htcrt, 
                          GPIO_TypeDef *rp_port, uint16_t rp_pin, 
                          GPIO_TypeDef *lp_port, uint16_t lp_pin);

uint8_t TCRT5000_isClose(TCRT5000_HandleTypeDef *htcrt);

#endif
