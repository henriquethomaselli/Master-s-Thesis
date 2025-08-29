/*
 * Peripheral_Setup.c
 *
 *  Created on: 2 de out de 2024
 *      Author: Avell B153
 */

#include "Peripheral_Setup.h"
#include "F2837xD_Adc_defines.h"
#include "F2837xD_EPwm_defines.h"
#include "F2837xD_adc.h"
#include "F2837xD_epwm.h"
#include "F2837xD_sysctrl.h"


void Setup_GPIO(void){
    EALLOW; //ENABLES modifications in locked/protected registers
    GpioCtrlRegs.GPAPUD.bit.GPIO2 = 1; // Disable pull-up on GPIO2 (EPWM2A)
    GpioCtrlRegs.GPAPUD.bit.GPIO3 = 1; // Disable pull-up on GPIO3 (EPWM2B)
    GpioCtrlRegs.GPAMUX1.bit.GPIO2 = 1; // Configure GPIO2 as EPWM2A
    GpioCtrlRegs.GPAMUX1.bit.GPIO3 = 1; // Configure GPIO3 as EPWM2B

    // Configure GPIO as output pin

    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 0; // set as GPIO, Blue LED
    GpioCtrlRegs.GPADIR.bit.GPIO31 = 1; // set as output

    GpioCtrlRegs.GPBGMUX1.bit.GPIO34 = 0; // set as GPIO, Red LED
    GpioCtrlRegs.GPBDIR.bit.GPIO34 = 1; // set as output

  
    GpioCtrlRegs.GPBMUX1.bit.GPIO34 = 0; // set as output

    GpioCtrlRegs.GPAPUD.bit.GPIO31 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO34 = 1;
     
    GpioCtrlRegs.GPBCSEL1.bit.GPIO34 = GPIO_MUX_CPU1;
    GpioCtrlRegs.GPACSEL4.bit.GPIO31 = GPIO_MUX_CPU1;



    //GPIO 14
	  GpioCtrlRegs.GPAGMUX1.bit.GPIO14 = 0;
	  GpioCtrlRegs.GPAMUX1.bit.GPIO14 = 0;
	  GpioCtrlRegs.GPAPUD.bit.GPIO14 = 1;
	  GpioCtrlRegs.GPADIR.bit.GPIO14 = 1;
	  //GpioCtrlRegs.GPACSEL2.bit.GPIO14 = GPIO_MUX_CPU1;




    // PWM

    GpioCtrlRegs.GPAGMUX1.bit.GPIO0 = 0; // PWM1A
    GpioCtrlRegs.GPAMUX1.bit.GPIO0 = 1;  // set as PWM
    //GpioCtrlRegs.GPADIR.bit.GPIO0 = 1; // set as input
    GpioCtrlRegs.GPAPUD.bit.GPIO0 = 1;   // disable pull-up

    GpioCtrlRegs.GPAGMUX1.bit.GPIO1 = 0; // PWM1B
    GpioCtrlRegs.GPAMUX1.bit.GPIO1 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO1 = 1;

    GpioCtrlRegs.GPAGMUX1.bit.GPIO2 = 0; // PWM2A
    GpioCtrlRegs.GPAMUX1.bit.GPIO2 = 1;
    //GpioCtrlRegs.GPADIR.bit.GPIO2 = 0; // set as input
    GpioCtrlRegs.GPAPUD.bit.GPIO2 = 1;

    GpioCtrlRegs.GPAGMUX1.bit.GPIO3 = 0; // PWM2B
    GpioCtrlRegs.GPAMUX1.bit.GPIO3 = 1;
    //GpioCtrlRegs.GPADIR.bit.GPIO3 = 0; // set as input
    GpioCtrlRegs.GPAPUD.bit.GPIO3 = 1;

    GpioCtrlRegs.GPAGMUX1.bit.GPIO6 = 0; // PWM4A
    GpioCtrlRegs.GPAMUX1.bit.GPIO6 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO6 = 1;

    GpioCtrlRegs.GPAGMUX1.bit.GPIO7 = 0; // PWM4B
    GpioCtrlRegs.GPAMUX1.bit.GPIO7 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO7 = 1;

    GpioCtrlRegs.GPAGMUX1.bit.GPIO8 = 0; // PWM5A
    GpioCtrlRegs.GPAMUX1.bit.GPIO8 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO8 = 1;

    GpioCtrlRegs.GPAGMUX1.bit.GPIO9 = 0; // PWM5B
    GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO9 = 1;

    EDIS;  //DISABLES modifications in locked/protected registers
}


