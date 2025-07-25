#include "ch224k_driver.h"
#include "main.h"

/** 
 * @brief Current state of the CH224K negotiation state machine
 */
ch224k_state current_ch224k_state = STATE_INIT;


/** 
 * @brief Buffer holding the measured voltage value (units should be clarified, e.g., millivolts)
 */
int temp_voltage_buffer=20;

/** 
 * @brief Count of retry attempts for voltage negotiation
 */
uint16_t retry=0;

/**
 * @brief Checks if the measured voltage is within acceptable tolerance of the set voltage
 * 
 * @param set_mvoltage The target voltage to compare against (e.g., in volts or millivolts)
 * @param read_mvoltage The measured voltage (same units as set_mvoltage)
 * @return int Returns 1 if the measured voltage is within ±0.2 units of the set voltage, 
 *             else returns 0
 */
int check_voltage(uint16_t set_mvoltage, uint16_t read_mvoltage)
{
   // Check if measured voltage is within acceptable range of the set voltage
    if( read_mvoltage < set_mvoltage + 200 && read_mvoltage >set_mvoltage - 200)
   {
        return 1;
   }
   else
   {
        return 0;
   }



}

/**
 * @brief Sets the GPIO pins controlling the CH224K IC voltage configuration lines
 */

static void set_cfg_voltage(uint16_t cfg1,uint16_t cfg2,uint16_t cfg3)
{
    HAL_GPIO_WritePin(CFG_GPIO_Port, CFG1_Pin, cfg1 ? GPIO_PIN_SET : GPIO_PIN_RESET);// Set/reset CFG1 pin
    HAL_GPIO_WritePin(CFG_GPIO_Port, CFG2_Pin, cfg2 ? GPIO_PIN_SET : GPIO_PIN_RESET);// Set/reset CFG2 pin
    HAL_GPIO_WritePin(CFG_GPIO_Port, CFG3_Pin, cfg3 ? GPIO_PIN_SET : GPIO_PIN_RESET);// Set/reset CFG3 pin
}


/**
 * @brief Sets the voltage level by configuring CFG pins, based on desired state
 * 
 * @param voltage Enumeration value specifying desired voltage state (e.g., STATE_SET_9)
 * 
 * @note Maps voltage states to pin configurations:
 *       - STATE_SET_15: cfg1=0, cfg2=1, cfg3=1
 *       - STATE_SET_12: cfg1=0, cfg2=0, cfg3=1
 *       - STATE_SET_9:  cfg1=0, cfg2=0, cfg3=0
 */
static void set_mvoltage(ch224k_state voltage)
{
    switch(voltage)
    {
        case STATE_SET_15: set_cfg_voltage(0,1,1);// Set CFG1=0, CFG2=1, CFG3=1 for 15V
            break;
        
        case STATE_SET_12: set_cfg_voltage(0,0,1);// Set CFG1=0, CFG2=0, CFG3=1 for 12V
            break;

        case STATE_SET_9: set_cfg_voltage(0,0,0);// Set CFG1=0, CFG2=0, CFG3=1 for 9V
            break;

    }
}

/**
 * @brief Main state machine service function to be called periodically
 * 
 * This function manages the Type-C voltage negotiation state transitions for CH224K:
 * - Attempts to set the highest voltage (15V), and falls back to 12V and 9V
 * - Uses check_voltage() to validate voltage readings
 * - Enters stable or error states accordingly
 * - Retries negotiation up to MAX_RETRIES times on failure
 */
void service_ch224k()
{
    static uint16_t set_voltage_reading; // Currently set target voltage used for voltage checking

    switch(current_ch224k_state)
    {
                case STATE_INIT:
            // Start negotiation with highest voltage (15V)
            current_ch224k_state = STATE_SET_15;
            break;

        case STATE_SET_15:
            set_voltage(STATE_SET_15);          // Set CFG pins for 15V
            set_voltage_reading = 15000;           // Set expected voltage
            current_ch224k_state = STATE_WAIT_15; // Move to wait state
            break;

        case STATE_WAIT_15:
            // Check if measured voltage matches 15V target
            if (check_voltage(set_voltage_reading, temp_voltage_buffer))
            {
                current_ch224k_state = STATE_STABLE; // Voltage stable, done
            }
            else
            {
                // Try next lower voltage (12V)
                current_ch224k_state = STATE_SET_12;
            }
            break;

        case STATE_SET_12:
            set_voltage(STATE_SET_12);
            set_voltage_reading = 12000;
            current_ch224k_state = STATE_WAIT_12;
            break;

        case STATE_WAIT_12:
            if (check_voltage(set_voltage_reading, temp_voltage_buffer))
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
            set_voltage_reading = 9000;
            current_ch224k_state = STATE_WAIT_9;
            break;

        case STATE_WAIT_9:
            // 9V is the minimum fallback, go to error if not stable
            current_ch224k_state = STATE_ERROR;
            break;

        case STATE_STABLE:
            // Stay stable while voltage remains within tolerance
            if (!check_voltage(set_voltage_reading, temp_voltage_buffer))
            {
                current_ch224k_state = STATE_ERROR; // Lost stability, error
            }
            break;

        case STATE_ERROR:
            if (retry < MAX_RETRYS)
            {
                retry++;                    // Increment retry attempts
                current_ch224k_state = STATE_SET_15; // Retry from highest voltage
            }
            else
            {
                ;//display error
            }

            break;
        
    }
}
