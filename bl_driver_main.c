/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "math.h"

#include "fsl_debug_console.h"
#include "board.h"
#include "app.h"
#include "fsl_eqdc.h"
#include "fsl_pwm.h"
#include "fsl_lpadc.h"

#include "eqdc_conf.h"
#include "adc_conf.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#ifndef PI
#define PI 3.14159265358979323846f
#endif

#define TWO_PI    6.283185307f
#define TWO_PI_3  2.094395102f

#define LUT_SIZE 3600U

#define ADC_CAL_SAMPLES 1024U

#define ADC_VREF             3.3f
#define ADC_FULL_SCALE       65536.0f
#define CURRENT_SENSITIVITY  0.05f

#define INV_SQRT3            0.57735026919f
#define SQRT3_2              0.86602540378f

#define ADC_TO_AMPERE       (ADC_VREF / (ADC_FULL_SCALE * CURRENT_SENSITIVITY))

#define CONTROL_TS    0.00005f
#define VOLTAGE_MAX   0.57735026919f

/* Definition for default PWM frequence in hz. */
#ifndef APP_DEFAULT_PWM_FREQUENCY
#define APP_DEFAULT_PWM_FREQUENCY (20000UL)
#endif

/* DEMO_PWM_DISABLE_MAP_OP: Operator, it can be define as '~') in app.h */
#ifndef DEMO_PWM_DISABLE_MAP_OP
#define DEMO_PWM_DISABLE_MAP_OP
#endif
/*******************************************************************************
 * Prototypes
 ******************************************************************************/

 typedef struct
    {
    float kp;
    float ki_ts;
    float integral;
    } PI_Controller_t;

/*******************************************************************************
 * Variables
 ******************************************************************************/

volatile uint32_t mCurPosValue = 0;
volatile int16_t  mCurPosDifference = 0;
volatile uint16_t mPeriod = 0;
volatile uint16_t mLastEdge = 0;

volatile float motor_rpm = 0.0f;

static bool speed_valid = false;
static int8_t old_direction = 0;

static volatile float amplitude;
static volatile float delta_theta;

static float amplitude_max, amplitude_normalized;
static float f_e, f_pwm;
static float cos_lut[LUT_SIZE];


static volatile bool adc_cal_active = false;
static volatile uint32_t adc_cal_count = 0;

volatile uint16_t adc_u = 0;
volatile uint16_t adc_v = 0;
volatile uint16_t adc_w = 0;
volatile uint16_t adc_dc = 0;

static volatile uint32_t adc_sum_u = 0;
static volatile uint32_t adc_sum_v = 0;
static volatile uint32_t adc_sum_w = 0;

volatile int32_t adc_offset_u = 0;
volatile int32_t adc_offset_v = 0;
volatile int32_t adc_offset_w = 0;

volatile int32_t current_raw_u = 0;
volatile int32_t current_raw_v = 0;
volatile int32_t current_raw_w = 0;

volatile float current_u = 0.0f;
volatile float current_v = 0.0f;
volatile float current_w = 0.0f;
volatile float current_sum = 0.0f;

volatile float current_alpha = 0.0f;
volatile float current_beta  = 0.0f;

volatile float voltage_d = 0.0f;
volatile float voltage_q = 0.0f;

volatile float current_d = 0.0f;
volatile float current_q = 0.0f;

volatile float current_d_avg = 0.0f;
volatile float current_q_avg = 0.0f;

static volatile uint32_t lut_index = 0U;

volatile bool g_LpadcConversionCompletedFlag = false;
volatile uint32_t g_LpadcInterruptCounter    = 0U;

//Controller
//static PI_Controller_t pi_d = {0.01f, 0.00005f, 0.0f};
//static PI_Controller_t pi_q = {0.01f, 0.00005f, 0.0f};
static PI_Controller_t pi_d = {0.01f, 0.00000f, 0.0f};
static PI_Controller_t pi_q = {0.01f, 0.00000f, 0.0f};

//volatile float id_ref = 0.0f;
//volatile float iq_ref = 0.0f;
volatile float id_ref = 4.7f;
volatile float iq_ref = -0.97f;

volatile float vd_pi = 0.0f;
volatile float vq_pi = 0.0f;


/*******************************************************************************
 * Code
 ******************************************************************************/