void Setup_ePWM(void){

    EALLOW;
    CpuSysRegs.PCLKCR2.bit.EPWM1 = 1;        // enable clock for peripheral ePWM
    CpuSysRegs.PCLKCR2.bit.EPWM2 = 1;        // enable clock for peripheral ePWM
    CpuSysRegs.PCLKCR2.bit.EPWM4 = 1;        // enable clock for peripheral ePWM
    CpuSysRegs.PCLKCR2.bit.EPWM5 = 1;        // enable clock for peripheral ePWM
    CpuSysRegs.PCLKCR0.bit.TBCLKSYNC =0;    //disable counter clock for setting up the registers
    EDIS;

    

    // PWM 1
    EPwm1Regs.TBPRD = PWM_PERIOD;                 // In microseconds (us). Set timer period/ PWM frequency. PRD = (uCclock / (2xfsx2)), considering updown counter (CTR register), uCclock = 200 MHz
    EPwm1Regs.CMPA.bit.CMPA = PWM_HALF_PERIOD; // desired duty cycle, TBPRD >> 1 equals D = 0.5;
    //EPwm1Regs. = PWM_HALF_PERIOD-0.05*PWM_HALF_PERIOD;

    EPwm1Regs.TBPHS.bit.TBPHS = 0;          // phase-shift between PWMs, TBPHS = TBPRD*phi/360
    EPwm1Regs.TBCTL.bit.SYNCOSEL = TB_CTR_ZERO; // set up counter synchronism with other PWMs

    EPwm1Regs.TBCTR = 0x0000; // clear counter for initialization with zero
    EPwm1Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN; // sets up counter for up down mode (triangle waveform)
    EPwm1Regs.TBCTL.bit.PHSEN = TB_DISABLE ;        // Disable phase loading
    EPwm1Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;        // prescale, clock ratio to SYSCLKOUT. When the desired PWM frequency is too low, prescalling might be necessary
    EPwm1Regs.TBCTL.bit.CLKDIV = TB_DIV1;           //

    EPwm1Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;     // load registers in pwmA only when counter is ZERO or PRD
    EPwm1Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO_PRD;   //

    EPwm1Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;     // pwmB
    EPwm1Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO_PRD;   //

    EPwm1Regs.AQCTLA.bit.PRD = AQ_NO_ACTION; // action qualify, desired action for the pin when the counter reaches a certain value (zero, PRD, or CMPA)
    EPwm1Regs.AQCTLA.bit.ZRO = AQ_NO_ACTION; //
    EPwm1Regs.AQCTLA.bit.CAU = AQ_CLEAR; //rising, when counter > CMPA, clear output (0)
    EPwm1Regs.AQCTLA.bit.CAD = AQ_SET; //falling, when counter < CMPA, set output (1)

    EPwm1Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC; // invert ePWMB signal from ePWMA, i.e., pwmB is complementary from pwmA
    EPwm1Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable dead-time between pwmA and pwmB
    EPwm1Regs.DBFED.bit.DBFED = PWM_DEADTIME;                 //falling dead-time period based in PRD, 100 = 1 us for TBPRD=2000
    EPwm1Regs.DBRED.bit.DBRED = PWM_DEADTIME;                 //rising dead-time period based in PRD

    
    //Trigger ADC
    EPwm1Regs.ETSEL.bit.SOCAEN = 1;  // Enable SOC on A group
    EPwm1Regs.ETSEL.bit.SOCASEL = ET_CTR_ZERO; // Trigger ADC at top
    EPwm1Regs.ETPS.bit.SOCAPRD = ET_3RD; // Trigger on every event

    

    // PWM 2

    EPwm2Regs.TBPRD = PWM_PERIOD;                 // In microseconds (us). Set timer period/ PWM frequency. PRD = (uCclock / (2xfsx2)), considering updown counter (CTR register), uCclock = 200 MHz
    EPwm2Regs.CMPA.bit.CMPA = PWM_HALF_PERIOD; // desired duty cycle, TBPRD >> 1 equals D = 0.5;

    EPwm2Regs.TBPHS.bit.TBPHS = PWM_PERIOD;          // 180 phase-shift between PWMs, TBPHS = TBPRD*phi/360
    EPwm2Regs.TBCTL.bit.PHSDIR = 0;
    EPwm2Regs.TBCTL.bit.SYNCOSEL = TB_SYNC_IN; // set up counter synchronism with other PWMs

    EPwm2Regs.TBCTR = 0x0000; // clear counter for initialization with zero
    EPwm2Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN; // sets up counter for up down mode (triangle waveform)
    EPwm2Regs.TBCTL.bit.PHSEN = TB_ENABLE ;        // ENable phase loading
    EPwm2Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;        // prescale, clock ratio to SYSCLKOUT. When the desired PWM frequency is too low, prescalling might be necessary
    EPwm2Regs.TBCTL.bit.CLKDIV = TB_DIV1;           //

    EPwm2Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;     // load registers in pwmA only when counter is ZERO or PRD
    EPwm2Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO_PRD;   //

    EPwm2Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;     // pwmB
    EPwm2Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO_PRD;   //

    EPwm2Regs.AQTSRCSEL.bit.T1SEL = 7; // enables EPWMxSYNCIN as T1 event trigger

    EPwm2Regs.AQCTLA.bit.PRD = AQ_NO_ACTION; // action qualify, desired action for the pin when the counter reaches a certain value (zero, PRD, or CMPA)
    EPwm2Regs.AQCTLA.bit.ZRO = AQ_NO_ACTION; //
    EPwm2Regs.AQCTLA.bit.CAU = AQ_CLEAR; //rising, when counter > CMPA, clear output (0)
    EPwm2Regs.AQCTLA.bit.CAD = AQ_SET; //falling, when counter < CMPA, set output (1)

    EPwm2Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC; // invert ePWMB signal from ePWMA, i.e., pwmB is complementary from pwmA
    EPwm2Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable dead-time between pwmA and pwmB
    EPwm2Regs.DBFED.bit.DBFED = PWM_DEADTIME;                 //falling dead-time period based in PRD, 100 = 1 us for TBPRD=2000
    EPwm2Regs.DBRED.bit.DBRED = PWM_DEADTIME;                 //rising dead-time period based in PRD

    // PWM 4

      EPwm4Regs.TBPRD = PWM_PERIOD;                 // In microseconds (us). Set timer period/ PWM frequency. PRD = (uCclock / (2xfsx2)), considering updown counter (CTR register), uCclock = 200 MHz
      EPwm4Regs.CMPA.bit.CMPA = PWM_HALF_PERIOD; // desired duty cycle, TBPRD >> 1 equals D = 0.5;

      EPwm4Regs.TBPHS.bit.TBPHS = 0;          // phase-shift between PWMs, TBPHS = TBPRD*phi/360
      EPwm4Regs.TBCTL.bit.PHSDIR = 0;
      EPwm4Regs.TBCTL.bit.SYNCOSEL = TB_SYNC_IN; // set up counter synchronism with other PWMs

      EPwm4Regs.TBCTR = 0x0000; // clear counter for initialization with zero
      EPwm4Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN; // sets up counter for up down mode (triangle waveform)
      EPwm4Regs.TBCTL.bit.PHSEN = TB_ENABLE ;        // ENable phase loading
      EPwm4Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;        // prescale, clock ratio to SYSCLKOUT. When the desired PWM frequency is too low, prescalling might be necessary
      EPwm4Regs.TBCTL.bit.CLKDIV = TB_DIV1;           //

      EPwm4Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;     // load registers in pwmA only when counter is ZERO or PRD
      EPwm4Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO_PRD;   //

      EPwm4Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;     // pwmB
      EPwm4Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO_PRD;   //

      EPwm4Regs.AQTSRCSEL.bit.T1SEL = 7;

      EPwm4Regs.AQCTLA.bit.PRD = AQ_NO_ACTION; // action qualify, desired action for the pin when the counter reaches a certain value (zero, PRD, or CMPA)
      EPwm4Regs.AQCTLA.bit.ZRO = AQ_NO_ACTION; //
      EPwm4Regs.AQCTLA.bit.CAU = AQ_CLEAR; //rising, when counter > CMPA, clear output (0)
      EPwm4Regs.AQCTLA.bit.CAD = AQ_SET; //falling, when counter < CMPA, set output (1)

      EPwm4Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC; // invert ePWMB signal from ePWMA, i.e., pwmB is complementary from pwmA
      EPwm4Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable dead-time between pwmA and pwmB
      EPwm4Regs.DBFED.bit.DBFED = PWM_DEADTIME;                 //falling dead-time period based in PRD, 100 = 1 us for TBPRD=2000
      EPwm4Regs.DBRED.bit.DBRED = PWM_DEADTIME;                 //rising dead-time period based in PRD

    // PWM 5

      EPwm5Regs.TBPRD = PWM_PERIOD;                 // In microseconds (us). Set timer period/ PWM frequency. PRD = (uCclock / (2xfsx2)), considering updown counter (CTR register), uCclock = 200 MHz
      EPwm5Regs.CMPA.bit.CMPA = PWM_HALF_PERIOD; // desired duty cycle, TBPRD >> 1 equals D = 0.5;

      EPwm5Regs.TBPHS.bit.TBPHS = PWM_PERIOD;          // 180 phase-shift between PWMs, TBPHS = TBPRD*phi/360
      EPwm5Regs.TBCTL.bit.PHSDIR = 0;
      EPwm5Regs.TBCTL.bit.SYNCOSEL = TB_SYNC_IN; // set up counter synchronism with other PWMs

      EPwm5Regs.TBCTR = 0x0000; // clear counter for initialization with zero
      EPwm5Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN; // sets up counter for up down mode (triangle waveform)
      EPwm5Regs.TBCTL.bit.PHSEN = TB_ENABLE ;        // ENable phase loading
      EPwm5Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;        // prescale, clock ratio to SYSCLKOUT. When the desired PWM frequency is too low, prescalling might be necessary
      EPwm5Regs.TBCTL.bit.CLKDIV = TB_DIV1;           //

      EPwm5Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;     // load registers in pwmA only when counter is ZERO or PRD
      EPwm5Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO_PRD;   //

      EPwm5Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;     // pwmB
      EPwm5Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO_PRD;   //

      EPwm5Regs.AQTSRCSEL.bit.T1SEL = 7;

      EPwm5Regs.AQCTLA.bit.PRD = AQ_NO_ACTION; // action qualify, desired action for the pin when the counter reaches a certain value (zero, PRD, or CMPA)
      EPwm5Regs.AQCTLA.bit.ZRO = AQ_NO_ACTION; //
      EPwm5Regs.AQCTLA.bit.CAU = AQ_CLEAR; //rising, when counter > CMPA, clear output (0)
      EPwm5Regs.AQCTLA.bit.CAD = AQ_SET; //falling, when counter < CMPA, set output (1)

      EPwm5Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC; // invert ePWMB signal from ePWMA, i.e., pwmB is complementary from pwmA
      EPwm5Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE; // enable dead-time between pwmA and pwmB
      EPwm5Regs.DBFED.bit.DBFED = PWM_DEADTIME;                 //falling dead-time period based in PRD, 100 = 1 us for TBPRD=2000
      EPwm5Regs.DBRED.bit.DBRED = PWM_DEADTIME;                 //rising dead-time period based in PRD


    EALLOW;
    CpuSysRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;
}



