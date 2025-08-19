#include <stdint.h>
#include "tm4c123gh6pm.h"

void delay(){
    int i,j;
    for(i=0;i<50;i++){
        for(j=0;j<3180;j++){}
    }
}

int main(void) {
    SYSCTL_RCGC2_R = 0x20;
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x1F;
    GPIO_PORTF_DIR_R = 0x0E;
    GPIO_PORTF_DEN_R = 0x1F;
    GPIO_PORTF_PUR_R = 0x11;

    int count = 0;

    while(1){
        if((GPIO_PORTF_DATA_R & 0x10) == 0){
            if(count == 0){
                GPIO_PORTF_DATA_R = 0x02;
                delay();
                count++;
            }
            else if(count == 1){
                GPIO_PORTF_DATA_R = 0x08;
                delay();
                count++;
            }
            else if(count == 2){
                GPIO_PORTF_DATA_R = 0x04;
                delay();
                count++;
            }
            else{
                GPIO_PORTF_DATA_R = 0x00;
                delay();
                count = 0;
            }
        }
    }
}
