#include <stdint.h>

#include "fsl_lpadc.h"
#include "adc_conf.h"

static const uint32_t ADC_C_adc_full_range = 65536U;

static lpadc_config_t mLpadcConfigStruct;
static lpadc_conv_trigger_config_t mLpadcTriggerConfigStruct;
static lpadc_conv_command_config_t mLpadcCommandConfigStruct;

void ADC_C_Config(void)
    {
    LPADC_GetDefaultConfig(&mLpadcConfigStruct);

    mLpadcConfigStruct.FIFOWatermark = 3U;
    mLpadcConfigStruct.enableAnalogPreliminary = true;
    mLpadcConfigStruct.powerLevelMode = kLPADC_PowerLevelAlt4;
    mLpadcConfigStruct.referenceVoltageSource = kLPADC_ReferenceVoltageAlt3;

    LPADC_Init(ADC0, &mLpadcConfigStruct);

    /* Request LPADC calibration. */
    LPADC_DoOffsetCalibration(ADC0);

    SDK_DelayAtLeastUs(1U, SystemCoreClock);
    LPADC_DoAutoCalibration(ADC0);

    LPADC_GetDefaultConvCommandConfig(&mLpadcCommandConfigStruct);

    mLpadcCommandConfigStruct.conversionResolutionMode = kLPADC_ConversionResolutionHigh;

    // CMD1 - Corrente U
    mLpadcCommandConfigStruct.channelNumber = ADC_C_CHANNEL_U;
    mLpadcCommandConfigStruct.chainedNextCommandNumber = 2U;
    LPADC_SetConvCommandConfig(ADC0, 1U, &mLpadcCommandConfigStruct);

    // CMD2 - Corrente V
    mLpadcCommandConfigStruct.channelNumber = ADC_C_CHANNEL_V;
    mLpadcCommandConfigStruct.chainedNextCommandNumber = 3U;
    LPADC_SetConvCommandConfig(ADC0, 2U, &mLpadcCommandConfigStruct);

    // CMD3 - Corrente W
    mLpadcCommandConfigStruct.channelNumber = ADC_C_CHANNEL_W;
    mLpadcCommandConfigStruct.chainedNextCommandNumber = 4U;
    LPADC_SetConvCommandConfig(ADC0, 3U, &mLpadcCommandConfigStruct);

    // CMD4 - Tensione DC
    mLpadcCommandConfigStruct.channelNumber = ADC_C_CHANNEL_DC;
    mLpadcCommandConfigStruct.chainedNextCommandNumber = 0U;
    LPADC_SetConvCommandConfig(ADC0, 4U, &mLpadcCommandConfigStruct);

    /* Set trigger configuration. */
    LPADC_GetDefaultConvTriggerConfig(&mLpadcTriggerConfigStruct);
    mLpadcTriggerConfigStruct.targetCommandId       = 1U;     /* CMD15 is executed. */
    mLpadcTriggerConfigStruct.enableHardwareTrigger = true;
    
    LPADC_SetConvTriggerConfig(ADC0, 0U, &mLpadcTriggerConfigStruct); /* Configurate the trigger0. */
    
    /* Enable the watermark interrupt. */

    LPADC_EnableInterrupts(ADC0, kLPADC_FIFOWatermarkInterruptEnable);

    NVIC_ClearPendingIRQ(ADC0_IRQn);

    EnableIRQ(ADC0_IRQn);
    }

uint32_t ADC_C_GetFullRange(void)
    {
    return ADC_C_adc_full_range;
    }