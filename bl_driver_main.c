/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

 #define LUT_SIZE 3600U

#include "math.h"

#include "fsl_debug_console.h"
#include "board.h"
#include "app.h"
#include "fsl_eqdc.h"
#include "fsl_pwm.h"
#include "fsl_lpadc.h"

#include "eqdc_conf.h"
#include "adc_conf.h"

#include "cos_lut.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#ifndef PI
#define PI 3.14159265358979323846f
#endif

#define TWO_PI    6.283185307f
#define TWO_PI_3  2.094395102f


#define LOGGER_CHANNELS 8
#define LOGGER_SAMPLES 1000
#define LOGGER_DECIMATION 4


#define INV_SQRT3_Q15 18919

#define ADC_CAL_SAMPLES 1024U

#define ADC_VREF             3.3f
#define ADC_FULL_SCALE       65536.0f
#define CURRENT_SENSITIVITY  0.05f

#define INV_SQRT3            0.57735026919f
#define SQRT3_2              0.86602540378f

#define ADC_TO_AMPERE       (ADC_VREF / (ADC_FULL_SCALE * CURRENT_SENSITIVITY)) //0.001

#define CONTROL_TS    0.00005f
#define VOLTAGE_MAX   0.57735026919f

#define PI_Q_SHIFT       30
#define PI_OUT_SHIFT     15

#define PI_KP_Q30        10813
#define PI_KI_TS_Q30     54

#define VOLTAGE_MAX_Q15  18918

#define CURRENT_AVG_SAMPLES 2000U

#define INDUCTANCE_PULSE_PERIODS 1U

#define INDUCTANCE_CURRENT_LIMIT_RAW 2979


#define MOTOR_RU 0.135f
#define MOTOR_RV 0.135f
#define MOTOR_RW 0.025f

#define BEMF_KRAA_Q20 267242
#define BEMF_KRAB_Q20 (-72738)
#define BEMF_KRBB_Q20 183252

#define BEMF_KLAA_Q20 2540414
#define BEMF_KLAB_Q20 (-709159)
#define BEMF_KLBB_Q20 1907703

#define BEMF_CURRENT_FILTER_K_Q15 4763
#define BEMF_SHIFT 20

#define BEMF_FILTER_K_Q15 4763

#define PLL_KP 2336
#define PLL_KI_Q15 340112
#define PLL_PHASE_STEP_MAX 21474836
#define PLL_PHASE_STEP_MIN (-PLL_PHASE_STEP_MAX)

#define DEADTIME_Q15 524
#define DEADTIME_CURRENT_LIMIT 240
#define DEADTIME_FILTER_K_Q15 4763
#define INVERTER_R_Q20 64138            
//#define DEADTIME_CURRENT_THRESHOLD 100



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
    int32_t kp;
    int32_t ki_ts;
    int64_t integral;
    } PI_Fixed_t;

/*******************************************************************************
 * Variables
 ******************************************************************************/
static int16_t logger_data[LOGGER_SAMPLES][LOGGER_CHANNELS];

static int32_t iu_filtered = 0;
static int32_t iv_filtered = 0;
static int32_t iw_filtered = 0;

volatile uint32_t logger_index = 0;
volatile bool logger_active = false;
volatile bool logger_ready = false;


volatile uint32_t mCurPosValue = 0;
volatile int16_t  mCurPosDifference = 0;
volatile uint16_t mPeriod = 0;
volatile uint16_t mLastEdge = 0;

volatile float motor_rpm = 0.0f;

static bool speed_valid = false;
static int8_t old_direction = 0;

static volatile int32_t amplitude_q15;
static volatile uint32_t phase_step;

static float amplitude_max, amplitude_normalized;
static float f_pwm;

volatile int32_t current_alpha_raw = 0;
volatile int32_t current_beta_raw = 0;
volatile int32_t current_d_raw = 0;
volatile int32_t current_q_raw = 0;
static volatile bool adc_cal_valid = false;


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

volatile int32_t current_d_raw_avg = 0;
volatile int32_t current_q_raw_avg = 0;

static volatile uint32_t lut_index = 0U;