static void PWM_DRV_Init3PhPwm(void)
    {
    uint16_t deadTimeVal;
    pwm_signal_param_t pwmSignal[2];
    uint32_t pwmSourceClockInHz;
    uint32_t pwmFrequencyInHz = APP_DEFAULT_PWM_FREQUENCY;

    pwmSourceClockInHz = PWM_SRC_CLK_FREQ;

    /* Set deadtime count, we set this to about 650ns */
    deadTimeVal = ((uint64_t)pwmSourceClockInHz * 1000) / 1000000000;

    pwmSignal[0].pwmChannel       = kPWM_PwmA;
    pwmSignal[0].level            = kPWM_HighTrue;
    pwmSignal[0].dutyCyclePercent = 50; /* 1 percent dutycycle */
    pwmSignal[0].deadtimeValue    = deadTimeVal;
    pwmSignal[0].faultState       = kPWM_PwmFaultState0;
    pwmSignal[0].pwmchannelenable = true;

    pwmSignal[1].pwmChannel = kPWM_PwmB;
    pwmSignal[1].level      = kPWM_HighTrue;

    /* Dutycycle field of PWM B does not matter as we are running in PWM A complementary mode */
    pwmSignal[1].dutyCyclePercent = 50;
    pwmSignal[1].deadtimeValue    = deadTimeVal;
    pwmSignal[1].faultState       = kPWM_PwmFaultState0;
    pwmSignal[1].pwmchannelenable = true;

    /*********** PWMA_SM0 - phase A, configuration, setup 2 channel as an example ************/
    PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_0, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz,
                 pwmSourceClockInHz);

    /*********** PWMA_SM1 - phase B configuration, setup PWM 2 channel */
    PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_1, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz,
                 pwmSourceClockInHz / (1 << DEMO_PWM_CLOCK_DEVIDER));

    /*********** PWMA_SM2 - phase C configuration, setup PWM 2 channel */
    PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_2, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz,
                 pwmSourceClockInHz / (1 << DEMO_PWM_CLOCK_DEVIDER));

    PWM_OutputTriggerEnable(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_ValueRegister_0, true);
    }


void Encoder_Update(void)
    {
    mCurPosDifference = (int16_t)EQDC_GetPositionDifference(QDC0);

    mCurPosValue = EQDC_GetHoldPosition(QDC0);

    mPeriod = EQDC_GetHoldPositionDifferencePeriod(QDC0);

    mLastEdge = EQDC_GetHoldLastEdgeTime(QDC0);

    // Encoder fermo
    if (mLastEdge == EQDC_C_TIMEOUT)
        {
        motor_rpm = 0.0f;
        speed_valid = false;
        return;
        }

    // Nessun nuovo conteggio
    if (mCurPosDifference == 0)
        return;

    int8_t direction =
        (mCurPosDifference > 0) ? 1 : -1;

    // Primo fronte o inversione del verso
    if (!speed_valid || direction != old_direction)
        {
        speed_valid = true;
        old_direction = direction;
        motor_rpm = 0.0f;
        return;
        }

    // Verifica validità della misura temporale
    if ((mPeriod != 0U) &&
        (mPeriod != EQDC_C_TIMEOUT))
        {
        motor_rpm = EQCD_C_GetRpmFactor() * mCurPosDifference / mPeriod;
        }
    }

void ADC_CurrentCalibration(void)
    {
    adc_cal_active = false;

    adc_sum_u = 0;
    adc_sum_v = 0;
    adc_sum_w = 0;

    adc_cal_count = 0;
    adc_cal_active = true;

    while (adc_cal_active)
        {
        __NOP();
        }

    adc_offset_u = (adc_sum_u + ADC_CAL_SAMPLES / 2U) / ADC_CAL_SAMPLES;

    adc_offset_v = (adc_sum_v + ADC_CAL_SAMPLES / 2U) / ADC_CAL_SAMPLES;

    adc_offset_w = (adc_sum_w + ADC_CAL_SAMPLES / 2U) / ADC_CAL_SAMPLES;
    }

static inline float PI_Update(PI_Controller_t *pi, float error)
    {
    pi->integral += pi->ki_ts * error;

    return pi->kp * error + pi->integral;
    }

