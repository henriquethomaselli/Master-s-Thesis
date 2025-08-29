/*
 * Peripheral_Setup.h
 *
 *  Created on: 2 de out de 2024
 *      Author: Avell B153
 */

#ifndef PERIPHERAL_SETUP_H_
#define PERIPHERAL_SETUP_H_

#include "F28x_Project.h"  // import libraries from ControlSuite

void Setup_GPIO(void); // function to setup GPIO pins of DSP
void Setup_ePWM(void); // function to setup PWM pins of DSP
void Setup_ADC(void); // function to setup ADC module
void ConfigureDAC(void);

#define PWM_PERIOD         2500 //20 kHz, 2000 -> 25 kHz //Set timer period for PWM frequency.
#define PWM_HALF_PERIOD    (PWM_PERIOD>>1)
#define PWM_DEADTIME        30  //22.5 -> 0.225 us ,100 -> 1 us

#endif /* PERIPHERAL_SETUP_H_ */
