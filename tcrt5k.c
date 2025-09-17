#include "tcrt5k.h"

void TCRT5000_Init(TCRT5000_HandleTypeDef *htcrt, 
                   GPIO_TypeDef *rp_port, uint16_t rp_pin) {
    htcrt->rp_port = rp_port;
    htcrt->rp_pin = rp_pin;
    htcrt->use_led = 0;   // không dùng LED
}

void TCRT5000_InitWithLed(TCRT5000_HandleTypeDef *htcrt, 
                          GPIO_TypeDef *rp_port, uint16_t rp_pin, 
                          GPIO_TypeDef *lp_port, uint16_t lp_pin) {
    htcrt->rp_port = rp_port;
    htcrt->rp_pin = rp_pin;
    htcrt->lp_port = lp_port;
    htcrt->lp_pin = lp_pin;
    htcrt->use_led = 1;   // có dùng LED
}

uint8_t TCRT5000_isClose(TCRT5000_HandleTypeDef *htcrt) {
    if (htcrt->use_led) {
        HAL_GPIO_WritePin(htcrt->lp_port, htcrt->lp_pin, GPIO_PIN_SET);
        for (volatile int i = 0; i < 200; i++); // delay ngắn ~20us
        HAL_GPIO_WritePin(htcrt->lp_port, htcrt->lp_pin, GPIO_PIN_RESET);
    }

    GPIO_PinState state = HAL_GPIO_ReadPin(htcrt->rp_port, htcrt->rp_pin);
    
    // TCRT5000 thường xuất mức LOW khi phát hiện vật cản
    if (state == GPIO_PIN_RESET) {
        return 1;  // có vật cản gần
    } else {
        return 0;  // không có vật cản
    }
}