void FLEXPWM0_SUBMODULE0_IRQHandler(void)
    {
    static float theta = 0.0f;

    uint8_t pwm_0, pwm_1, pwm_2;

    float duty_0, duty_1, duty_2;
    float offset, vmax, vmin, vu, vv, vw;

    GPIO_PinWrite(GPIO2, 4U, 1U);

    PWM_ClearStatusFlags(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1Flag);

    // Encoder_Update();

    theta += delta_theta;

    if (theta >= TWO_PI)
        theta -= TWO_PI;
    else if (theta < 0.0f)
        theta += TWO_PI;

    // LUT index
    uint32_t index = (uint32_t)(theta * (LUT_SIZE / TWO_PI));

    if (index >= LUT_SIZE)
        index -= LUT_SIZE;

    lut_index = index;

    uint32_t sin_index = index + 2700U;

    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    float cos_theta = cos_lut[index];
    float sin_theta = cos_lut[sin_index];

    float vd_ref = amplitude;
    float vq_ref = 0.0f;

    // Inverse Park
    float valpha = vd_ref * cos_theta - vq_ref * sin_theta;

    float vbeta  = vd_ref * sin_theta + vq_ref * cos_theta;

    // Inverse Clarke
    float a = -0.5f * valpha;
    float b = SQRT3_2 * vbeta;

    vu = valpha;
    vv = a + b;
    vw = a - b;

    // Maximum and minimum
    vmax = vu;
    vmin = vu;

    if (vv > vmax) vmax = vv;
    if (vw > vmax) vmax = vw;

    if (vv < vmin) vmin = vv;
    if (vw < vmin) vmin = vw;

    // SVPWM
    offset = -0.5f * (vmax + vmin);

    duty_0 = 0.5f + (vu + offset);
    duty_1 = 0.5f + (vv + offset);
    duty_2 = 0.5f + (vw + offset);

    pwm_0 = (uint8_t)(duty_0 * 100.0f + 0.5f);
    pwm_1 = (uint8_t)(duty_1 * 100.0f + 0.5f);
    pwm_2 = (uint8_t)(duty_2 * 100.0f + 0.5f);

    PWM_UpdatePwmDutycycle(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_0);
    PWM_UpdatePwmDutycycle(BOARD_PWM_BASEADDR, kPWM_Module_1, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_1);
    PWM_UpdatePwmDutycycle(BOARD_PWM_BASEADDR, kPWM_Module_2, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_2);

    PWM_SetPwmLdok(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2, true);

    GPIO_PinWrite(GPIO2, 4U, 0U);

    SDK_ISR_EXIT_BARRIER;
    }