volatile bool inductance_request = false;
volatile bool inductance_active = false;
volatile int32_t inductance_amplitude_q15 = 0;

volatile bool inductance_overcurrent = false;

volatile int32_t bemf_alpha_q15 = 0;
volatile int32_t bemf_beta_q15 = 0;

volatile int32_t voltage_alpha_q15 = 0;
volatile int32_t voltage_beta_q15 = 0;

static int32_t voltage_alpha_next_q15 = 0;
static int32_t voltage_beta_next_q15 = 0;

volatile int32_t bemf_alpha_filtered_q15 = 0;
volatile int32_t bemf_beta_filtered_q15 = 0;
volatile uint64_t bemf_module_squared = 0;
volatile uint64_t bemf_module_min = UINT64_MAX;
volatile uint64_t bemf_module_max = 0;

volatile int32_t bemf_vra_q15;
volatile int32_t bemf_vrb_q15;
volatile int32_t bemf_vla_q15;
volatile int32_t bemf_vlb_q15;

volatile uint32_t pll_phase = 0U;
volatile int32_t pll_phase_step = 0;
volatile int32_t pll_error = 0;
volatile uint32_t rotor_phase = 0U;

volatile uint32_t voltage_phase = 0U;
volatile int32_t rotor_phase_error = 0;

volatile int32_t deadtime_q15 = DEADTIME_Q15;

volatile int32_t duty_u_applied_q15 = 16384;
volatile int32_t duty_v_applied_q15 = 16384;
volatile int32_t duty_w_applied_q15 = 16384;

static int32_t duty_u_next_q15 = 16384;
static int32_t duty_v_next_q15 = 16384;
static int32_t duty_w_next_q15 = 16384;

volatile uint64_t voltage_module_squared = 0;
volatile uint64_t voltage_module_min = UINT64_MAX;
volatile uint64_t voltage_module_max = 0;

volatile int32_t current_u_raw = 0;
volatile int32_t current_v_raw = 0;
volatile int32_t current_w_raw = 0;

volatile int32_t current_u_raw_avg = 0;
volatile int32_t current_v_raw_avg = 0;
volatile int32_t current_w_raw_avg = 0;

volatile int32_t current_sum_raw = 0;

volatile bool g_LpadcConversionCompletedFlag = false;
volatile uint32_t g_LpadcInterruptCounter    = 0U;

//Controller
static PI_Fixed_t pi_d_fixed = {PI_KP_Q30, PI_KI_TS_Q30, 0};
static PI_Fixed_t pi_q_fixed = {PI_KP_Q30, PI_KI_TS_Q30, 0};

volatile int32_t id_ref_raw = 4667;
volatile int32_t iq_ref_raw = -963;

volatile int32_t vd_pi_q15 = 0;
volatile int32_t vq_pi_q15 = 0;


/*******************************************************************************
 * Code
 ******************************************************************************/

static void Logger_Start(void)
    {
    if (logger_active) return;

    logger_ready = false;
    logger_index = 0;
    logger_active = true;
    }

static inline void Logger_Update(void)
    {
    static uint32_t decimation = 0;

    if (!logger_active)
        {
        decimation = 0;
        return;
        }

    if (++decimation < LOGGER_DECIMATION) return;

    decimation = 0;

    
    logger_data[logger_index][0] = (int16_t)voltage_alpha_q15;
    logger_data[logger_index][1] = (int16_t)voltage_beta_q15;
    logger_data[logger_index][2] = (int16_t)bemf_vra_q15;
    logger_data[logger_index][3] = (int16_t)bemf_vrb_q15;
    logger_data[logger_index][4] = (int16_t)bemf_vla_q15;
    logger_data[logger_index][5] = (int16_t)bemf_vlb_q15;
    logger_data[logger_index][6] = (int16_t)bemf_alpha_filtered_q15;
    logger_data[logger_index][7] = (int16_t)bemf_beta_filtered_q15;
    
    /*
    logger_data[logger_index][0] = (int16_t)current_u_raw;
    logger_data[logger_index][1] = (int16_t)current_v_raw;
    logger_data[logger_index][2] = (int16_t)current_w_raw;
    logger_data[logger_index][3] = (int16_t)iu_filtered;
    logger_data[logger_index][4] = (int16_t)iv_filtered;
    logger_data[logger_index][5] = (int16_t)iw_filtered;
    logger_data[logger_index][6] = (int16_t)voltage_alpha_q15;
    logger_data[logger_index][7] = (int16_t)voltage_beta_q15;
    */

    if (++logger_index >= LOGGER_SAMPLES)
        {
        logger_active = false;
        logger_ready = true;
        }
    }


