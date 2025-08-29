
// CODE WRITTEN BASED ON WANER WODSON YOUTUBE TUTORIALS
// https://www.youtube.com/watch?v=JDRp4eQkO3Y


/**
 * main.c
 */
#include "F2837xD_device.h"
#include "F2837xD_EPwm_defines.h"
#include "F2837xD_Pie_defines.h"

#include "F2837xD_cputimervars.h"

#include "F2837xD_epwm.h"
#include "Peripheral_Setup.h"
#include "F2837xD_Adc_defines.h"
#include "F2837xD_adc.h"
#include "math.h"

uint32_t count = 0; // unsigned integer 32 bits
uint32_t count_test = 0; // unsigned integer 32 bits
float theta_deg = 0;
int phase_shift = 0;

float theta_deg_int = 0;
int phase_shift_int = 0;

int protection = 0;

float adc_reading;
float adc_reading_avg;
float Vo_m = 0;
float Vo_m_avg = 0;
float Vo_m_real_avg = 0;
uint16_t plot[100] ;
//uint16_t *adc = &Vo_m;

uint32_t index = 0 ;

int i;
int N=32; //Number of samples
int signal_sample[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
float LP_filter[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
float LP_filter_sum = 0;
float LP_filter_avg_sum = 0;
float LP_filter_avg = 0;
//float k1 = 0.4665; // fc = 1 kHz, ZOH
//float k2 = 0.5335;
//float k1 = 0.0609; //fc = 100 Hz, ZOH
//float k2 = 0.9391;
//float k1 = 0.2438; // fc = 1 kHz, TUSTIN
//float k2 = 0.5124;
float k1 = 0.1358; // fc = 500 Hz, TUSTIN
float k2 = 0.7283;

float LP_filter_yn = 0;
float LP_filter_xn = 0;
float LP_filter_yn1 = 0;
float LP_filter_xn1 = 0;
float LP_filter_yn_volts = 0;


float moving_avg_signal_sample[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; 
float moving_avg = 0;
float moving_avg_sum = 0;
float moving_avg_real = 0;

double signal_sample_avg = 0;


float bit2Vo = (3.0/4096.0);
//float bit2Vo_pol[3] = {-5.2753, 153.1016, 0.1731};
//float bit2Vo_pol[3] = {-7.9725, 165.6642, -3.806};
float bit2Vo_pol[3] = {-3.5845, 151.3435, 1.3115};
float LP_filter_avg_real = 0;


float Vo = 0; // output voltage measured 
float Vo_teste = 0; // output voltage measured 

// DPS mCSPT algorithm variables
int alg_start = 0;
int alg_end = 0;
float Vo_ref = 50; // output voltage reference
float Vtol = 1; // Voltage tolerance
float upper_vo_limit = 0;
float lower_vo_limit = 0;
int steadystate = 0;

int Tw = 1; // flag variable for 1 second waiting period configured with timer0
float phi_step = 1; // external phase-shift step (in degrees)
float phi_int_step = 1; // internal phase-shift step (in degrees)
int flag_ext_step = 0;
int flag_int_step = 0;

float theta_deg_initial = 0;
float theta_deg_int_initial = 0;
float theta_deg_final = 0;
float theta_deg_int_final = 0;


const int NL = 10;
const float NUM[10] = {
   0.001756807673,-0.008235667832,  0.01792298257, -0.02095705457, 0.009619504213,
   0.009619504213, -0.02095705457,  0.01792298257,-0.008235667832, 0.001756807673
};
const int DL = 10;
const float DEN[10] = {
                1,   -(-7.310033321),    -(24.31672287),    -(-48.2035408),    -(62.65714645),
     -(-55.32103729),    -(33.15006638),   -(-12.99282169),    -(3.021174908),   -(-0.317465663)
};
float LP_filter_xn2 = 0; 
float LP_filter_yn2 = 0;
float LP_filter_xn3 = 0;
float LP_filter_yn3 = 0;
float LP_filter_xn4 = 0;
float LP_filter_yn4 = 0;
float LP_filter_xn5 = 0;
float LP_filter_yn5 = 0;
float LP_filter_xn6 = 0;
float LP_filter_yn6 = 0;
float LP_filter_xn7 = 0;
float LP_filter_yn7 = 0;
float LP_filter_xn8 = 0;
float LP_filter_yn8 = 0;
float LP_filter_xn9 = 0;
float LP_filter_yn9 = 0;





__interrupt void isr_adc_output_voltage(void);
__interrupt void isr_cpu_timer0(void);
__interrupt void isr_cpu_timer1(void);

int main(void){
    InitSysCtrl();          // Initialize System Control

    DINT;                   // Disable all CPU interrupts (global)
    InitPieCtrl();          // Initialize the PIE control registers to their default state
    IER = 0X0000;           // Disable CPU interrupts
    IFR = 0X0000;           // Clear all CPU interrupt flags
    InitPieVectTable();     // Initialize the PIE vector table

    Setup_GPIO();
    Setup_ePWM();
    Setup_ADC();
    ConfigureDAC();

    EALLOW;
    //PieVectTable.ADCA1_INT = &isr_adc_output_voltage; // call given function when adc interrupt is activated;
    //PieCtrlRegs.PIEIER1.bit.INTx1 = 1;   // enable interrupt column 3 of line 10 , ADC A3     , spruhm8k page 98
    PieVectTable.ADCC1_INT = &isr_adc_output_voltage; // call given function when adc interrupt is activated;
    PieCtrlRegs.PIEIER1.bit.INTx3 = 1;   // enable interrupt column 3 of line 10 , ADC A3     , spruhm8k page 98
    PieVectTable.TIMER0_INT = &isr_cpu_timer0;
    PieCtrlRegs.PIEIER1.bit.INTx7 = 1;
    //PieVectTable.TIMER1_INT = &isr_cpu_timer1;

    EDIS;
    IER |= (M_INT1); // enable interruptions of line 1
    //IER |= (M_INT1 + M_INT13); // enable interruptions of line 1 AND TIMER1


    InitCpuTimers(); 
    ConfigCpuTimer(&CpuTimer0, 200, 2000000); // 2 second timer
    //ConfigCpuTimer(&CpuTimer1, 200, 100); // 100u  second timer
    CpuTimer0Regs.TCR.all = 0x4001; // enables CPU timer interrupt
    //CpuTimer1Regs.TCR.all = 0x4000; // enables CPU timer interrupt


    EINT;                   // Enable Global interrupts INTM
    ERTM;                   // Enable Global Realtime interrupt DBGM

    //GpioDataRegs.GPBDAT.bit.GPIO34 = 1; // turns off Red LED
    //GpioDataRegs.GPBTOGGLE.bit.GPIO34 = 0; // turns off RED led
    //GpioDataRegs.GPADAT.bit.GPIO31 = 0; // turns on Blue LED


    //upper_vo_limit = Vo_ref + Vtol;
    //lower_vo_limit = Vo_ref - Vtol;

    GpioDataRegs.GPBDAT.bit.GPIO34 = 1; // turns off red led

    GpioDataRegs.GPADAT.bit.GPIO14 = 0;

    while(1)                //infinite loop for the main code to be used for the application
   {
       upper_vo_limit = Vo_ref + Vtol;
       lower_vo_limit = Vo_ref - Vtol;

        //if(EPwm1Regs.TBCTR == 0)
        //{count_test++;}
        //if(count_test == 3)
        //{AdccRegs.ADCSOCFRC1.bit.SOC0 = 1; count_test = 0;}
        


        if(protection == 1)
        {

            EPwm1Regs.DBCTL.bit.POLSEL = DB_ACTV_HI;
            EPwm2Regs.DBCTL.bit.POLSEL = DB_ACTV_HI;
            EPwm4Regs.DBCTL.bit.POLSEL = DB_ACTV_HI;
            EPwm5Regs.DBCTL.bit.POLSEL = DB_ACTV_HI;
            EPwm1Regs.CMPA.bit.CMPA = 0; // ZERO duty cycle
            EPwm2Regs.CMPA.bit.CMPA = 0; // ZERO duty cycle
            EPwm4Regs.CMPA.bit.CMPA = 0; // ZERO duty cycle
            EPwm5Regs.CMPA.bit.CMPA = 0; // ZERO duty cycle
        }

        //-----------------------------------------------------------------------------------------------------------------------
        // mCSPT algorithm
        if(alg_start == 1 && alg_end == 0)
        {
            GpioDataRegs.GPBDAT.bit.GPIO34 = 0; // turns on red led

            if(theta_deg == theta_deg_int)
            { 
                theta_deg = theta_deg_final;
                theta_deg_int = theta_deg_int_final;
                alg_end = 1;
                alg_start = 0;
                flag_ext_step = 0;
                flag_int_step = 0;
            }

            if(Vo > lower_vo_limit && Vo < upper_vo_limit) // condition of output voltage in steady state
            {steadystate = 1; 
            //flag_ext_step = 1; 
            flag_int_step = 0;
            //theta_deg_final = theta_deg;
            //theta_deg_int_final = theta_deg_int;
            }
            if (steadystate == 1 && Tw == 0)
            {count++;}
            if (steadystate == 0 && Tw == 0)
            {count = 0;}
            if (count==5) // waits for a count of x consecutives steady state readings before storing the phase-shift values
            {theta_deg_final = theta_deg;
            theta_deg_int_final = theta_deg_int;
            count = 0;
            flag_ext_step = 1; }

            if(Vo < lower_vo_limit ) // condition of output voltage out of steady state
            {steadystate = 0; 
            flag_ext_step = 0; 
            flag_int_step = 1;}

            if(Vo > upper_vo_limit) // condition of output voltage out of steady state
            {steadystate = 0; 
            flag_ext_step = 1; 
            flag_int_step = 0;}

            if(flag_ext_step == 1 && Tw == 0 && flag_int_step == 0) // external phase-shift decrement
            {theta_deg = theta_deg - phi_step; 
            Tw = 1;
            }

            if(flag_int_step == 1 && Tw == 0 && flag_ext_step == 0) // internal phase-shift decrement
            {theta_deg_int = theta_deg_int - phi_int_step;
            Tw = 1;}

        }

        //if(Tw == 0)
        //{GpioDataRegs.GPBDAT.bit.GPIO34 = 1;}
        //if(Tw == 1)
        //{GpioDataRegs.GPBDAT.bit.GPIO34 = 0;}

        if(alg_end == 1 && alg_start == 0)
        {GpioDataRegs.GPBDAT.bit.GPIO34 = 1;} // turns off red led

        //-----------------------------------------------------------------------------------------------------------------------

        // applying phase-shift to PWM signals
        if(theta_deg > 20)
        {theta_deg = 20; }
        if(theta_deg < 3)
        {theta_deg = 3; }

        if(theta_deg_int > 90)
        {theta_deg_int = 90; }
        if(theta_deg_int < 0)
        {theta_deg_int = 0; }


        if(theta_deg_int >= 0 && theta_deg >= 0)
        {

             //if(EPwm1Regs.TBCTR == PWM_PERIOD)//if(EPwm1Regs.TBCTR == PWM_PERIOD || EPwm1Regs.TBCTR == 0)
            //{
                phase_shift_int = (int) ( ((theta_deg_int/180)*PWM_PERIOD));
                phase_shift = (int) ((theta_deg/180)*PWM_PERIOD);
        
                EPwm2Regs.TBCTL.bit.PHSDIR = TB_UP; // changes sign of phase to positive
                EPwm2Regs.TBPHS.bit.TBPHS = PWM_PERIOD - phase_shift_int; // 180 + phase-shift

                EPwm4Regs.TBCTL.bit.PHSDIR = TB_DOWN; // changes sign of phase to positive
                EPwm4Regs.TBPHS.bit.TBPHS = phase_shift  ; // 0 + phase-shift

                EPwm5Regs.TBCTL.bit.PHSDIR = TB_UP; // changes sign of phase to negative
                EPwm5Regs.TBPHS.bit.TBPHS = PWM_PERIOD  - phase_shift - phase_shift_int ; //360 - phase-shift


                // preventing pwm to remain active when changing phase-shift near duty cycle 
                if( PWM_HALF_PERIOD <  EPwm2Regs.TBPHS.bit.TBPHS )
                {EPwm2Regs.AQCTLA2.bit.T1U = 1;} // set output to low 
                if( PWM_HALF_PERIOD >  EPwm2Regs.TBPHS.bit.TBPHS )
                {EPwm2Regs.AQCTLA2.bit.T1U = 0;} // do nothing 

                if( PWM_HALF_PERIOD <  EPwm5Regs.TBPHS.bit.TBPHS )
                {EPwm5Regs.AQCTLA2.bit.T1U = 1;} // set output to low 
                if( PWM_HALF_PERIOD >  EPwm5Regs.TBPHS.bit.TBPHS )
                {EPwm5Regs.AQCTLA2.bit.T1U = 0;} // do nothing 
                
                
            //}


        

        //if(alg_start==1 && EPwm1Regs.TBCTR == 0 )
        //{GpioDataRegs.GPADAT.bit.GPIO14 = 1;}

        //phase_shift_int = (int) ( ((theta_deg_int/180)*PWM_PERIOD));
        //phase_shift = (int) ((theta_deg/180)*PWM_PERIOD);
        
        //EPwm2Regs.TBCTL.bit.PHSDIR = TB_UP; // changes sign of phase to positive
        //EPwm2Regs.TBPHS.bit.TBPHS = PWM_PERIOD - phase_shift_int; // 180 + phase-shift

        //EPwm4Regs.TBCTL.bit.PHSDIR = TB_DOWN; // changes sign of phase to positive
        //EPwm4Regs.TBPHS.bit.TBPHS = phase_shift  ; // 0 + phase-shift

        //EPwm5Regs.TBCTL.bit.PHSDIR = TB_UP; // changes sign of phase to negative
        //EPwm5Regs.TBPHS.bit.TBPHS = PWM_PERIOD  - phase_shift - phase_shift_int ; //360 - phase-shift

        }

   }


	return 0;
}


__interrupt void isr_adc_output_voltage(void){

GpioDataRegs.GPATOGGLE.bit.GPIO14 = 1;
//adc_reading = (float) AdccResultRegs.ADCRESULT0;
adc_reading = (float) (AdccResultRegs.ADCRESULT0 + AdccResultRegs.ADCRESULT1 + AdccResultRegs.ADCRESULT2 + AdccResultRegs.ADCRESULT3 + AdccResultRegs.ADCRESULT4 + AdccResultRegs.ADCRESULT5 + AdccResultRegs.ADCRESULT6 + AdccResultRegs.ADCRESULT7)/8;
//adc_reading = (float) AdccResultRegs.ADCRESULT7;

Vo_m = bit2Vo_pol[0]*( (bit2Vo*adc_reading)*(bit2Vo*adc_reading) ) + bit2Vo_pol[1]*(bit2Vo*adc_reading) + bit2Vo_pol[2];

//signal_sample[index] = bit2Vo_pol[0]*(((bit2Vo*((int) AdccResultRegs.ADCRESULT0)))*((bit2Vo*((int) AdccResultRegs.ADCRESULT0)))) + bit2Vo_pol[1]*((bit2Vo*((int) AdccResultRegs.ADCRESULT0))) + bit2Vo_pol[2];
//[index] = bit2Vo_pol[0]*(((bit2Vo*adc_reading))*((bit2Vo*adc_reading))) + bit2Vo_pol[1]*(bit2Vo*adc_reading) + bit2Vo_pol[2];

/*
//LP_filter_xn = ((int) AdccResultRegs.ADCRESULT0) ; //TUSTIN, current sample
LP_filter_xn =  adc_reading ; //TUSTIN, current sample
LP_filter_yn = k1*LP_filter_xn + k1*LP_filter_xn1 + k2*LP_filter_yn1; //TUSTIN, current low-pass filter output
LP_filter_yn_volts = bit2Vo*LP_filter_yn;
LP_filter_xn1 = LP_filter_xn; // storing current sample for next iteration
LP_filter_yn1 = LP_filter_yn; // storing current output for next iteration
LP_filter[index] = LP_filter_yn;
*/
LP_filter_xn =  adc_reading ; //TUSTIN, current sample

LP_filter_yn = NUM[0]*LP_filter_xn + NUM[1]*LP_filter_xn1 + NUM[2]*LP_filter_xn2 + NUM[3]*LP_filter_xn3 + NUM[4]*LP_filter_xn4 + NUM[5]*LP_filter_xn5 + NUM[6]*LP_filter_xn6 + NUM[7]*LP_filter_xn7 + NUM[8]*LP_filter_xn8 + NUM[9]*LP_filter_xn9 + DEN[1]*LP_filter_yn1 + DEN[2]*LP_filter_yn2 + DEN[3]*LP_filter_yn3 + DEN[4]*LP_filter_yn4 + DEN[5]*LP_filter_yn5 + DEN[6]*LP_filter_yn6 + DEN[7]*LP_filter_yn7 + DEN[8]*LP_filter_yn8 + DEN[9]*LP_filter_yn9 ; //TUSTIN, current low-pass filter output

LP_filter_yn_volts = bit2Vo*LP_filter_yn;
LP_filter_xn1 = LP_filter_xn; // storing current sample for next iteration
LP_filter_yn1 = LP_filter_yn; // storing current output for next iteration
LP_filter_xn2 = LP_filter_xn1; 
LP_filter_yn2 = LP_filter_yn1;
LP_filter_xn3 = LP_filter_xn2; 
LP_filter_yn3 = LP_filter_yn2;
LP_filter_xn4 = LP_filter_xn3; 
LP_filter_yn4 = LP_filter_yn3;
LP_filter_xn5 = LP_filter_xn4; 
LP_filter_yn5 = LP_filter_yn4;
LP_filter_xn6 = LP_filter_xn5; 
LP_filter_yn6 = LP_filter_yn5;
LP_filter_xn7 = LP_filter_xn6; 
LP_filter_yn7 = LP_filter_yn6;
LP_filter_xn8 = LP_filter_xn7; 
LP_filter_yn8 = LP_filter_yn7;
LP_filter_xn9 = LP_filter_xn8; 
LP_filter_yn9 = LP_filter_yn8;        
LP_filter[index] = LP_filter_yn;









/*
for (i=N; i>=1; i--)
    {moving_avg_signal_sample[i] = moving_avg_signal_sample[i-1];}
//moving_avg_signal_sample[0] = signal_sample[index];
moving_avg_signal_sample[0] = LP_filter_yn;
moving_avg = ((moving_avg_signal_sample[0]+moving_avg_signal_sample[1]+moving_avg_signal_sample[2]+moving_avg_signal_sample[3]+moving_avg_signal_sample[4]+moving_avg_signal_sample[5]+moving_avg_signal_sample[6]+moving_avg_signal_sample[7]+moving_avg_signal_sample[8]+moving_avg_signal_sample[9]+moving_avg_signal_sample[10]+moving_avg_signal_sample[11]+moving_avg_signal_sample[12]+moving_avg_signal_sample[13] + moving_avg_signal_sample[14]+moving_avg_signal_sample[15]  + moving_avg_signal_sample[16]+moving_avg_signal_sample[17]+moving_avg_signal_sample[18]+moving_avg_signal_sample[19]+moving_avg_signal_sample[20]+moving_avg_signal_sample[21]+moving_avg_signal_sample[22]+moving_avg_signal_sample[23]+moving_avg_signal_sample[24]+moving_avg_signal_sample[25]+moving_avg_signal_sample[26]+moving_avg_signal_sample[27]+moving_avg_signal_sample[28]+moving_avg_signal_sample[29]+moving_avg_signal_sample[30]+moving_avg_signal_sample[31] )/N);
moving_avg_real = bit2Vo_pol[0]*(((bit2Vo*moving_avg))*((bit2Vo*moving_avg))) + bit2Vo_pol[1]*(bit2Vo*moving_avg) + bit2Vo_pol[2];
*/
index++;
if (index == N)
{    
    index = 0;
    //average of 32 stored values of the low-pass filter output
    LP_filter_avg = bit2Vo*((LP_filter[0] + LP_filter[1] + LP_filter[2] + LP_filter[3] + LP_filter[4] + LP_filter[5] + LP_filter[6] + LP_filter[7]+LP_filter[8] + LP_filter[9] + LP_filter[10] + LP_filter[11] + LP_filter[12] + LP_filter[13] + LP_filter[14] + LP_filter[15] + LP_filter[16] + LP_filter[17] + LP_filter[18] + LP_filter[19] + LP_filter[20] + LP_filter[21] + LP_filter[22] + LP_filter[23]+LP_filter[24] + LP_filter[25] + LP_filter[26] + LP_filter[27] + LP_filter[28] + LP_filter[29] + LP_filter[30] + LP_filter[31])/N);
    LP_filter_avg_real = bit2Vo_pol[0]*((LP_filter_avg)*(LP_filter_avg)) + bit2Vo_pol[1]*(LP_filter_avg) + bit2Vo_pol[2];
    Vo = LP_filter_avg_real;

    // average 
    //signal_sample_avg = (((float)(signal_sample[0]+signal_sample[1]+signal_sample[2]+signal_sample[3]+signal_sample[4]+signal_sample[5]+signal_sample[6]+signal_sample[7]+signal_sample[8]+signal_sample[9]+signal_sample[10]+signal_sample[11]+signal_sample[12]+signal_sample[13] + signal_sample[14]+signal_sample[15]  + signal_sample[16]+signal_sample[17]+signal_sample[18]+signal_sample[19]+signal_sample[20]+signal_sample[21]+signal_sample[22]+signal_sample[23]+signal_sample[24]+signal_sample[25]+signal_sample[26]+signal_sample[27]+signal_sample[28]+signal_sample[29]+signal_sample[30]+signal_sample[31] ))/N);

}



if(signal_sample_avg >= 390.0 || LP_filter_avg >= 390.0)
{ protection = 1;}
GpioDataRegs.GPATOGGLE.bit.GPIO14 = 1;

AdccRegs.ADCINTFLGCLR.bit.ADCINT1 = 1 ; //clear INT1 flag
PieCtrlRegs.PIEACK.bit.ACK1=1;
}

__interrupt void isr_cpu_timer0(void)
{
    GpioDataRegs.GPATOGGLE.bit.GPIO31 = 1; // blinks blue led
    //GpioDataRegs.GPBTOGGLE.bit.GPIO34 = 1;

    //Tw = !Tw ;
    Tw = 0;

    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
}

__interrupt void isr_cpu_timer1(void)
{
    //GpioDataRegs.GPATOGGLE.bit.GPIO31 = 1; // blinks blue led
    //GpioDataRegs.GPBTOGGLE.bit.GPIO34 = 1;
    //GpioDataRegs.GPATOGGLE.bit.GPIO14 = 1;


    
}