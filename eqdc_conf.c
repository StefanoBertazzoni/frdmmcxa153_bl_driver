
#include "fsl_eqdc.h"

static uint32_t eqdc_clock;
static uint32_t eqdc_timer_freq;
static float rpm_factor;


#define EQDC_C_PRESCALER  128U
#define EQDC_C_ENCODER_CPR      64U
#define EQDC_C_ENCODER_DISK_LINE 0xFFFFFFFFU


void EQDC_C_Config(void)
    {
    eqdc_config_t sEqdcConfig;

    eqdc_clock  = CLOCK_GetFreq(kCLOCK_BusClk);
    eqdc_timer_freq = eqdc_clock / EQDC_C_PRESCALER;
    rpm_factor = 60.0f * eqdc_timer_freq / EQDC_C_ENCODER_CPR;

    EQDC_GetDefaultConfig(&sEqdcConfig);
    sEqdcConfig.positionModulusValue = 0xFFFFFFFFU;

    EQDC_Init(QDC0, &sEqdcConfig);
    EQDC_SetOperateMode(QDC0, kEQDC_QuadratureDecodeOperationMode);
    EQDC_DoSoftwareLoadInitialPositionValue(QDC0);
    }

float EQCD_C_GetRpmFactor(void)
    {
    return rpm_factor;
    }