static void Logger_Dump(void)
    {
    if (!logger_ready || logger_active) return;

    PRINTF("\r\nn,Va,Vb,VRa,VRb,VLa,VLb,Ea,Eb\r\n");
    //PRINTF("\r\nn,Iu,Iv,Iw,Iuf,Ivf,Iwf,Va,Vb\r\n");

    for (uint32_t i = 0; i < LOGGER_SAMPLES; i++)
        {
        PRINTF("%d,%d,%d,%d,%d,%d,%d,%d,%d\r\n", (int)i, (int)logger_data[i][0], (int)logger_data[i][1], (int)logger_data[i][2], (int)logger_data[i][3], (int)logger_data[i][4], (int)logger_data[i][5], (int)logger_data[i][6], (int)logger_data[i][7]);
        }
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
    if ((mPeriod != 0U) && (mPeriod != EQDC_C_TIMEOUT))
        {
        motor_rpm = EQCD_C_GetRpmFactor() * mCurPosDifference / mPeriod;
        }
    }

void ADC_CurrentCalibration(void)
    {
    adc_cal_valid = false;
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
    adc_cal_valid = true;
    }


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
    PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_0, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz);

    /*********** PWMA_SM1 - phase B configuration, setup PWM 2 channel */
    PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_1, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz / (1 << DEMO_PWM_CLOCK_DEVIDER));

    /*********** PWMA_SM2 - phase C configuration, setup PWM 2 channel */
    PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_2, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz / (1 << DEMO_PWM_CLOCK_DEVIDER));

    PWM_OutputTriggerEnable(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_ValueRegister_0, true);
    }

static inline int32_t PI_Fixed_Update(PI_Fixed_t *pi, int32_t error)
    {
    pi->integral += (int64_t)pi->ki_ts * error;

    int64_t output = (int64_t)pi->kp * error + pi->integral;
    int64_t output_q15 = output >> PI_OUT_SHIFT;

    if (output_q15 > 32767)
        {
        pi->integral -= (output_q15 - 32767) * (1LL << PI_OUT_SHIFT);
        output_q15 = 32767;
        }
    else if (output_q15 < -32767)
        {
        pi->integral -= (output_q15 + 32767) * (1LL << PI_OUT_SHIFT);
        output_q15 = -32767;
        }

    return (int32_t)output_q15;
    }

static inline uint32_t ISqrt32(uint32_t value)
    {
    uint32_t result = 0U;
    uint32_t bit = 1UL << 30;

    while (bit > value)
        bit >>= 2;

    while (bit != 0U)
        {
        if (value >= result + bit)
            {
            value -= result + bit;
            result = (result >> 1) + bit;
            }
        else
            result >>= 1;

        bit >>= 2;
        }

    return result;
    }

static inline void Voltage_Limit(int32_t *vd, int32_t *vq)
    {
    uint32_t v_squared = (uint32_t)(*vd * *vd) + (uint32_t)(*vq * *vq);

    if (v_squared > (uint32_t)VOLTAGE_MAX_Q15 * VOLTAGE_MAX_Q15)
        {
        uint32_t magnitude = ISqrt32(v_squared);

        if (magnitude * magnitude < v_squared)
            magnitude++;

        int32_t scale = (int32_t)(((uint32_t)VOLTAGE_MAX_Q15 << 15) / magnitude);

        int32_t vd_sat = (*vd * scale) / 32768;
        int32_t vq_sat = (*vq * scale) / 32768;

        // Anti-windup

        pi_d_fixed.integral += (int64_t)(vd_sat - *vd) * (1LL << PI_OUT_SHIFT);
        pi_q_fixed.integral += (int64_t)(vq_sat - *vq) * (1LL << PI_OUT_SHIFT);

        *vd = vd_sat;
        *vq = vq_sat;
        }
    }