void ADC0_IRQHandler(void)
    {
    GPIO_PinWrite(GPIO2, 0U, 1U);

    uint32_t index = lut_index;

    lpadc_conv_result_t result;
    uint16_t adc_values[4];

    for (uint8_t i = 0; i < 4U; i++)
        {
        if (!LPADC_GetConvResult(ADC0, &result))
            {
            GPIO_PinWrite(GPIO2, 0U, 0U);
            SDK_ISR_EXIT_BARRIER;
            return;
            }

        adc_values[i] = result.convValue;
        }

    adc_u  = adc_values[0];
    adc_v  = adc_values[1];
    adc_w  = adc_values[2];
    adc_dc = adc_values[3];

    // Offset calibration
    if (adc_cal_active)
        {
        adc_sum_u += adc_values[0];
        adc_sum_v += adc_values[1];
        adc_sum_w += adc_values[2];

        adc_cal_count++;

        if (adc_cal_count >= ADC_CAL_SAMPLES)
            adc_cal_active = false;

        GPIO_PinWrite(GPIO2, 0U, 0U);
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    // Offset compensation
    int32_t raw_u = (int32_t)adc_values[0] - adc_offset_u;

    int32_t raw_v = (int32_t)adc_values[1] - adc_offset_v;

    int32_t raw_w = (int32_t)adc_values[2] - adc_offset_w;

    // Clarke
    float ialpha = (float)raw_u * ADC_TO_AMPERE;

    float ibeta = (float)(raw_v - raw_w) * (ADC_TO_AMPERE * INV_SQRT3);

    // Publish results
    current_alpha = ialpha;
    current_beta  = ibeta;

    // LUT
    uint32_t sin_index = index + 2700U;

    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    float cos_theta = cos_lut[index];
    float sin_theta = cos_lut[sin_index];

    // Park
    float id =  ialpha * cos_theta + ibeta  * sin_theta;
    float iq = -ialpha * sin_theta + ibeta  * cos_theta;

    // Publish results
    current_d = id;
    current_q = iq;

    // Current errors

    float error_d = id_ref - id;
    float error_q = iq_ref - iq;

    // PI controllers
    float vd = PI_Update(&pi_d, error_d);
    float vq = PI_Update(&pi_q, error_q);

    /*
    // Voltage vector limitation
    float v_squared = vd * vd + vq * vq;

    if (v_squared > VOLTAGE_MAX * VOLTAGE_MAX)
        {
        float scale = VOLTAGE_MAX / sqrtf(v_squared);

        float vd_sat = vd * scale;
        float vq_sat = vq * scale;

        // Anti-windup: integral tracking

        pi_d.integral += vd_sat - vd;
        pi_q.integral += vq_sat - vq;

        vd = vd_sat;
        vq = vq_sat;
        }
        */

    // Publish PI outputs
    vd_pi = vd;
    vq_pi = vq;

    g_LpadcInterruptCounter++;
    g_LpadcConversionCompletedFlag = true;

    GPIO_PinWrite(GPIO2, 0U, 0U);

    SDK_ISR_EXIT_BARRIER;
    }

/*!
 * @brief Main function
 */


int main(void)
    {
    int frequency = 20;

    /* Structure of initialize PWM */
    pwm_config_t pwmConfig;
    pwm_fault_param_t faultConfig;
    //uint32_t pwmVal = 4;

    /* Board pin, clock, debug console init */
    BOARD_InitHardware();

    ADC_C_Config();
    EQDC_C_Config();

    CLOCK_EnableClock(kCLOCK_GateGPIO2);

    RESET_ReleasePeripheralReset(kGPIO2_RST_SHIFT_RSTn);

    gpio_pin_config_t gpio_config = {
        kGPIO_DigitalOutput,
        0U
        };

    GPIO_PinInit(GPIO2, 0U, &gpio_config);
    GPIO_PinInit(GPIO2, 4U, &gpio_config);

    PRINTF("MCUX SDK version: %s\r\n", MCUXSDK_VERSION_FULL_STR);

    PRINTF("FlexPWM driver example\n");
    /*
     * pwmConfig.enableDebugMode = false;
     * pwmConfig.enableWait = false;
     * pwmConfig.reloadSelect = kPWM_LocalReload;
     * pwmConfig.clockSource = kPWM_BusClock;
     * pwmConfig.prescale = kPWM_Prescale_Divide_1;
     * pwmConfig.initializationControl = kPWM_Initialize_LocalSync;
     * pwmConfig.forceTrigger = kPWM_Force_Local;
     * pwmConfig.reloadFrequency = kPWM_LoadEveryOportunity;
     * pwmConfig.reloadLogic = kPWM_ReloadImmediate;
     * pwmConfig.pairOperation = kPWM_Independent;
     */
    PWM_GetDefaultConfig(&pwmConfig);

#ifdef DEMO_PWM_CLOCK_DEVIDER
    pwmConfig.prescale = DEMO_PWM_CLOCK_DEVIDER;
#endif

    /* Use full cycle reload */
    pwmConfig.reloadLogic = kPWM_ReloadPwmFullCycle;
    /* PWM A & PWM B form a complementary PWM pair */
    pwmConfig.pairOperation   = kPWM_ComplementaryPwmA;
    pwmConfig.enableDebugMode = true;

    /* Initialize submodule 0 */
    if (PWM_Init(BOARD_PWM_BASEADDR, kPWM_Module_0, &pwmConfig) == kStatus_Fail)
        {
        PRINTF("PWM initialization failed\n");
        return 1;
        }

    /* Initialize submodule 1, make it use same counter clock as submodule 0. */
    pwmConfig.clockSource           = kPWM_Submodule0Clock;
    pwmConfig.prescale              = kPWM_Prescale_Divide_1;
    pwmConfig.initializationControl = kPWM_Initialize_MasterSync;
    if (PWM_Init(BOARD_PWM_BASEADDR, kPWM_Module_1, &pwmConfig) == kStatus_Fail)
        {
        PRINTF("PWM initialization failed\n");
        return 1;
        }

    /* Initialize submodule 2 the same way as submodule 1 */
    if (PWM_Init(BOARD_PWM_BASEADDR, kPWM_Module_2, &pwmConfig) == kStatus_Fail)
        {
        PRINTF("PWM initialization failed\n");
        return 1;
        }

    /*
     *   config->faultClearingMode = kPWM_Automatic;
     *   config->faultLevel = false;
     *   config->enableCombinationalPath = true;
     *   config->recoverMode = kPWM_NoRecovery;
     */
    PWM_FaultDefaultConfig(&faultConfig);

#ifdef DEMO_PWM_FAULT_LEVEL
    faultConfig.faultLevel = DEMO_PWM_FAULT_LEVEL;
#endif
    /* Sets up the PWM fault protection */
    PWM_SetupFaults(BOARD_PWM_BASEADDR, kPWM_Fault_0, &faultConfig);
    PWM_SetupFaults(BOARD_PWM_BASEADDR, kPWM_Fault_1, &faultConfig);
    PWM_SetupFaults(BOARD_PWM_BASEADDR, kPWM_Fault_2, &faultConfig);
    PWM_SetupFaults(BOARD_PWM_BASEADDR, kPWM_Fault_3, &faultConfig);

#if defined(FSL_FEATURE_PWM_FAULT_CH_COUNT) && (FSL_FEATURE_PWM_FAULT_CH_COUNT > 1)
    PWM_SetupFaultsExt(BOARD_PWM_BASEADDR, kPWM_faultchannel_1, kPWM_Fault_0, &faultConfig);
    PWM_SetupFaultsExt(BOARD_PWM_BASEADDR, kPWM_faultchannel_1, kPWM_Fault_1, &faultConfig);
    PWM_SetupFaultsExt(BOARD_PWM_BASEADDR, kPWM_faultchannel_1, kPWM_Fault_2, &faultConfig);
    PWM_SetupFaultsExt(BOARD_PWM_BASEADDR, kPWM_faultchannel_1, kPWM_Fault_3, &faultConfig);
#endif

    /* Set PWM fault disable mapping for submodule 0/1/2 */
    PWM_SetupFaultDisableMap(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_PwmA, kPWM_faultchannel_0,
                             DEMO_PWM_DISABLE_MAP_OP(kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3));
    PWM_SetupFaultDisableMap(BOARD_PWM_BASEADDR, kPWM_Module_1, kPWM_PwmA, kPWM_faultchannel_0,
                             DEMO_PWM_DISABLE_MAP_OP(kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3));
    PWM_SetupFaultDisableMap(BOARD_PWM_BASEADDR, kPWM_Module_2, kPWM_PwmA, kPWM_faultchannel_0,
                             DEMO_PWM_DISABLE_MAP_OP(kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3));
    /* 
     * Call the init function with demo configuration.
     * Recommend to invoke API PWM_SetupPwm after PWM and fault configuration, because reference manual advises to
     * set OUTEN register after other PWM configurations. But set OUTEN register before MCTRL register is okay.
     */
    PWM_DRV_Init3PhPwm();

    /* Set the load okay bit for all submodules to load registers from their buffer */
    PWM_SetPwmLdok(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2, true);

    /* Start the PWM generation from Submodules 0, 1 and 2 */
    PWM_StartTimer(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2);

    PWM_ClearStatusFlags(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1Flag);
    PWM_EnableInterrupts(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1InterruptEnable);

    f_pwm = APP_DEFAULT_PWM_FREQUENCY;

    for (uint32_t i = 0; i < LUT_SIZE; i++)
        {
        cos_lut[i] = cosf(2.0f * PI * i / LUT_SIZE);
        }

    f_e = (float)frequency;

    amplitude_max = 1.0f / sqrtf(3.0f);

    amplitude_normalized = 0.1f;

    amplitude = amplitude_max * amplitude_normalized;

    delta_theta = 2.0f * PI * f_e / f_pwm;

    NVIC_ClearPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn);

    EnableIRQ(FLEXPWM0_SUBMODULE0_IRQn);

    ADC_CurrentCalibration();

    while (1U)
        {
        amplitude_max = 1.0f / sqrtf(3.0f);

        PRINTF("\r\nF_e [Hz]: [%d]", frequency);

        if (SCANF("%d", &frequency) == 1)
            {
            if ((frequency >= -50) && (frequency <= 50))
                {
                f_e = (float)frequency;

                delta_theta = 2.0f * PI * f_e / f_pwm;

                PRINTF("\r\nF_e = %d Hz\r\n", frequency);
                }
            else
                {
                PRINTF("\r\nFrequenza fuori limite\r\n");
                }
            }
        }
    }