void Setup_ADC(void){
/*
  Uint16 acqps; // variable for number of samples in a window
  if (ADC_RESOLUTION_12BIT == AdcaRegs.ADCCTL2.bit.RESOLUTION)
    acqps = 256; //acqps = 14;  // 75 ns
  else // resolution is 16 bits
    acqps = 63;  // 320 ns

  EALLOW;
  CpuSysRegs.PCLKCR13.bit.ADC_A = 1; // enable clock for ADC A module
  AdcaRegs.ADCCTL2.bit.PRESCALE = 6; // set ADCCLK divider to /4
  AdcSetMode(ADC_ADCA, ADC_RESOLUTION_12BIT, ADC_SIGNALMODE_SINGLE); // function for configuration of ADC, single mode (1 pin reading)
  AdcaRegs.ADCCTL1.bit.INTPULSEPOS = 1; // Set interrupt pulse one cycle before result is finished
  AdcaRegs.ADCCTL1.bit.ADCPWDNZ = 1; // power up the ADC
  DELAY_US(1000);

  AdcaRegs.ADCSOC0CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC0CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC0CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOC1CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC1CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC1CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOC2CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC2CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC2CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOC3CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC3CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC3CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOC4CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC4CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC4CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOC5CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC5CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC5CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOC6CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC6CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC6CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOC7CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdcaRegs.ADCSOC7CTL.bit.ACQPS = acqps; // define number of sample window
  AdcaRegs.ADCSOC7CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdcaRegs.ADCSOCPRICTL.bit.SOCPRIORITY = 8;

  AdcaRegs.ADCINTSEL1N2.bit.INT1SEL = 7; //0x00; // end of SOC0 will set INT1 flag
  AdcaRegs.ADCINTSEL1N2.bit.INT1E = 1;      // enable INT1 flag
  AdcaRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;    // make sure INT1 flag is cleared
  EDIS;
  */


  Uint16 acqps; // variable for number of samples in a window
  if (ADC_RESOLUTION_12BIT == AdccRegs.ADCCTL2.bit.RESOLUTION)
    //acqps = 14;  // 75 ns
    acqps = 250;  // x ns
  else // resolution is 16 bits
    acqps = 63;  // 320 ns

  EALLOW;
  CpuSysRegs.PCLKCR13.bit.ADC_C = 1; // enable clock for ADC A module
  AdccRegs.ADCCTL2.bit.PRESCALE = 6; // set ADCCLK divider to /4
  AdcSetMode(ADC_ADCC, ADC_RESOLUTION_12BIT, ADC_SIGNALMODE_SINGLE); // function for configuration of ADC, single mode (1 pin reading)
  AdccRegs.ADCCTL1.bit.INTPULSEPOS = 1; // Set interrupt pulse one cycle before result is finished
  AdccRegs.ADCCTL1.bit.ADCPWDNZ = 1; // power up the ADC
  DELAY_US(1000);

  AdccRegs.ADCSOC0CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC0CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC0CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA
  //AdccRegs.ADCSOC0CTL.bit.TRIGSEL = 0; // software trigger
// /*
  AdccRegs.ADCSOC1CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC1CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC1CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdccRegs.ADCSOC2CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC2CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC2CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdccRegs.ADCSOC3CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC3CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC3CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdccRegs.ADCSOC4CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC4CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC4CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdccRegs.ADCSOC5CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC5CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC5CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdccRegs.ADCSOC6CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC6CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC6CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdccRegs.ADCSOC7CTL.bit.CHSEL = 3 ; //select channel 3 of ADC A
  AdccRegs.ADCSOC7CTL.bit.ACQPS = acqps; // define number of sample window
  AdccRegs.ADCSOC7CTL.bit.TRIGSEL = 5; //TRIG_SEL_ePWM1_SOCA; // trigger on ePWM1 SOCA

  AdccRegs.ADCSOCPRICTL.bit.SOCPRIORITY = 8;
// */
  AdccRegs.ADCINTSEL1N2.bit.INT1SEL = 7; // end of SOC7 will set INT1 flag
  AdccRegs.ADCINTSEL1N2.bit.INT1E = 1;      // enable INT1 flag
  AdccRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;    // make sure INT1 flag is cleared
  EDIS;

}


void ConfigureDAC(void){

  EALLOW;
  DacaRegs.DACCTL.bit.DACREFSEL = 1;
  DacaRegs.DACCTL.bit.LOADMODE = 0;
  EDIS;
  DacaRegs.DACVALS.all = 1200;
  EALLOW;
  DacaRegs.DACOUTEN.bit.DACOUTEN = 1;
  EDIS;
  DELAY_US(1000);
  EALLOW;
  DacaRegs.DACLOCK.all = 0x0000;
  EDIS;


}