static inline void Current_Average_Update(int32_t id, int32_t iq)
    {
    static int32_t sum_d = 0;
    static int32_t sum_q = 0;
    static uint32_t count = 0U;

    sum_d += id;
    sum_q += iq;

    if (++count >= CURRENT_AVG_SAMPLES)
        {
        current_d_raw_avg = sum_d / (int32_t)CURRENT_AVG_SAMPLES;
        current_q_raw_avg = sum_q / (int32_t)CURRENT_AVG_SAMPLES;

        sum_d = 0;
        sum_q = 0;
        count = 0U;
        }
    }

static inline void Inductance_Pulse_Update(uint32_t *phase)
    {
    static uint32_t pulse_count = 0U;

    if (inductance_request)
        {
        inductance_request = false;
        inductance_active = true;
        pulse_count = 0U;

        phase = 0U;
        phase_step = 0U;
        amplitude_q15 = inductance_amplitude_q15;

        GPIO_PinWrite(GPIO2, 4U, 1U);
        }

    if (inductance_active)
        {
        if ((pulse_count >= INDUCTANCE_PULSE_PERIODS) || inductance_overcurrent)
            {
            amplitude_q15 = 0;
            inductance_active = false;

            GPIO_PinWrite(GPIO2, 4U, 0U);
            }
        else
            pulse_count++;
        }
    }

static inline void Inductance_Current_Check(int32_t iu, int32_t iv, int32_t iw)
    {
    if (inductance_active)
        {
        if ((iu > INDUCTANCE_CURRENT_LIMIT_RAW) || (iu < -INDUCTANCE_CURRENT_LIMIT_RAW) ||
            (iv > INDUCTANCE_CURRENT_LIMIT_RAW) || (iv < -INDUCTANCE_CURRENT_LIMIT_RAW) ||
            (iw > INDUCTANCE_CURRENT_LIMIT_RAW) || (iw < -INDUCTANCE_CURRENT_LIMIT_RAW))
            {
            inductance_overcurrent = true;
            }
        }
    }

static inline void BEMF_Update(int32_t va, int32_t vb, int32_t ia, int32_t ib)
    {
    static int32_t ia_filtered = 0;
    static int32_t ib_filtered = 0;
    static bool initialized = false;

    if (!initialized)
        {
        ia_filtered = ia;
        ib_filtered = ib;
        initialized = true;
        return;
        }

    int32_t dia = (BEMF_CURRENT_FILTER_K_Q15 * (ia - ia_filtered)) / 32768;
    int32_t dib = (BEMF_CURRENT_FILTER_K_Q15 * (ib - ib_filtered)) / 32768;

    ia_filtered += dia;
    ib_filtered += dib;

    int32_t vra = (int32_t)(((int64_t)BEMF_KRAA_Q20 * ia + (int64_t)BEMF_KRAB_Q20 * ib) >> BEMF_SHIFT);
    int32_t vrb = (int32_t)(((int64_t)BEMF_KRAB_Q20 * ia + (int64_t)BEMF_KRBB_Q20 * ib) >> BEMF_SHIFT);

    int32_t vla = (int32_t)(((int64_t)BEMF_KLAA_Q20 * dia + (int64_t)BEMF_KLAB_Q20 * dib) >> BEMF_SHIFT);
    int32_t vlb = (int32_t)(((int64_t)BEMF_KLAB_Q20 * dia + (int64_t)BEMF_KLBB_Q20 * dib) >> BEMF_SHIFT);

    bemf_alpha_q15 = va - vra - vla;
    bemf_beta_q15 = vb - vrb - vlb;

    bemf_vra_q15 = vra;
    bemf_vrb_q15 = vrb;
    bemf_vla_q15 = vla;
    bemf_vlb_q15 = vlb;
    }

static inline void BEMF_Filter_Update(void)
    {
    bemf_alpha_filtered_q15 += (BEMF_FILTER_K_Q15 * (bemf_alpha_q15 - bemf_alpha_filtered_q15)) >> 15;
    bemf_beta_filtered_q15 += (BEMF_FILTER_K_Q15 * (bemf_beta_q15 - bemf_beta_filtered_q15)) >> 15;
    }

