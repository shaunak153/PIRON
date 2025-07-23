#ifndef CH224K_DRIVER
#define CH224K_DRIVER

typedef enum ch224k_state
{
   STATE_INIT,
   STATE_SET_9,
   STATE_WAIT_9,
   STATE_SET_12,
   STATE_WAIT_12,
   STATE_SET_15,
   STATE_WAIT_15,
   STATE_STABLE,
   STATE_ERROR
}ch224k_state;


void service_ch224k();
void set_cfg_voltage(uint16_t cfg1,uint16_t cfg2,uint16_t cfg3);
void set_voltage(ch224k_state voltage);
uint16_t check_voltage(uint16_t set_voltage, uint16_t read_voltage);

#endif