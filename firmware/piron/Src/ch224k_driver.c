#include "ch224k_driver.h"
#include "main.h"


ch224k_state current_ch224k_state = STATE_INIT;

int temp_voltage_buffer=20;


int check_voltage(uint16_t set_voltage, uint16_t read_voltage)
{
   if( read_voltage < set_voltage + 0.2 && read_voltage >set_voltage - 0.2)
   {
        return 1;
   }
   else
   {
        return 0;
   }



}


static void set_cfg_voltage(uint16_t cfg1,uint16_t cfg2,uint16_t cfg3)
{
    HAL_GPIO_WritePin(CFG_GPIO_Port, CFG1_Pin, cfg1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(CFG_GPIO_Port, CFG2_Pin, cfg2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(CFG_GPIO_Port, CFG3_Pin, cfg3 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void set_voltage(ch224k_state voltage)
{
    switch(voltage)
    {
        case STATE_SET_15: set_cfg_voltage(0,1,1);
            break;
        
        case STATE_SET_12: set_cfg_voltage(0,0,1);
            break;

        case STATE_SET_9: set_cfg_voltage(0,0,0);
            break;

    }
}

void service_ch224k()
{
    static uint16_t set_voltage_reading;

    switch(current_ch224k_state)
    {
        case STATE_INIT: 
            current_ch224k_state = STATE_SET_15;
            break;
        
        case STATE_SET_15: 
            set_voltage(STATE_SET_15);
            set_voltage_reading = 15;
            current_ch224k_state = STATE_WAIT_15;
            break;
        
        case STATE_WAIT_15: 
            if (check_voltage(set_voltage_reading,temp_voltage_buffer))
            {
                current_ch224k_state = STATE_STABLE;
            }
            else
            {
                current_ch224k_state = STATE_SET_12;
            }
            break;
        
        case STATE_SET_12: 
            set_voltage(STATE_SET_12);
            set_voltage_reading = 12;
            current_ch224k_state = STATE_WAIT_12;
            break;
        
        case STATE_WAIT_12: 
            if (check_voltage(12,temp_voltage_buffer))
            {
                current_ch224k_state = STATE_STABLE;
            }
            else
            {
                current_ch224k_state = STATE_SET_9;
            }
            break;

        case STATE_SET_9: 
            set_voltage(STATE_SET_9);
            current_ch224k_state = STATE_WAIT_9;
            break;

        case STATE_WAIT_9:
            if (check_voltage(9,temp_voltage_buffer))
            {
                current_ch224k_state = STATE_ERROR;
            }
            else
            {
                current_ch224k_state = STATE_ERROR;
            }      
            break;

        case STATE_STABLE: 
            break;

        case STATE_ERROR: 
            break;
        
    }
}