static inline void PLL_Update(void)
    {
    static int64_t integral_q15 = 0;

    uint32_t cos_index = (uint32_t)(((uint64_t)pll_phase * LUT_SIZE) >> 32);
    uint32_t sin_index = cos_index + 2700U;

    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    int32_t cos_theta = cos_lut_q15[cos_index];
    int32_t sin_theta = cos_lut_q15[sin_index];

    // Phase detector
    int32_t error = (int32_t)(((int64_t)bemf_beta_filtered_q15 * cos_theta - (int64_t)bemf_alpha_filtered_q15 * sin_theta) >> 15);

    pll_error = error;

    // PI regulator
    integral_q15 += (int64_t)PLL_KI_Q15 * error;

    int64_t output = (int64_t)PLL_KP * error + (integral_q15 >> 15);

    // Saturation and anti-windup
    if (output > PLL_PHASE_STEP_MAX)
        {
        output = PLL_PHASE_STEP_MAX;
        integral_q15 = (output - (int64_t)PLL_KP * error) * 32768LL;
        }

    if (output < PLL_PHASE_STEP_MIN)
        {
        output = PLL_PHASE_STEP_MIN;
        integral_q15 = (output - (int64_t)PLL_KP * error) * 32768LL;
        }

    pll_phase_step = (int32_t)output;

    // Phase accumulator
    pll_phase += (uint32_t)pll_phase_step;

    // Rotor electrical angle
    if (pll_phase_step >= 0)
        rotor_phase = pll_phase - 0x40000000U;
    else
        rotor_phase = pll_phase + 0x40000000U;
    }

static inline int32_t Deadtime_Correction(int32_t current)
    {
    int32_t correction;

    if (current >= DEADTIME_CURRENT_LIMIT)
        correction = -deadtime_q15;
    else if (current <= -DEADTIME_CURRENT_LIMIT)
        correction = deadtime_q15;
    else
        correction = -(deadtime_q15 * current) / DEADTIME_CURRENT_LIMIT;

    correction -= (INVERTER_R_Q20 * current) >> 20;

    return correction;
    }

static inline void Voltage_Estimation_Update(int32_t iu, int32_t iv, int32_t iw)
    {
    iu_filtered += (DEADTIME_FILTER_K_Q15 * (iu - iu_filtered)) >> 15;
    iv_filtered += (DEADTIME_FILTER_K_Q15 * (iv - iv_filtered)) >> 15;
    iw_filtered += (DEADTIME_FILTER_K_Q15 * (iw - iw_filtered)) >> 15;

    int32_t vu = duty_u_applied_q15 + Deadtime_Correction(iu_filtered);
    int32_t vv = duty_v_applied_q15 + Deadtime_Correction(iv_filtered);
    int32_t vw = duty_w_applied_q15 + Deadtime_Correction(iw_filtered);

    GPIO_PinWrite(GPIO2, 4U, iv_filtered > 0);

    voltage_alpha_q15 = (2 * vu - vv - vw) / 3;
    voltage_beta_q15 = ((vv - vw) * 18919) >> 15;
    }

static inline void Current_Phase_Average_Update(int32_t iu, int32_t iv, int32_t iw)
    {
    static int32_t sum_u = 0;
    static int32_t sum_v = 0;
    static int32_t sum_w = 0;
    static uint32_t count = 0;

    sum_u += iu;
    sum_v += iv;
    sum_w += iw;

    if (++count >= 1024U)
        {
        current_u_raw_avg = sum_u / 1024;
        current_v_raw_avg = sum_v / 1024;
        current_w_raw_avg = sum_w / 1024;

        sum_u = 0;
        sum_v = 0;
        sum_w = 0;
        count = 0;
        }
    }




