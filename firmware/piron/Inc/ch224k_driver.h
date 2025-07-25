#ifndef CH224K_DRIVER
#define CH224K_DRIVER


#define MAX_RETRYS 2
typedef enum ch224k_state
{
   STATE_INIT,       // Initialization state
   STATE_SET_9,      // Configure for 9V output
   STATE_WAIT_9,     // Wait for 9V to stabilize
   STATE_SET_12,     // Configure for 12V output
   STATE_WAIT_12,    // Wait for 12V to stabilize
   STATE_SET_15,     // Configure for 15V output
   STATE_WAIT_15,    // Wait for 15V to stabilize
   STATE_STABLE,     // Voltage stable and accepted
   STATE_ERROR       // Error or negotiation failure
}ch224k_state;


void service_ch224k();
void set_cfg_voltage(uint16_t cfg1,uint16_t cfg2,uint16_t cfg3);
void set_voltage(ch224k_state voltage);
uint16_t check_voltage(uint16_t set_voltage, uint16_t read_voltage);

#endif