void FLEXPWM0_SUBMODULE0_IRQHandler(void)
    {
    static uint32_t phase = 0U;

    uint16_t  pwm_0, pwm_1, pwm_2;

    int32_t duty_0, duty_1, duty_2;
    int32_t offset, vmax, vmin, vu, vv, vw;

    //GPIO_PinWrite(GPIO2, 4U, 1U);

    PWM_ClearStatusFlags(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1Flag);

    //voltage_alpha_q15 = voltage_alpha_next_q15;
    //voltage_beta_q15 = voltage_beta_next_q15;

    duty_u_applied_q15 = duty_u_next_q15;
    duty_v_applied_q15 = duty_v_next_q15;
    duty_w_applied_q15 = duty_w_next_q15;
    
    // Encoder_Update();

    //Inductance_Pulse_Update(&phase);

    // Unsigned phase accumulator: one revolution = 2^32
    phase += phase_step;
    voltage_phase = phase;
    uint32_t cos_index = (uint32_t)(((uint64_t)phase * LUT_SIZE) >> 32);

    lut_index = cos_index;

    uint32_t sin_index = cos_index + 2700U;

    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    //GPIO_PinWrite(GPIO2, 4U, cos_lut_q15[index] >= 0);
    //GPIO_PinWrite(GPIO2, 4U, cos_lut_q15[sin_index] >= 0);

    int32_t cos_theta = cos_lut_q15[cos_index];
    int32_t sin_theta = cos_lut_q15[sin_index];

    int32_t vd_ref = amplitude_q15;
    int32_t vq_ref = 0;

    // Inverse Park (Q15)
    int32_t valpha = (vd_ref * cos_theta - vq_ref * sin_theta) >> 15;
    int32_t vbeta = (vd_ref * sin_theta + vq_ref * cos_theta) >> 15;

    voltage_alpha_next_q15 = valpha;
    voltage_beta_next_q15 = vbeta;

    // Inverse Clarke (Q15)
    int32_t a = -(valpha >> 1);
    int32_t b = (28378 * vbeta) >> 15;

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
    offset = -((vmax + vmin) >> 1);

    duty_0 = 16384 + vu + offset;
    duty_1 = 16384 + vv + offset;
    duty_2 = 16384 + vw + offset;

    if (duty_0 < 0) duty_0 = 0;
    if (duty_1 < 0) duty_1 = 0;
    if (duty_2 < 0) duty_2 = 0;
    if (duty_0 > 32768) duty_0 = 32768;
    if (duty_1 > 32768) duty_1 = 32768;
    if (duty_2 > 32768) duty_2 = 32768;

    duty_u_next_q15 = duty_0;
    duty_v_next_q15 = duty_1;
    duty_w_next_q15 = duty_2;

    // Q15 to unsigned 16-bit duty cycle

    pwm_0 = (uint16_t)((duty_0 * 65535U + 16384U) >> 15);
    pwm_1 = (uint16_t)((duty_1 * 65535U + 16384U) >> 15);
    pwm_2 = (uint16_t)((duty_2 * 65535U + 16384U) >> 15);

    PWM_UpdatePwmDutycycleHighAccuracy(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_0);
    PWM_UpdatePwmDutycycleHighAccuracy(BOARD_PWM_BASEADDR, kPWM_Module_1, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_1);
    PWM_UpdatePwmDutycycleHighAccuracy(BOARD_PWM_BASEADDR, kPWM_Module_2, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_2);

    PWM_SetPwmLdok(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2, true);

    //GPIO_PinWrite(GPIO2, 4U, 0U);

    SDK_ISR_EXIT_BARRIER;
    }

void ADC0_IRQHandler(void)
    {
    //GPIO_PinWrite(GPIO2, 0U, 1U);

    //uint32_t cos_index = lut_index;
    uint32_t cos_index = (uint32_t)(((uint64_t)rotor_phase * LUT_SIZE) >> 32);

    lpadc_conv_result_t result;
    uint16_t adc_values[4];

    for (uint8_t i = 0; i < 4U; i++)
        {
        if (!LPADC_GetConvResult(ADC0, &result))
            {
            //GPIO_PinWrite(GPIO2, 0U, 0U);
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

        //GPIO_PinWrite(GPIO2, 0U, 0U);
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    if (!adc_cal_valid)
        {
        //GPIO_PinWrite(GPIO2, 0U, 0U);
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    // Offset compensation
    int32_t raw_u = (int32_t)adc_values[0] - adc_offset_u;
    int32_t raw_v = (int32_t)adc_values[1] - adc_offset_v;
    int32_t raw_w = (int32_t)adc_values[2] - adc_offset_w;

    current_u_raw = raw_u;
    current_v_raw = raw_v;
    current_w_raw = raw_w;

    current_sum_raw = raw_u + raw_v + raw_w;

    Current_Phase_Average_Update(raw_u, raw_v, raw_w);

    // Inductance_Current_Check(raw_u, raw_v, raw_w);

    // Clarke: ADC counts, Q15 coefficients
    int32_t ialpha = (2 * raw_u - raw_v - raw_w) / 3;
    int32_t ibeta = (int32_t)(((int64_t)(raw_v - raw_w) * INV_SQRT3_Q15) >> 15);

    // Sensorless observer
    Voltage_Estimation_Update(raw_u, raw_v, raw_w);
    voltage_module_squared = (int64_t)voltage_alpha_q15 * voltage_alpha_q15 + (int64_t)voltage_beta_q15 * voltage_beta_q15;
    if (voltage_module_squared < voltage_module_min) voltage_module_min = voltage_module_squared;
    if (voltage_module_squared > voltage_module_max) voltage_module_max = voltage_module_squared;

    BEMF_Update(voltage_alpha_q15, voltage_beta_q15, ialpha, ibeta);
    BEMF_Filter_Update();
    PLL_Update();

    Logger_Update();

    // Diagnostics
    //GPIO_PinWrite(GPIO2, 0U, bemf_alpha_filtered_q15 >= 0);
    //GPIO_PinWrite(GPIO2, 4U, bemf_beta_filtered_q15 >= 0);
    //GPIO_PinWrite(GPIO2, 0U, raw_w >= 0);
    //GPIO_PinWrite(GPIO2, 4U, raw_v >= 0);

    bemf_module_squared = (int64_t)bemf_alpha_filtered_q15 * bemf_alpha_filtered_q15 + (int64_t)bemf_beta_filtered_q15 * bemf_beta_filtered_q15;

    if (bemf_module_squared < bemf_module_min) bemf_module_min = bemf_module_squared;
    if (bemf_module_squared > bemf_module_max) bemf_module_max = bemf_module_squared;

    rotor_phase_error = (int32_t)(voltage_phase - rotor_phase);

    // LUT
    uint32_t sin_index = cos_index + 2700U;
    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    int32_t cos_theta = cos_lut_q15[cos_index];
    int32_t sin_theta = cos_lut_q15[sin_index];

    // Park: 64-bit intermediate products
    int32_t id = (int32_t)(((int64_t)ialpha * cos_theta + (int64_t)ibeta * sin_theta) >> 15);
    int32_t iq = (int32_t)((-(int64_t)ialpha * sin_theta + (int64_t)ibeta * cos_theta) >> 15);

    // Publish results in ADC counts
    current_alpha_raw = ialpha;
    current_beta_raw = ibeta;
    current_d_raw = id;
    current_q_raw = iq;

    Current_Average_Update(id, iq);

    // Current errors
    int32_t error_d = id_ref_raw - id;
    int32_t error_q = iq_ref_raw - iq;

    // PI controllers
    int32_t vd = PI_Fixed_Update(&pi_d_fixed, error_d);
    int32_t vq = PI_Fixed_Update(&pi_q_fixed, error_q);

    // Voltage limitation and anti-windup
    Voltage_Limit(&vd, &vq);

    // Publish results
    vd_pi_q15 = vd;
    vq_pi_q15 = vq;



    g_LpadcInterruptCounter++;
    g_LpadcConversionCompletedFlag = true;

    //GPIO_PinWrite(GPIO2, 0U, 0U);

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
    PWM_SetupFaultDisableMap(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_PwmA, kPWM_faultchannel_0, DEMO_PWM_DISABLE_MAP_OP(kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3));
    PWM_SetupFaultDisableMap(BOARD_PWM_BASEADDR, kPWM_Module_1, kPWM_PwmA, kPWM_faultchannel_0, DEMO_PWM_DISABLE_MAP_OP(kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3));
    PWM_SetupFaultDisableMap(BOARD_PWM_BASEADDR, kPWM_Module_2, kPWM_PwmA, kPWM_faultchannel_0, DEMO_PWM_DISABLE_MAP_OP(kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3));
    /* 
     * Call the init function with demo configuration.
     * Recommend to invoke API PWM_SetupPwm after PWM and fault configuration, because reference manual advises to
     * set OUTEN register after other PWM configurations. But set OUTEN register before MCTRL register is okay.
     */
    PWM_DRV_Init3PhPwm();

    /* Set the load okay bit for all submodules to load registers from their buffer */
    PWM_SetPwmLdok(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2, true);

    f_pwm = APP_DEFAULT_PWM_FREQUENCY;


    amplitude_max = 1.0f / sqrtf(3.0f);

    amplitude_normalized = 0.10f;

    amplitude_q15 = 0;

    phase_step = (uint32_t)(int32_t)round((double)frequency * 4294967296.0 / (double)f_pwm);

    /* Start the PWM generation from Submodules 0, 1 and 2 */
    PWM_StartTimer(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2);

    PWM_ClearStatusFlags(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1Flag);
    PWM_EnableInterrupts(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1InterruptEnable);

    NVIC_ClearPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn);

    EnableIRQ(FLEXPWM0_SUBMODULE0_IRQn);

    /* Keep the power stage disabled during offset calibration. */
    ADC_CurrentCalibration();
    amplitude_q15 = (int32_t)roundf(amplitude_max * amplitude_normalized * 32768.0f);

    char command;
    float value;

    while (1U)
        {
        PRINTF("\r\nCommand: [f %d] [a %.2f] [i %d] [d %d] [l 0] [p 0] [r 0]",  frequency, amplitude_normalized, inductance_amplitude_q15, deadtime_q15);

        if (SCANF(" %c %f", &command, &value) == 2)
            {
            switch (command)
                {
                case 'f':
                    if ((value >= -50.0f) && (value <= 50.0f))
                        {
                        frequency = value;
                        phase_step = (uint32_t)(int64_t)((double)frequency * 4294967296.0 / f_pwm);
                        }
                    else
                        PRINTF("\r\nFrequency out of range\r\n");
                break;

                case 'a':
                    if ((value >= 0.0f) && (value <= 0.20f))
                        {
                        amplitude_normalized = value;
                        amplitude_q15 = (int32_t)(amplitude_normalized * 18918.0f);
                        }
                    else
                        PRINTF("\r\nAmplitude out of range\r\n");
                break;

                case 'i':
                    if ((value > 0.0f) && (value <= 0.05f) && (amplitude_q15 == 0) && (phase_step == 0U) && (!inductance_active) && (!inductance_request))
                        {
                        inductance_amplitude_q15 = (int32_t)(value * 18918.0f);
                        inductance_request = true;

                        PRINTF("\r\nInductance pulse requested\r\n");
                        }
                    else
                        PRINTF("\r\nInvalid pulse parameters or motor not idle\r\n");
                break;

                case 'r':
                    {
                    uint32_t primask = DisableGlobalIRQ();

                    bemf_module_min = UINT64_MAX;
                    bemf_module_max = 0;

                    voltage_module_min = UINT64_MAX;
                    voltage_module_max = 0;

                    EnableGlobalIRQ(primask);

                    PRINTF("\r\nBEMF statistics reset\r\n");
                    }
                break;

                case 'd':
                    {
                    if ((value >= 0.0f) && (value <= 1000.0f))
                        {
                        deadtime_q15 = (int32_t)value;
                        PRINTF("\r\nDeadtime compensation = %d\r\n", (int)deadtime_q15);
                        }
                    else
                        PRINTF("\r\nDeadtime compensation out of range\r\n");
                    }
                break;

                case 'l':
                    Logger_Start();
                break;

                case 'p':
                    Logger_Dump();
                break;

                default:
                    PRINTF("\r\nUnknown command\r\n");
                break;
                }

            PRINTF("\r\nFrequency = %d Hz, Amplitude = %.2f\r\n", frequency , amplitude_normalized);
            }
        }
    }
