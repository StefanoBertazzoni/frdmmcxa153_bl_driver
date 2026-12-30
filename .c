/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * M3-L9 - FRDM-MCXA153, prova temporizzata con uscite REALI, 20 kHz.
 * NON alimentare il ponte per il collaudo dei pin. Driver disabilitati.
 * Verificare su tutte e sei le uscite polarita', dead time, avvio e arresto.
 * L'installazione richiede protezioni hardware indipendenti e arresto fisico.
 * Il codice non rileva tensione bus, rotore fermo, blocco CPU o guasti del driver.
 * Non usare breakpoint durante la prova di potenza.
 * Boot mascherato, 40 Hz, a 0.08, d 524. m 3 rimane DRY. Attendere 0.3 s per m 0.
 * x 2 ABILITA il PWM per 1 s in anello aperto. Poi x 0 mostra picchi e Ready.
 * x 3 ABILITA il PWM solo dopo x 2 con Ready=1. Finestra di consenso 30 s.
 * x 4 ABILITA il PWM REALE, solo SVPWM nominale, con PI virtuali.
 * Non richiede Ready e non concede Ready. x 3 resta indipendente.
 * Tutte le prove LIVE partono da ampiezza zero con rampa di
 * ampiezza di 100 ms a 40 Hz imposti. Nessuna verifica meccanica di aggancio.
 * x 3 ripete 600 ms di anello aperto, rampa inclusa. Ricontrolla le 3 correnti,
 * calcola la media per 100 ms, PI per 100 ms, rientro di 3.2 ms, altri 100 ms
 * in anello aperto, poi maschera. Leggere x 0 e m 0 a prova terminata.
 * x 4 segue i tempi di x 3. Conclusione normale a 18065 periodi PWM.
 * x 4 misura la richiesta rispetto al centro di ogni asse prima di M3_Clip.
 * P e I sono i singoli termini in Q15, I include la precarica. dP e dI
 * sono variazioni dal primo campione PI. I massimi assoluti sono indipendenti.
 * Sat conta una volta ogni campione limitato. SatBoth indica la sovrapposizione.
 * MaxSeqSat conta i campioni consecutivi anche se cambia l'asse limitato.
 * I controlli sui segni e sui campioni restano attivi. Con bus
 * scollegato x 4 puo' terminare con Fault=10. Per la prova DRY usare m 3.
 * La soglia 2800 resta vincolante per x 3. In x 4 OL_OK e AVG_OK
 * indicano l'esito delle due verifiche senza mai applicare i PI.
 * x 0 dopo 1.2 s riporta i risultati, anche senza m 0. Unita' Q15 di duty.
 * First e Max includono il confronto iniziale e Max include il rientro.
 * MaxU/V/W e MeanAbs della riga Delta sono limitati ai soli N periodi PI.
 * MeanAbs = somma di |duty PI - duty OL| su tutte le fasi divisa per 3*N.
 * I duty PI virtuali includono le limitazioni di M3. Un punto vale 100/32768
 * punti percentuali di duty. Con N=0 non esiste un confronto valido.
 * Le correnti restano quelle di anello aperto. La prova non verifica
 * la stabilita' in retroazione o l'allineamento della stima del rotore.
 * x -1 sgancio software. x 0 a prova attiva legge lo stato senza arrestare.
 * x 0 esplicito stampa il guasto e tenta lo sblocco a uscite mascherate.
 * Richiede 1000 campioni consecutivi sotto 800 conteggi su tutte le fasi.
 * Cleared=1: attendere altri 50 ms, poi x 2 o x 4. x 3 richiede un nuovo x 2.
 * Se Cleared=0 verificare QuietN e ResetRequired. Nessun riavvio automatico.
 * Errori FIFO, offset, calibrazione e maschera richiedono verifica e reset.
 * A fine prova EndRms, EndMax e IdAvg/IqAvg sono in conteggi ADC, come Peak.
 * Finestra OL comune di 2000 campioni, angolo stimato rotor_phase della PLL. Le RMS
 * sono sui campioni sincroni, senza ricostruire il ripple fra campioni.
 * OverU/V/W contano per fase i campioni validi con |I| >= OverLimit.
 * La finestra coincide con EndN. Percentuale per fase = 100 * OverX / EndN
 * se EndN > 0. Il singolo campione che provoca lo sgancio OC e' escluso.
 * MaxSeqU/V/W indicano la sequenza piu' lunga per fase, in campioni
 * consecutivi con |I| >= OverLimit nella stessa finestra di OverU/V/W.
 * Un cambio di segno da solo non interrompe la sequenza. La finestra
 * parte da zero anche se il campione precedente superava la soglia.
 * Con EndN < 2000 i risultati sono parziali. Nessuna divisione RMS in ISR.
 * m 0 durante M3 chiede il rientro. Non e' un comando di arresto.
 * Stage 0 riposo, 1 precarica, 2 anello aperto, 3 M3, 4 coda, 5 fine,
 * 6 guasto. Run 2, 3 o 4 riporta l'ultima richiesta. Ready abilita solo x 3.
 * MaxU/V/W = massimi assoluti di fase dall'apertura. Signs=63 indica entrambe
 * le polarita' viste su ogni fase negli ultimi 100 ms della verifica in OL.
 * AvgSigns verifica di nuovo i sei segni durante la media prima dei PI.
 * Bit 0/1 U+/-, 2/3 V+/-, 4/5 W+/-. Soglie empiriche e modificabili:
 * 800 conteggi per i segni, EndPeak < 2800 e Signs=63 per la verifica OL.
 * Peak misura l'intera prova, PeakFrame indica il primo massimo (indice da 0).
 * EndPeak misura solo gli ultimi 2000 periodi di RUN_OPEN, prima di M3.
 * Sono i periodi 10000..11999 in x 3 e x 4, 18000..19999 in x 2.
 * EndN indica quanti campioni sono stati acquisiti in questa finestra.
 * x 3 ripete la verifica OL e richiede anche il picco di M3 < 2800
 * al termine della media. Lo sgancio a 6000 conteggi si applica sempre
 * dopo la calibrazione. Ready non dimostra l'aggancio del rotore.
 * Leggere x 0 circa 1.2 s dopo x 2 (50 ms di attesa minima dopo lo stop).
 * Il controllo campionato non e' una protezione hardware contro i corti.
 * ADC n: correnti, protezioni, Clarke, tensioni del periodo n, Park e PI.
 * PWM n+1: dopo LDOK per n+2, completa BEMF, filtro e PLL del campione n.
 * La Park del campione n+1 riceve la stessa fase che avrebbe ricevuto in D2.
 * Obs conta aggiornamenti dell'osservatore sui campioni validi di M3.
 * Comandi: m 3, attendere almeno 0.3 s, m 0, x 0.
 * t 1 mostra i marcatori P2_4 solo durante M3. t 0 ripristina i marcatori
 * continui. P2_0 resta il marcatore ADC. In caso di fault P2_4 resta alto.
 * Per la misura DRY: t 1, armare il fronte di salita su P2_4, poi m 3.
 * Per x 2 usare t 0 e trigger sulla prima salita di un PWM fisico.
 * BL_EXTENDED_STATS=1 ripristina medie di servizio, moduli, estremi e somme.
 * Le medie dei riferimenti, i picchi M3 e i controlli restano sempre attivi.
 * l 0 e p 0 conservano la registrazione su richiesta. Misurare senza l 0.
 * Timing: 0 regolare, 1 PWM senza dato ADC, 2 LDOK pendente, 3 nuovo IRQ PWM
 * a fine ISR PWM, 4 doppio ADC, 5 frame cambiato durante ADC, 6 PWM pendente
 * alla pubblicazione ADC, 7 calibrazione incompleta, 8 dato assente e LDOK.
 * 9 ADC entrato prima del completamento dell'osservatore, 10 ADC pendente
 * alla fine della ISR PWM, 11 pubblicazione osservatore mancante o fuori fase.
 * At = fase della prova al primo guasto. Frame = ciclo atteso, ADC = ultimo
 * ciclo pubblicato. Valori congelati al primo errore di temporizzazione.
 * State: 0 inattivo, 1 attesa, 2 media, 3 PI, 4 rientro, 5 finito, 6 guasto.
 * Status: 0 normale, 1 interrotto, 2 saturazione prolungata, 3 guasto.
 * Fault: 0 nessuno, 1 corrente, 2 FIFO, 3 tempo, 4 offset, 5 maschera,
 *        6 arresto manuale, 7 controllo, 8 ADC a fondo scala, 9 tempo massimo,
 *        10 correnti incompatibili con la prova PI.
 * First_Q15 e Duty_max_Q15 confrontano i duty con quelli nominali.
 * Sat conta campioni limitati. Id_ref e Iq_ref usano la fase imposta con
 * offset PLL congelato all'inizio della media (offset nullo in prova a vuoto).
 * Il comando seriale non e' un arresto di emergenza.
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



/*******************************************************************************
 * Definitions
 ******************************************************************************/
#ifndef PI
#define PI 3.14159265358979323846f
#endif

#define TWO_PI    6.283185307f
#define TWO_PI_3  2.094395102f


#ifndef OC_PHASE_LIMIT_RAW
/* Il confronto con la soglia rimane attivo anche a uscite mascherate. */
#define OC_PHASE_LIMIT_RAW 6000
#endif
#if OC_PHASE_LIMIT_RAW != 6000
#error "M3-L9 richiede una soglia di 6000 conteggi per fase"
#endif
#ifndef BL_EXTENDED_STATS
#define BL_EXTENDED_STATS 0
#endif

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

#ifndef DEMO_PWM_CLOCK_DEVIDER
#define DEMO_PWM_CLOCK_DEVIDER kPWM_Prescale_Divide_1
#endif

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

/* Le correnti entrano nei calcoli solo dopo Current_OK. Per soglie maggiori o coefficienti diversi
 * conservare la larghezza dei prodotti D1. I prodotti L e PLL restano a 64 bit. */
#if (OC_PHASE_LIMIT_RAW > 0) && (OC_PHASE_LIMIT_RAW <= 3000) && (BEMF_KRAA_Q20 == 267242) && (BEMF_KRAB_Q20 == -72738) && (BEMF_KRBB_Q20 == 183252) && (INVERTER_R_Q20 == 64138) && (INV_SQRT3_Q15 == 18919)
typedef int32_t bl_current_product_t;
#else
typedef int64_t bl_current_product_t;
#endif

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
static volatile uint32_t scope_m3_only = 0U;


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

#if BL_EXTENDED_STATS
volatile int32_t current_d_raw_avg = 0;
volatile int32_t current_q_raw_avg = 0;
#endif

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
#if BL_EXTENDED_STATS
volatile uint64_t bemf_module_squared = 0;
volatile uint64_t bemf_module_min = UINT64_MAX;
volatile uint64_t bemf_module_max = 0;
#endif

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

#if BL_EXTENDED_STATS
volatile uint64_t voltage_module_squared = 0;
volatile uint64_t voltage_module_min = UINT64_MAX;
volatile uint64_t voltage_module_max = 0;
#endif

volatile int32_t current_u_raw = 0;
volatile int32_t current_v_raw = 0;
volatile int32_t current_w_raw = 0;

#if BL_EXTENDED_STATS
volatile int32_t current_u_raw_avg = 0;
volatile int32_t current_v_raw_avg = 0;
volatile int32_t current_w_raw_avg = 0;

volatile int32_t current_sum_raw = 0;
#endif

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

#include "cos_lut.h"
#include "bl_pi_tracking.h"
#include "bl_foc_check.h"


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

    if (!logger_active) return;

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

    int8_t direction = (mCurPosDifference > 0) ? 1 : -1;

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

    /* Se mancano trigger, mantenere il PWM mascherato e segnalare l'errore. */
    uint32_t budget = 10000000U;
    while (adc_cal_active && (budget != 0U))
        {
        --budget;
        __NOP();
        }
    if (adc_cal_active || (adc_cal_count != ADC_CAL_SAMPLES))
        {
        adc_cal_active = false;
        return;
        }

    adc_offset_u = (adc_sum_u + ADC_CAL_SAMPLES / 2U) / ADC_CAL_SAMPLES;

    adc_offset_v = (adc_sum_v + ADC_CAL_SAMPLES / 2U) / ADC_CAL_SAMPLES;

    adc_offset_w = (adc_sum_w + ADC_CAL_SAMPLES / 2U) / ADC_CAL_SAMPLES;
    adc_cal_valid = true;
    }


static bool PWM_DRV_Init3PhPwm(void)
    {
    uint16_t deadTimeVal;
    pwm_signal_param_t pwmSignal[2] = {0};
    uint32_t pwmSourceClockInHz;
    uint32_t pwmFrequencyInHz = 20000U;

    pwmSourceClockInHz = PWM_SRC_CLK_FREQ;

    /* Dead time hardware richiesto 1000 ns. */
    deadTimeVal = ((uint64_t)pwmSourceClockInHz * 1000) / 1000000000;

    pwmSignal[0].pwmChannel       = kPWM_PwmA;
    pwmSignal[0].level            = kPWM_HighTrue;
    pwmSignal[0].dutyCyclePercent = 50; /* 50 percent duty cycle */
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
    if (PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_0, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz) != kStatus_Success) return false;

    /*********** PWMA_SM1 - phase B configuration, setup PWM 2 channel */
    if (PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_1, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz / (1 << DEMO_PWM_CLOCK_DEVIDER)) != kStatus_Success) return false;

    /*********** PWMA_SM2 - phase C configuration, setup PWM 2 channel */
    if (PWM_SetupPwm(BOARD_PWM_BASEADDR, kPWM_Module_2, pwmSignal, 2, kPWM_SignedCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz / (1 << DEMO_PWM_CLOCK_DEVIDER)) != kStatus_Success) return false;

    PWM_OutputTriggerEnable(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_ValueRegister_0, true);
    return true;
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

#if BL_EXTENDED_STATS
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
#endif

static inline void Inductance_Pulse_Update(uint32_t *phase)
    {
    static uint32_t pulse_count = 0U;

    if (inductance_request)
        {
        inductance_request = false;
        inductance_active = true;
        pulse_count = 0U;

        *phase = 0U;
        phase_step = 0U;
        amplitude_q15 = inductance_amplitude_q15;

        //GPIO_PinWrite(GPIO2, 4U, 1U);
        }

    if (inductance_active)
        {
        if ((pulse_count >= INDUCTANCE_PULSE_PERIODS) || inductance_overcurrent)
            {
            amplitude_q15 = 0;
            inductance_active = false;

            //GPIO_PinWrite(GPIO2, 4U, 0U);
            }
        else
            pulse_count++;
        }
    }

static inline void Inductance_Current_Check(int32_t iu, int32_t iv, int32_t iw)
    {
    if (inductance_active)
        {
        if ((iu > INDUCTANCE_CURRENT_LIMIT_RAW) || (iu < -INDUCTANCE_CURRENT_LIMIT_RAW) || (iv > INDUCTANCE_CURRENT_LIMIT_RAW) || (iv < -INDUCTANCE_CURRENT_LIMIT_RAW) || (iw > INDUCTANCE_CURRENT_LIMIT_RAW) || (iw < -INDUCTANCE_CURRENT_LIMIT_RAW))
            {
            inductance_overcurrent = true;
            }
        }
    }

typedef struct
    {
    int32_t alpha;
    int32_t beta;
    } BL_Vector_t;

static inline BL_Vector_t BEMF_Update(int32_t va, int32_t vb, int32_t ia, int32_t ib)
    {
    static int32_t ia_filtered = 0;
    static int32_t ib_filtered = 0;
    static bool initialized = false;

    if (!initialized)
        {
        ia_filtered = ia;
        ib_filtered = ib;
        initialized = true;
        return (BL_Vector_t){bemf_alpha_q15, bemf_beta_q15};
        }

    int32_t dia = (BEMF_CURRENT_FILTER_K_Q15 * (ia - ia_filtered)) / 32768;
    int32_t dib = (BEMF_CURRENT_FILTER_K_Q15 * (ib - ib_filtered)) / 32768;

    ia_filtered += dia;
    ib_filtered += dib;

    int32_t vra = (int32_t)(((bl_current_product_t)BEMF_KRAA_Q20 * ia + (bl_current_product_t)BEMF_KRAB_Q20 * ib) >> BEMF_SHIFT);
    int32_t vrb = (int32_t)(((bl_current_product_t)BEMF_KRAB_Q20 * ia + (bl_current_product_t)BEMF_KRBB_Q20 * ib) >> BEMF_SHIFT);

    int32_t vla = (int32_t)(((int64_t)BEMF_KLAA_Q20 * dia + (int64_t)BEMF_KLAB_Q20 * dib) >> BEMF_SHIFT);
    int32_t vlb = (int32_t)(((int64_t)BEMF_KLAB_Q20 * dia + (int64_t)BEMF_KLBB_Q20 * dib) >> BEMF_SHIFT);

    const BL_Vector_t emf = {va - vra - vla, vb - vrb - vlb};
    bemf_alpha_q15 = emf.alpha;
    bemf_beta_q15 = emf.beta;
    if (BL_EXTENDED_STATS || logger_active)
        {
        bemf_vra_q15 = vra;
        bemf_vrb_q15 = vrb;
        bemf_vla_q15 = vla;
        bemf_vlb_q15 = vlb;
        }
    return emf;
    }

static inline BL_Vector_t BEMF_Filter_Update(BL_Vector_t emf)
    {
    int32_t a = bemf_alpha_filtered_q15;
    int32_t b = bemf_beta_filtered_q15;
    a += (BEMF_FILTER_K_Q15 * (emf.alpha - a)) >> 15;
    b += (BEMF_FILTER_K_Q15 * (emf.beta - b)) >> 15;
    bemf_alpha_filtered_q15 = a;
    bemf_beta_filtered_q15 = b;
    return (BL_Vector_t){a, b};
    }

static inline void PLL_Update(BL_Vector_t filtered)
    {
    static int64_t integral_q15 = 0;

    const uint32_t phase0 = pll_phase;
    uint32_t cos_index = (uint32_t)(((uint64_t)phase0 * LUT_SIZE) >> 32);
    uint32_t sin_index = cos_index + 2700U;

    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    int32_t cos_theta = cos_lut_q15[cos_index];
    int32_t sin_theta = cos_lut_q15[sin_index];

    // Phase detector
    int32_t error = (int32_t)(((int64_t)filtered.beta * cos_theta - (int64_t)filtered.alpha * sin_theta) >> 15);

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

    const int32_t step = (int32_t)output;
    const uint32_t next = phase0 + (uint32_t)step;
    pll_phase_step = step;
    pll_phase = next;
    rotor_phase = (step >= 0) ? (next - 0x40000000U) : (next + 0x40000000U);
    }

static inline int32_t Deadtime_Correction(int32_t current, int32_t deadtime)
    {
    int32_t correction;

    if (current >= DEADTIME_CURRENT_LIMIT)
        correction = -deadtime;
    else if (current <= -DEADTIME_CURRENT_LIMIT)
        correction = deadtime;
    else
        correction = -(deadtime * current) / DEADTIME_CURRENT_LIMIT;

    correction -= (int32_t)(((bl_current_product_t)INVERTER_R_Q20 * current) >> 20);

    return correction;
    }

static inline BL_Vector_t Voltage_Estimation_Update(int32_t iu, int32_t iv, int32_t iw)
    {
    iu_filtered += (DEADTIME_FILTER_K_Q15 * (iu - iu_filtered)) >> 15;
    iv_filtered += (DEADTIME_FILTER_K_Q15 * (iv - iv_filtered)) >> 15;
    iw_filtered += (DEADTIME_FILTER_K_Q15 * (iw - iw_filtered)) >> 15;

    const int32_t deadtime = deadtime_q15;
    int32_t vu = duty_u_applied_q15 + Deadtime_Correction(iu_filtered, deadtime);
    int32_t vv = duty_v_applied_q15 + Deadtime_Correction(iv_filtered, deadtime);
    int32_t vw = duty_w_applied_q15 + Deadtime_Correction(iw_filtered, deadtime);

    const int32_t alpha = (2 * vu - vv - vw) / 3;
    const int32_t beta = (int32_t)(((int64_t)(vv - vw) * 18919) >> 15);
    voltage_alpha_q15 = alpha;
    voltage_beta_q15 = beta;
    return (BL_Vector_t){alpha, beta};
    }

#if BL_EXTENDED_STATS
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
#endif

/*
 * m 2 - Prova di commutazione a durata limitata. La fase resta imposta.
 * Il confronto riguarda i comandi Q15, prima del dead time e della
 * quantizzazione nei registri PWM. Nessun anello di corrente attivo.
 * m 0 torna alla generazione originale, non arresta il motore.
 */
#define M2_DUTY_LIMIT_Q15 12U

typedef struct
    {
    int32_t u;
    int32_t v;
    int32_t w;
    } PWM_Duties_t;

enum
    {
    M2_OK = 0,
    M2_MISSED_ADC = 1,
    M2_PI_MISMATCH = 2,
    M2_DUTY_ERROR = 3,
    M2_LDOK_PENDING = 4,
    M2_STOPPED = 5
    };

/* Un solo core. La ISR ADC pubblica il numero di ciclo per ultimo. */
static volatile uint32_t m2_frame;
static volatile uint32_t m2_ready_frame;
static volatile uint32_t m2_armed;
static volatile uint32_t m2_ref_index;
static volatile int32_t m2_ref_alpha;
static volatile int32_t m2_ref_beta;
static volatile uint32_t m2_delta_index;
static volatile int32_t m2_vd;
static volatile int32_t m2_vq;
static volatile uint32_t m2_pi_ok;
static volatile uint32_t m2_sent;
static volatile uint32_t m2_peak;
static volatile uint32_t m2_status;
static bool m2_report;

static inline void M2_Stop(uint32_t status)
    {
    foc_mode = 0U;
    m2_armed = 0U;
    m2_status = status;
    }

static void M2_Command(float value)
    {
    if (value == 2.0f)
        {
        if (!adc_cal_valid || adc_cal_active || (amplitude_q15 <= 0) || (phase_step == 0U) || inductance_active || inductance_request)
            {
            PRINTF("\r\nM2 requires calibrated ADC and nonzero open-loop command.\r\n");
            return;
            }

        /* Il main non scrive i registri PWM. La prima ISR PWM arma la prova. */
        foc_mode = 0U;
        m2_armed = 0U;
        m2_sent = 0U;
        m2_peak = 0U;
        m2_status = M2_OK;
        m2_report = true;
        foc_mode = 2U;
        PRINTF("\r\nM2 tracking test started. Read with m 0.\r\n");
        }
    else if ((value == 0.0f) || (value == 1.0f))
        {
        uint32_t primask = DisableGlobalIRQ();
        if (foc_mode == 2U) M2_Stop(M2_STOPPED);
        EnableGlobalIRQ(primask);

        if ((value == 0.0f) && m2_report)
            {
            PRINTF("\r\nM2 N=%d Duty_max_Q15=%d Status=%d\r\n", (int)m2_sent, (int)m2_peak, (int)m2_status);
            }
        else
            {
            m2_report = false;
            FOC_ModeCommand(value);
            }
        }
    else
        {
        PRINTF("\r\nUse m 0, m 1, m 2 or m 3.\r\n");
        }
    }

/*
 * Durante m 2 si precarica dal vettore nominale del ciclo campionato.
 * Riciclare nella precarica i duty ricostruiti accumulerebbe l'errore
 * di arrotondamento a ogni iterazione. L'osservatore continua invece a
 * ricevere i duty effettivamente selezionati.
 */
static inline void M2_TrackNominal(int32_t error_d, int32_t error_q, int32_t c, int32_t s)
    {
    const int32_t alpha = m2_ref_alpha;
    const int32_t beta = m2_ref_beta;
    const int32_t vd = (int32_t)(((int64_t)alpha * c + (int64_t)beta * s) >> 15);
    const int32_t vq = (int32_t)(((int64_t)beta * c - (int64_t)alpha * s) >> 15);

    pi_d_fixed.integral = (int64_t)vd * (1LL << PI_OUT_SHIFT) - ((int64_t)pi_d_fixed.kp + pi_d_fixed.ki_ts) * error_d;
    pi_q_fixed.integral = (int64_t)vq * (1LL << PI_OUT_SHIFT) - ((int64_t)pi_q_fixed.kp + pi_q_fixed.ki_ts) * error_q;
    pi_track_vd_q15 = vd;
    pi_track_vq_q15 = vq;
    }

static inline void M2_Publish(uint32_t frame, uint32_t park_index, int32_t vd, int32_t vq)
    {
    if ((m2_armed == 0U) || (frame != m2_frame)) return;
    if (NVIC_GetPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn) != 0U) return;

    uint32_t delta = park_index + LUT_SIZE - m2_ref_index;
    if (delta >= LUT_SIZE) delta -= LUT_SIZE;

    m2_delta_index = delta;
    m2_vd = vd;
    m2_vq = vq;
    m2_pi_ok = ((vd == pi_track_vd_q15) && (vq == pi_track_vq_q15)) ? 1U : 0U;
    m2_ready_frame = frame;
    }

static inline int32_t PWM_ClampDuty(int32_t duty)
    {
    if (duty < 0) return 0;
    if (duty > 32768) return 32768;
    return duty;
    }

/* Un'unica implementazione per il riferimento e per la prova. */
static inline PWM_Duties_t PWM_MakeDuties(int32_t alpha, int32_t beta)
    {
    int32_t a = -(alpha >> 1);
    int32_t b = (28378 * beta) >> 15;
    int32_t vu = alpha;
    int32_t vv = a + b;
    int32_t vw = a - b;
    int32_t vmax = vu;
    int32_t vmin = vu;
    if (vv > vmax) vmax = vv;
    if (vw > vmax) vmax = vw;
    if (vv < vmin) vmin = vv;
    if (vw < vmin) vmin = vw;

    int32_t offset = -((vmax + vmin) >> 1);
    PWM_Duties_t result;
    result.u = PWM_ClampDuty(16384 + vu + offset);
    result.v = PWM_ClampDuty(16384 + vv + offset);
    result.w = PWM_ClampDuty(16384 + vw + offset);
    return result;
    }

/*
 * Al VAL1 dopo il campione n si carica n+1 e si prepara n+2.
 * L'angolo della Park inversa e' quello del campione piu' lo spostamento
 * del riferimento fra n e n+2. Si usa il delta degli indici LUT per
 * rispettare il wrap e la quantizzazione anche in rotazione inversa.
 */
static inline PWM_Duties_t M2_Select(uint32_t frame, uint32_t target_index, PWM_Duties_t nominal)
    {
    if (m2_armed == 0U)
        {
        m2_ready_frame = frame;
        m2_armed = 1U;
        return nominal;
        }

    if (m2_ready_frame != frame)
        {
        M2_Stop(M2_MISSED_ADC);
        return nominal;
        }

    if (m2_pi_ok == 0U)
        {
        M2_Stop(M2_PI_MISMATCH);
        return nominal;
        }

    uint32_t idx = target_index + m2_delta_index;
    if (idx >= LUT_SIZE) idx -= LUT_SIZE;
    uint32_t sin_idx = idx + 2700U;
    if (sin_idx >= LUT_SIZE) sin_idx -= LUT_SIZE;

    const int32_t c = cos_lut_q15[idx];
    const int32_t s = cos_lut_q15[sin_idx];
    const int32_t vd = m2_vd;
    const int32_t vq = m2_vq;
    const int32_t alpha = (int32_t)(((int64_t)vd * c - (int64_t)vq * s) >> 15);
    const int32_t beta = (int32_t)(((int64_t)vd * s + (int64_t)vq * c) >> 15);
    const PWM_Duties_t candidate = PWM_MakeDuties(alpha, beta);

    uint32_t peak = FOC_DutyDiff(candidate.u, nominal.u);
    const uint32_t ev = FOC_DutyDiff(candidate.v, nominal.v);
    const uint32_t ew = FOC_DutyDiff(candidate.w, nominal.w);
    if (ev > peak) peak = ev;
    if (ew > peak) peak = ew;
    if (peak > m2_peak) m2_peak = peak;

    if (peak > M2_DUTY_LIMIT_Q15)
        {
        M2_Stop(M2_DUTY_ERROR);
        return nominal;
        }

    m2_sent++;
    if (m2_sent >= FOC_CHECK_SAMPLES) M2_Stop(M2_OK);
    return candidate;
    }

/*
 * M3: una sola finestra di regolazione di corrente, fase imposta a 40 Hz.
 * Solo Live_Begin puo' togliere la maschera dopo due caricamenti a tensione nulla.
 * Il controllo campionato non copre cortocircuiti o arresto della CPU.
 */
#if APP_DEFAULT_PWM_FREQUENCY != 20000UL
#error "Ricalcolare tempi, guadagni e anticipo per una frequenza PWM diversa"
#endif
#define OC_MODULES (kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2)
#define OC_BITS (PWM_MASK_MASKA(OC_MODULES) | PWM_MASK_MASKB(OC_MODULES))
#define M3_STEP_40HZ 8589934U
#define M3_WINDOW 2000U
#define M3_RETURN 64U
#define M3_CORRECTION_Q15 160
#define M3_DUTY_LIMIT_Q15 384U
#define M3_SAT_MAX 20U

enum { TRIP_NONE, TRIP_PHASE, TRIP_FIFO, TRIP_TIMING, TRIP_OFFSET, TRIP_MASK, TRIP_MANUAL, TRIP_CONTROL, TRIP_ADC_RANGE, TRIP_TIMEOUT, TRIP_SIGNAL };
enum { TEST_IDLE, TEST_WAIT, TEST_AVG, TEST_PI, TEST_RETURN, TEST_DONE, TEST_FAULT };
enum { END_NORMAL, END_CANCEL, END_SATURATION, END_FAULT };

#define LIVE_RAMP 2000U
#define LIVE_CHECK 12000U
#define LIVE_OL_END 20000U
#define LIVE_TAIL 2000U
#define LIVE_MAX_FRAMES 21000U
#define LIVE_PERMIT_TICKS 600000U
#define LIVE_SIGNAL_RAW 800
#define LIVE_ENTRY_MAX 2800U
#define LIVE_TARGET_Q15 1513
#define REARM_QUIET_FRAMES 1000U
#define REARM_MAX_RAW 800U
enum { RUN_IDLE, RUN_PRIME, RUN_OPEN, RUN_M3, RUN_TAIL, RUN_DONE, RUN_FAULT };
static volatile uint32_t run_stage, run_kind, run_permit, run_stamp, run_prime, run_tail;
static volatile uint32_t run_u, run_v, run_w, run_signs, run_qualified, avg_signs;
static volatile uint32_t live_frames, live_peak, live_peak_frame;
static volatile uint32_t ol_end_peak, ol_end_count;
static volatile uint32_t ol_max_u, ol_max_v, ol_max_w;
static volatile uint32_t ol_over_u, ol_over_v, ol_over_w;
static volatile uint32_t ol_seq_u, ol_seq_v, ol_seq_w;
static volatile uint32_t ol_max_seq_u, ol_max_seq_v, ol_max_seq_w;
static volatile uint64_t ol_sq_u, ol_sq_v, ol_sq_w;
static volatile int32_t ol_sum_d, ol_sum_q;
static volatile uint32_t quiet_count, quiet_frame, reset_required;
static volatile uint32_t trip, live, enable_request, adc_frame, valid_frames;
static volatile uint32_t observer_ready, observer_m3, observer_phase, observer_log;
static volatile uint32_t m3_observed;
static volatile int32_t trip_u, trip_v, trip_w;
static volatile uint32_t m3_state, m3_reason, m3_cancel, m3_count, m3_sent, m3_returned, m3_sat, m3_streak;
static volatile uint32_t m3_offset, m3_peak, m3_first, m3_current_peak, m3_active_peak, m3_live;
static volatile int32_t m3_id_ref, m3_iq_ref, m3_vd0, m3_vq0, m3_vd, m3_vq;
static int32_t m3_sum_d, m3_sum_q;
static volatile bool m3_report;
static volatile bool m3_shadow;
static volatile uint32_t shadow_peak_u, shadow_peak_v, shadow_peak_w;
static volatile uint32_t shadow_abs_sum, shadow_avg_peak, shadow_avg_ok, shadow_ol_ok;

typedef struct
    {
    uint32_t sat, seq, longest;
    uint32_t req_max, p_max, i_max, dp_max, di_max;
    int32_t p0, i0;
    } ShadowAxis_t;

static volatile ShadowAxis_t shadow_d, shadow_q;
static volatile uint32_t shadow_longest;
#if (3ULL * M3_WINDOW * 32768ULL) > 4294967295ULL
#error "Somma degli scarti duty troppo grande per uint32_t"
#endif

static inline void OC_Block(void)
    {
    uint16_t mask = (uint16_t)((BOARD_PWM_BASEADDR)->MASK & (uint16_t)~OC_BITS);
    mask |= OC_BITS;
#ifdef PWM_MASK_UPDATE_MASK
    mask |= PWM_MASK_UPDATE_MASK(OC_MODULES);
#endif
    (BOARD_PWM_BASEADDR)->MASK = mask;
    (BOARD_PWM_BASEADDR)->SM[0].CTRL2 |= PWM_CTRL2_FORCE_MASK;
    (BOARD_PWM_BASEADDR)->SM[1].CTRL2 |= PWM_CTRL2_FORCE_MASK;
    (BOARD_PWM_BASEADDR)->SM[2].CTRL2 |= PWM_CTRL2_FORCE_MASK;
    __DSB();
    }

static inline void Trip_Stop(uint32_t cause, int32_t u, int32_t v, int32_t w)
    {
    uint32_t key = DisableGlobalIRQ();
    if (trip == TRIP_NONE)
        {
        GPIO_PinWrite(GPIO2, 4U, 1U);
        OC_Block();
        quiet_count = 0U;
        quiet_frame = m2_frame;
        valid_frames = 0U;
        run_stage = RUN_FAULT;
        run_permit = 0U;
        trip_u = u;
        trip_v = v;
        trip_w = w;
        live = 0U;
        enable_request = 0U;
        if (foc_mode == 3U)
            {
            m3_state = TEST_FAULT;
            m3_reason = END_FAULT;
            }
        if (foc_mode == 2U) M2_Stop(M2_STOPPED);
        foc_mode = 0U;
        trip = cause;
        }
    /* Un secondo guasto strutturale non deve essere perso. */
    if ((cause == TRIP_FIFO) || (cause == TRIP_OFFSET) || (cause == TRIP_MASK) || !adc_cal_valid) reset_required = 1U;
    EnableGlobalIRQ(key);
    }

/* Il primo errore resta leggibile anche dopo altri interrupt. */
static volatile uint32_t timing_code, timing_state, timing_expected, timing_adc;
static void Timing_Stop(uint32_t code, uint32_t expected, int32_t u, int32_t v, int32_t w)
    {
    uint32_t key = DisableGlobalIRQ();
    if (trip == TRIP_NONE)
        {
        timing_code = code;
        timing_state = m3_state;
        timing_expected = expected;
        timing_adc = adc_frame;
        Trip_Stop(TRIP_TIMING, u, v, w);
        }
    EnableGlobalIRQ(key);
    }

static void Timing_Report(void)
    {
    PRINTF("Timing=%d At=%d Frame=%d ADC=%d\r\n", (int)timing_code, (int)timing_state, (int)timing_expected, (int)timing_adc);
    }

static inline uint32_t Peak3(int32_t u, int32_t v, int32_t w)
    {
    uint32_t peak = (uint32_t)(u < 0 ? -u : u);
    uint32_t b = (uint32_t)(v < 0 ? -v : v);
    uint32_t c = (uint32_t)(w < 0 ? -w : w);
    if (b > peak) peak = b;
    if (c > peak) peak = c;
    return peak;
    }

/* Solo con fault attivo. Un campione per periodo PWM, anche al wrap. */
static inline void Fault_Sample(uint32_t frame, int32_t u, int32_t v, int32_t w)
    {
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS)
        {
        reset_required = 1U;
        OC_Block();
        }
    if ((frame - quiet_frame) != 1U) quiet_count = 0U;
    const bool duplicate = (frame == quiet_frame);
    quiet_frame = frame;
    if (duplicate || reset_required || (frame != m2_frame) || (Peak3(u, v, w) >= REARM_MAX_RAW)) quiet_count = 0U;
    else if (quiet_count < REARM_QUIET_FRAMES) ++quiet_count;
    }

/* Chiamata dal main con IRQ sospesi. La maschera resta inserita. */
static bool Fault_Acknowledge(void)
    {
    if (!trip || live || enable_request || foc_mode || m2_armed || adc_cal_active || !adc_cal_valid) return false;
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS)
        {
        reset_required = 1U;
        OC_Block();
        }
    if (reset_required || (quiet_count != REARM_QUIET_FRAMES) || ((m2_frame - quiet_frame) > 1U)) return false;
    if (NVIC_GetPendingIRQ(ADC0_IRQn) || NVIC_GetPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn)) return false;
    if ((BOARD_PWM_BASEADDR)->MCTRL & PWM_MCTRL_LDOK(OC_MODULES)) return false;
    run_permit = 0U;
    run_qualified = 0U;
    run_stage = RUN_IDLE;
    run_prime = 0U;
    valid_frames = 0U;
    observer_ready = 0U;
    observer_m3 = 0U;
    observer_log = 0U;
    adc_frame = m2_frame;
    quiet_count = 0U;
    trip_u = 0;
    trip_v = 0;
    trip_w = 0;
    timing_code = 0U;
    timing_state = 0U;
    timing_expected = 0U;
    timing_adc = 0U;
    GPIO_PinWrite(GPIO2, 4U, 0U);
    trip = TRIP_NONE;
    return true;
    }

/* Aggiornare subito il massimo per includere anche l'ultima sequenza. */
static inline void End_Over(uint32_t magnitude, volatile uint32_t *total, volatile uint32_t *seq, volatile uint32_t *longest)
    {
    if (magnitude < LIVE_ENTRY_MAX)
        {
        *seq = 0U;
        return;
        }
    ++(*total);
    const uint32_t length = *seq + 1U;
    *seq = length;
    if (length > *longest) *longest = length;
    }

/* Solo campioni con controllo di corrente superato. |i| < 6000.
 * 2000 * 5999^2 richiede 64 bit. Le somme d/q entrano in int32_t. */
static inline void End_Sample(int32_t u, int32_t v, int32_t w, int32_t id, int32_t iq)
    {
    const uint32_t au = (uint32_t)(u < 0 ? -u : u);
    const uint32_t av = (uint32_t)(v < 0 ? -v : v);
    const uint32_t aw = (uint32_t)(w < 0 ? -w : w);
    if (au > ol_max_u) ol_max_u = au;
    if (av > ol_max_v) ol_max_v = av;
    if (aw > ol_max_w) ol_max_w = aw;
    End_Over(au, &ol_over_u, &ol_seq_u, &ol_max_seq_u);
    End_Over(av, &ol_over_v, &ol_seq_v, &ol_max_seq_v);
    End_Over(aw, &ol_over_w, &ol_seq_w, &ol_max_seq_w);
    ol_sq_u += au * au;
    ol_sq_v += av * av;
    ol_sq_w += aw * aw;
    ol_sum_d += id;
    ol_sum_q += iq;
    ++ol_end_count;
    }

/* Radice intera arrotondata al conteggio piu' vicino, solo nel main. */
static int End_Rms(uint64_t squares, uint32_t n)
    {
    if (!n) return 0;
    uint32_t low = 0U;
    uint32_t high = OC_PHASE_LIMIT_RAW;
    while (low < high)
        {
        uint32_t mid = (low + high) >> 1;
        uint32_t twice = 2U * mid + 1U;
        if (4ULL * squares >= (uint64_t)n * twice * twice) low = mid + 1U;
        else high = mid;
        }
    return (int)low;
    }

static int End_Mean(int32_t sum, int32_t n)
    {
    if (!n) return 0;
    return (sum + ((sum < 0) ? -(n / 2) : (n / 2))) / n;
    }

static inline bool Nominal40(void)
    {
    if (phase_step != M3_STEP_40HZ) return false;
    if (amplitude_q15 == 1513) return true;
    return !live && ((amplitude_q15 == 1891) || (amplitude_q15 == 1892));
    }

static inline bool Current_OK(int32_t u, int32_t v, int32_t w, const uint16_t *samples)
    {
    uint32_t peak = Peak3(u, v, w);
    if (live)
        {
        if (peak > live_peak)
            {
            live_peak = peak;
            live_peak_frame = live_frames;
            }
        const uint32_t au = (uint32_t)(u < 0 ? -u : u);
        const uint32_t av = (uint32_t)(v < 0 ? -v : v);
        const uint32_t aw = (uint32_t)(w < 0 ? -w : w);
        if (au > run_u) run_u = au;
        if (av > run_v) run_v = av;
        if (aw > run_w) run_w = aw;
        if ((run_stage == RUN_OPEN) || ((run_stage == RUN_M3) && (m3_state == TEST_AVG)))
            {
            const uint32_t end = (run_kind == 2U) ? LIVE_OL_END : LIVE_CHECK;
            if (live_frames >= end - M3_WINDOW)
                {
                if ((run_stage == RUN_OPEN) && (peak > ol_end_peak)) ol_end_peak = peak;
                uint32_t signs = (run_stage == RUN_OPEN) ? run_signs : avg_signs;
                if (u >= LIVE_SIGNAL_RAW) signs |= 1U;
                if (u <= -LIVE_SIGNAL_RAW) signs |= 2U;
                if (v >= LIVE_SIGNAL_RAW) signs |= 4U;
                if (v <= -LIVE_SIGNAL_RAW) signs |= 8U;
                if (w >= LIVE_SIGNAL_RAW) signs |= 16U;
                if (w <= -LIVE_SIGNAL_RAW) signs |= 32U;
                if (run_stage == RUN_OPEN) run_signs = signs;
                else avg_signs = signs;
                }
            }
        }
    if (foc_mode == 3U)
        {
        if (peak > m3_current_peak) m3_current_peak = peak;
        if ((m3_state == TEST_PI) && (peak > m3_active_peak)) m3_active_peak = peak;
        }
#if OC_PHASE_LIMIT_RAW > 0
    if (peak >= (uint32_t)OC_PHASE_LIMIT_RAW)
        {
        Trip_Stop(TRIP_PHASE, u, v, w);
        return false;
        }
#endif
    if ((samples[0] < 16U) || (samples[1] < 16U) || (samples[2] < 16U) || (samples[0] >= 65520U) || (samples[1] >= 65520U) || (samples[2] >= 65520U))
        {
        Trip_Stop(TRIP_ADC_RANGE, u, v, w);
        return false;
        }
    return true;
    }

static inline bool Live_Settings(void)
    {
    return (phase_step == M3_STEP_40HZ) && (amplitude_q15 == LIVE_TARGET_Q15) && (deadtime_q15 == DEADTIME_Q15) && adc_cal_valid && !inductance_active && !inductance_request && !logger_active;
    }

static inline bool Live_Ready(void)
    {
    return run_permit && ((uint32_t)(m2_frame - run_stamp) < LIVE_PERMIT_TICKS) && !trip && !live && !enable_request && !foc_mode && Live_Settings() && (valid_frames >= 1000U);
    }

static void Output_Status(bool acknowledge);

static void Output_Command(float value)
    {
    if (value == -1.0f) Trip_Stop(TRIP_MANUAL, current_u_raw, current_v_raw, current_w_raw);
    else if ((value == 2.0f) || (value == 3.0f) || (value == 4.0f))
        {
        uint32_t kind = (uint32_t)value;
        uint32_t key = DisableGlobalIRQ();
        bool allow = !trip && !live && !enable_request && !foc_mode && Live_Settings() && (valid_frames >= 1000U);
        if ((kind == 3U) && !Live_Ready()) allow = false;
        if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS) allow = false;
        if (allow)
            {
            run_permit = 0U;
            run_qualified = 0U;
            run_kind = kind;
            run_prime = 2U;
            run_stage = RUN_PRIME;
            run_signs = 0U;
            avg_signs = 0U;
            run_u = 0U;
            run_v = 0U;
            run_w = 0U;
            live_frames = 0U;
            live_peak = 0U;
            live_peak_frame = 0U;
            ol_end_peak = 0U;
            ol_end_count = 0U;
            ol_max_u = 0U;
            ol_max_v = 0U;
            ol_max_w = 0U;
            ol_over_u = 0U;
            ol_over_v = 0U;
            ol_over_w = 0U;
            ol_seq_u = 0U;
            ol_seq_v = 0U;
            ol_seq_w = 0U;
            ol_max_seq_u = 0U;
            ol_max_seq_v = 0U;
            ol_max_seq_w = 0U;
            ol_sq_u = 0U;
            ol_sq_v = 0U;
            ol_sq_w = 0U;
            ol_sum_d = 0;
            ol_sum_q = 0;
            m3_report = false;
            m2_report = false;
            enable_request = 1U;
            }
        EnableGlobalIRQ(key);
        if (allow && (kind == 4U)) PRINTF("\r\nx 4 REAL PWM, open loop. PI comparison only. Read x 0 after 1.2 s. x -1 to trip.\r\n");
        else if (allow) PRINTF("\r\nPWM request x %d. Automatic stop. x -1 to trip.\r\n", (int)kind);
        else PRINTF("\r\nRefused. Check x 0, f 40, a 0.08, d 524, idle for 50 ms. x 3 requires Ready=1.\r\n");
        return;
        }
    else if (value != 0.0f) PRINTF("\r\nx 0 status/ack, x 2 OL, x 3 OL+PI, x 4 OL+virtual PI, x -1 latch off.\r\n");
    Output_Status(value == 0.0f);
    }

/* Lettura solo a confronto fermo, fuori dalle ISR. */
static void Shadow_Report(void)
    {
    if (!m3_report || !m3_shadow || (foc_mode == 3U)) return;
    const uint32_t n = m3_sent;
    const uint32_t terms = 3U * n;
    const uint32_t mean = terms ? (shadow_abs_sum + terms / 2U) / terms : 0U;
    PRINTF("Shadow=1 State=%d Status=%d AVG=%d N=%d Return=%d Obs=%d\r\n", (int)m3_state, (int)m3_reason, (int)m3_count, (int)n, (int)m3_returned, (int)m3_observed);
    PRINTF("OL_OK=%d AVG_OK=%d AvgPeak=%d Id_ref=%d Iq_ref=%d PIpeak_raw=%d\r\n", (int)shadow_ol_ok, (int)shadow_avg_ok, (int)shadow_avg_peak, (int)m3_id_ref, (int)m3_iq_ref, (int)m3_active_peak);
    PRINTF("Delta Q15 First=%d Max=%d MaxU=%d MaxV=%d MaxW=%d MeanAbs=%d Sat=%d\r\n", (int)m3_first, (int)m3_peak, (int)shadow_peak_u, (int)shadow_peak_v, (int)shadow_peak_w, (int)mean, (int)m3_sat);
    const uint32_t both = shadow_d.sat + shadow_q.sat - m3_sat;
    PRINTF("SatD=%d SatQ=%d SatBoth=%d MaxSeqD=%d MaxSeqQ=%d MaxSeqSat=%d\r\n", (int)shadow_d.sat, (int)shadow_q.sat, (int)both, (int)shadow_d.longest, (int)shadow_q.longest, (int)shadow_longest);
    PRINTF("D Q15 ReqMax=%d Pmax=%d Imax=%d dPmax=%d dImax=%d\r\n", (int)shadow_d.req_max, (int)shadow_d.p_max, (int)shadow_d.i_max, (int)shadow_d.dp_max, (int)shadow_d.di_max);
    PRINTF("Q Q15 ReqMax=%d Pmax=%d Imax=%d dPmax=%d dImax=%d\r\n", (int)shadow_q.req_max, (int)shadow_q.p_max, (int)shadow_q.i_max, (int)shadow_q.dp_max, (int)shadow_q.di_max);
    }

static void Output_Status(bool acknowledge)
    {
    uint32_t key = DisableGlobalIRQ();
    int active = (int)live;
    int masked = (int)(((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == OC_BITS);
    int fault = (int)trip;
    int peak = (int)live_peak;
    int peak_frame = (int)live_peak_frame;
    int end_peak = (int)ol_end_peak;
    int end_count = (int)ol_end_count;
    int kind = (int)run_kind;
    int stage = (int)run_stage;
    int frames = (int)live_frames;
    int pu = (int)run_u;
    int pv = (int)run_v;
    int pw = (int)run_w;
    int signs = (int)run_signs;
    int avg = (int)avg_signs;
    int ready = (int)Live_Ready();
    int u = trip_u;
    int v = trip_v;
    int w = trip_w;
    const bool frozen = !live && !enable_request;
    const int code = (int)timing_code;
    const int at = (int)timing_state;
    const int expected = (int)timing_expected;
    const int received = (int)timing_adc;
    const int quiet = (int)quiet_count;
    const bool cleared = acknowledge && fault && Fault_Acknowledge();
    const int hard = (int)reset_required;
    EnableGlobalIRQ(key);
    PRINTF("\r\nLive=%d Mask=%d Fault=%d Limit=%d Peak=%d U=%d V=%d W=%d\r\n", active, masked, fault, (int)OC_PHASE_LIMIT_RAW, peak, u, v, w);
    PRINTF("EndPeak=%d EndN=%d PeakFrame=%d\r\n", end_peak, end_count, peak_frame);
    /* Il main avvia ogni nuova prova. Finche' e' qui, a uscite ferme
     * i totali sono immutabili, senza sospendere le ISR per le radici. */
    if (frozen && (end_count > 0))
        {
        PRINTF("EndRmsU=%d EndRmsV=%d EndRmsW=%d\r\n", End_Rms(ol_sq_u, (uint32_t)end_count), End_Rms(ol_sq_v, (uint32_t)end_count), End_Rms(ol_sq_w, (uint32_t)end_count));
        PRINTF("OverU=%d OverV=%d OverW=%d OverLimit=%d\r\n", (int)ol_over_u, (int)ol_over_v, (int)ol_over_w, (int)LIVE_ENTRY_MAX);
        PRINTF("MaxSeqU=%d MaxSeqV=%d MaxSeqW=%d\r\n", (int)ol_max_seq_u, (int)ol_max_seq_v, (int)ol_max_seq_w);
        PRINTF("EndMaxU=%d EndMaxV=%d EndMaxW=%d IdAvg=%d IqAvg=%d\r\n", (int)ol_max_u, (int)ol_max_v, (int)ol_max_w, End_Mean(ol_sum_d, end_count), End_Mean(ol_sum_q, end_count));
        }
    PRINTF("Run=%d Stage=%d Frames=%d MaxU=%d MaxV=%d MaxW=%d Signs=%d AvgSigns=%d Ready=%d\r\n", kind, stage, frames, pu, pv, pw, signs, avg, ready);
    PRINTF("Timing=%d At=%d Frame=%d ADC=%d\r\n", code, at, expected, received);
    if (frozen && (kind == 4)) Shadow_Report();
    if (fault)
        {
        PRINTF("Cleared=%d FaultNow=%d QuietN=%d ResetRequired=%d\r\n", (int)cleared, (int)trip, quiet, hard);
        if (cleared && !trip) PRINTF("PWM masked. Wait 50 ms before x 2 or x 4. New x 2 required for x 3.\r\n");
        }
    }

/* Chiamata solo dalla ISR PWM o dal main con interrupt sospesi. */
static inline void M3_Begin(bool shadow)
    {
    m3_shadow = shadow;
    if (shadow)
        {
        shadow_peak_u = 0U;
        shadow_peak_v = 0U;
        shadow_peak_w = 0U;
        shadow_abs_sum = 0U;
        shadow_d = (ShadowAxis_t){0};
        shadow_q = (ShadowAxis_t){0};
        shadow_longest = 0U;
        shadow_ol_ok = run_qualified;
        shadow_avg_peak = 0U;
        shadow_avg_ok = 0U;
        }
    m3_cancel = 0U;
    m3_reason = END_NORMAL;
    m3_count = 0U;
    m3_observed = 0U;
    m3_sent = 0U;
    m3_returned = 0U;
    m3_sat = 0U;
    m3_streak = 0U;
    m3_peak = 0U;
    m3_first = 0U;
    m3_current_peak = 0U;
    m3_active_peak = 0U;
    m3_id_ref = 0;
    m3_iq_ref = 0;
    m3_sum_d = 0;
    m3_sum_q = 0;
    m3_live = live;
    m3_report = true;
    m2_report = false;
    m3_state = TEST_WAIT;
    foc_mode = 3U;
    }

static void M3_Start(void)
    {
    uint32_t key = DisableGlobalIRQ();
    if (trip || live || enable_request || foc_mode || !adc_cal_valid || (valid_frames < 10U) || !Nominal40() || inductance_active || inductance_request)
        {
        EnableGlobalIRQ(key);
        PRINTF("\r\nDry test refused. Check x 0, f 40, a 0.08 or 0.10.\r\n");
        return;
        }
    run_permit = 0U;
    M3_Begin(false);
    EnableGlobalIRQ(key);
    PRINTF("\r\nM3 Live=%d. AVG 100 ms + PI 100 ms + return 3.2 ms. Read m 0 after 0.3 s.\r\n", (int)m3_live);
    }

static void M3_Read(void)
    {
    if (foc_mode == 3U)
        {
        m3_cancel = 1U;
        PRINTF("\r\nReturn requested. Read m 0 again.\r\n");
        return;
        }
    if (m3_shadow)
        {
        Shadow_Report();
        Timing_Report();
        return;
        }
    PRINTF("\r\nM3 Live=%d State=%d Status=%d Fault=%d AVG=%d N=%d Return=%d\r\n", (int)m3_live, (int)m3_state, (int)m3_reason, (int)trip, (int)m3_count, (int)m3_sent, (int)m3_returned);
    PRINTF("Obs=%d\r\n", (int)m3_observed);
    PRINTF("Id_ref=%d Iq_ref=%d Ipeak_raw=%d PIpeak_raw=%d First_Q15=%d Duty_max_Q15=%d Sat=%d\r\n", (int)m3_id_ref, (int)m3_iq_ref, (int)m3_current_peak, (int)m3_active_peak, (int)m3_first, (int)m3_peak, (int)m3_sat);
    Timing_Report();
    }

/* Un asse per volta. Correzione attorno alla precarica e recupero integrale. */
static inline int32_t M3_Clip(PI_Fixed_t *pi, int32_t value, int32_t center, bool *limited)
    {
    int32_t out = value;
    if (out > center + M3_CORRECTION_Q15) out = center + M3_CORRECTION_Q15;
    if (out < center - M3_CORRECTION_Q15) out = center - M3_CORRECTION_Q15;
    if (out != value)
        {
        pi->integral += (int64_t)(out - value) * (1LL << PI_OUT_SHIFT);
        *limited = true;
        }
    return out;
    }

/* Durante la media e il controllo, Park segue la fase imposta con offset costante.
 * La PLL continua a stimare la fase. Non governa la velocita' di questa prova. */
static inline uint32_t M3_Angle(uint32_t phase_at_sample)
    {
    if ((m3_state == TEST_AVG) && (m3_count == 0U))
        {
        uint32_t rotor_index = (uint32_t)(((uint64_t)phase_at_sample * LUT_SIZE) >> 32);
        uint32_t delta = rotor_index + LUT_SIZE - m2_ref_index;
        if (delta >= LUT_SIZE) delta -= LUT_SIZE;
        m3_offset = live ? delta : 0U;
        }
    uint32_t idx = m2_ref_index + m3_offset;
    if (idx >= LUT_SIZE) idx -= LUT_SIZE;
    return idx;
    }

/* Al VAL1 m2_ref_* appartiene al periodo che verra' campionato.
 * Anticipare solo la proiezione della tensione. L'errore di corrente
 * usato nella precarica resta quello del primo campione PI. */
static inline void M3_PrepareVoltage(void)
    {
    uint32_t idx = m2_ref_index + m3_offset;
    if (idx >= LUT_SIZE) idx -= LUT_SIZE;
    uint32_t sin_idx = idx + 2700U;
    if (sin_idx >= LUT_SIZE) sin_idx -= LUT_SIZE;
    int32_t c = cos_lut_q15[idx];
    int32_t s = cos_lut_q15[sin_idx];
    int32_t alpha = m2_ref_alpha;
    int32_t beta = m2_ref_beta;
    m3_vd0 = (int32_t)(((int64_t)alpha * c + (int64_t)beta * s) >> 15);
    m3_vq0 = (int32_t)(((int64_t)beta * c - (int64_t)alpha * s) >> 15);
    pi_track_vd_q15 = m3_vd0;
    pi_track_vq_q15 = m3_vq0;
    }

static inline uint32_t Shadow_Abs(int32_t value)
    {
    return (value < 0) ? (0U - (uint32_t)value) : (uint32_t)value;
    }

/* Solo x 4. Lettura dopo PI_Fixed_Update, prima della retroazione di M3_Clip.
 * Lo shift dei singoli termini puo' differire di un conteggio dalla somma
 * scalata in blocco. Per ReqMax si usa direttamente l'uscita reale del PI. */
static inline void Shadow_Axis(volatile ShadowAxis_t *axis, const PI_Fixed_t *pi, int32_t error, int32_t delta, bool first)
    {
    const int32_t p = (int32_t)(((int64_t)pi->kp * error) >> PI_OUT_SHIFT);
    const int32_t i = (int32_t)(pi->integral >> PI_OUT_SHIFT);
    if (first)
        {
        axis->p0 = p;
        axis->i0 = i;
        }
    const uint32_t req = Shadow_Abs(delta);
    const uint32_t pa = Shadow_Abs(p);
    const uint32_t ia = Shadow_Abs(i);
    const uint32_t dp = Shadow_Abs(p - axis->p0);
    const uint32_t di = Shadow_Abs(i - axis->i0);
    if (req > axis->req_max) axis->req_max = req;
    if (pa > axis->p_max) axis->p_max = pa;
    if (ia > axis->i_max) axis->i_max = ia;
    if (dp > axis->dp_max) axis->dp_max = dp;
    if (di > axis->di_max) axis->di_max = di;
    if (req > M3_CORRECTION_Q15)
        {
        ++axis->sat;
        const uint32_t seq = ++axis->seq;
        if (seq > axis->longest) axis->longest = seq;
        }
    else axis->seq = 0U;
    }

static inline void M3_Sample(int32_t id, int32_t iq)
    {
    if (m3_state == TEST_AVG)
        {
        m3_sum_d += id;
        m3_sum_q += iq;
        if (++m3_count == M3_WINDOW)
            {
            m3_id_ref = m3_sum_d / (int32_t)M3_WINDOW;
            m3_iq_ref = m3_sum_q / (int32_t)M3_WINDOW;
            }
        return;
        }
    if (m3_state != TEST_PI) return;
    int32_t ed = m3_id_ref - id;
    int32_t eq = m3_iq_ref - iq;
    bool first = (m3_sent == 0U);
    if (first)
        {
        pi_d_fixed.integral = (int64_t)m3_vd0 * (1LL << PI_OUT_SHIFT) - ((int64_t)pi_d_fixed.kp + pi_d_fixed.ki_ts) * ed;
        pi_q_fixed.integral = (int64_t)m3_vq0 * (1LL << PI_OUT_SHIFT) - ((int64_t)pi_q_fixed.kp + pi_q_fixed.ki_ts) * eq;
        }
    int32_t vd = PI_Fixed_Update(&pi_d_fixed, ed);
    int32_t vq = PI_Fixed_Update(&pi_q_fixed, eq);
    const bool shadow = m3_shadow;
    if (shadow)
        {
        Shadow_Axis(&shadow_d, &pi_d_fixed, ed, vd - m3_vd0, first);
        Shadow_Axis(&shadow_q, &pi_q_fixed, eq, vq - m3_vq0, first);
        }
    if (first)
        {
        /* La prima uscita deve coincidere con il centro di entrambi i limiti. */
        if ((vd != m3_vd0) || (vq != m3_vq0))
            {
            Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
            return;
            }
        }
    else
        {
        bool limited = false;
        vd = M3_Clip(&pi_d_fixed, vd, m3_vd0, &limited);
        vq = M3_Clip(&pi_q_fixed, vq, m3_vq0, &limited);
        if (limited)
            {
            ++m3_sat;
            ++m3_streak;
            if (shadow && (m3_streak > shadow_longest)) shadow_longest = m3_streak;
            }
        else m3_streak = 0U;
        }
    m3_vd = vd;
    m3_vq = vq;
    vd_pi_q15 = vd;
    vq_pi_q15 = vq;
    }

/* Eseguita a VAL1. L'indice target appartiene a n+2 e usa lo stesso
 * offset della Park del campione n. Il comando nominale continua in parallelo. */
static inline PWM_Duties_t M3_Select(uint32_t target, PWM_Duties_t nominal)
    {
    if (!Nominal40() || (live != m3_live) || (live && (run_kind != (m3_shadow ? 4U : 3U))))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        return nominal;
        }

    if (m3_cancel && (m3_state != TEST_RETURN))
        {
        m3_reason = END_CANCEL;
        if (m3_sent == 0U)
            {
            m3_state = TEST_DONE;
            foc_mode = 0U;
            return nominal;
            }
        m3_state = TEST_RETURN;
        }
    if (m3_state == TEST_WAIT)
        {
        m3_state = TEST_AVG;
        return nominal;
        }
    if (m3_state == TEST_AVG)
        {
        if (m3_count == M3_WINDOW)
            {
            if (m3_shadow)
                {
                shadow_avg_peak = m3_current_peak;
                shadow_avg_ok = ((shadow_avg_peak < LIVE_ENTRY_MAX) && (avg_signs == 63U)) ? 1U : 0U;
                }
            if (live && ((avg_signs != 63U) || (!m3_shadow && (m3_current_peak >= LIVE_ENTRY_MAX))))
                {
                Trip_Stop(TRIP_SIGNAL, current_u_raw, current_v_raw, current_w_raw);
                return nominal;
                }
            M3_PrepareVoltage();
            m3_state = TEST_PI;
            }
        return nominal;
        }

    int32_t vd = m3_vd;
    int32_t vq = m3_vq;
    if (m3_state == TEST_RETURN)
        {
        uint32_t remaining = M3_RETURN - ++m3_returned;
        if (remaining == 0U)
            {
            m3_state = TEST_DONE;
            foc_mode = 0U;
            return nominal;
            }
        vd = m3_vd0 + (vd - m3_vd0) * (int32_t)remaining / (int32_t)M3_RETURN;
        vq = m3_vq0 + (vq - m3_vq0) * (int32_t)remaining / (int32_t)M3_RETURN;
        }
    uint32_t idx = target + m3_offset;
    if (idx >= LUT_SIZE) idx -= LUT_SIZE;
    uint32_t sin_idx = idx + 2700U;
    if (sin_idx >= LUT_SIZE) sin_idx -= LUT_SIZE;
    int32_t c = cos_lut_q15[idx];
    int32_t s = cos_lut_q15[sin_idx];
    int32_t alpha = (int32_t)(((int64_t)vd * c - (int64_t)vq * s) >> 15);
    int32_t beta = (int32_t)(((int64_t)vd * s + (int64_t)vq * c) >> 15);
    PWM_Duties_t result = PWM_MakeDuties(alpha, beta);
    uint32_t delta = Peak3(result.u - nominal.u, result.v - nominal.v, result.w - nominal.w);
    if (delta > m3_peak) m3_peak = delta;
    if (m3_sent == 0U) m3_first = delta;
    if ((delta > M3_DUTY_LIMIT_Q15) || ((m3_sent == 0U) && (delta > M2_DUTY_LIMIT_Q15)))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        return nominal;
        }
    if (m3_state == TEST_PI)
        {
        if (m3_shadow)
            {
            const uint32_t du = (uint32_t)(result.u >= nominal.u ? result.u - nominal.u : nominal.u - result.u);
            const uint32_t dv = (uint32_t)(result.v >= nominal.v ? result.v - nominal.v : nominal.v - result.v);
            const uint32_t dw = (uint32_t)(result.w >= nominal.w ? result.w - nominal.w : nominal.w - result.w);
            if (du > shadow_peak_u) shadow_peak_u = du;
            if (dv > shadow_peak_v) shadow_peak_v = dv;
            if (dw > shadow_peak_w) shadow_peak_w = dw;
            shadow_abs_sum += du + dv + dw;
            }
        ++m3_sent;
        if (m3_streak >= M3_SAT_MAX)
            {
            m3_reason = END_SATURATION;
            m3_state = TEST_RETURN;
            }
        else if (m3_sent == M3_WINDOW) m3_state = TEST_RETURN;
        }
    return result;
    }

/*
 * I quattro valori alfa/beta sono pubblicati dall'ADC dopo Current_OK.
 * Non usare qui i duty aggiornati dalla ISR PWM. La tensione acquisita
 * in ADC e' gia' corretta e appartiene alla stessa terna di correnti.
 * observer_ready resta alto fino alla fine, cosi' un ADC che interrompe
 * l'osservatore non puo' sovrascrivere i dati ancora in uso.
 */
static inline void Observer_Consume(uint32_t frame)
    {
    if (!observer_ready) return;
    if (adc_frame != frame)
        {
        Timing_Stop(11U, frame, current_u_raw, current_v_raw, current_w_raw);
        return;
        }

    BL_Vector_t emf = BEMF_Update(voltage_alpha_q15, voltage_beta_q15, current_alpha_raw, current_beta_raw);
    BL_Vector_t filtered = BEMF_Filter_Update(emf);
    PLL_Update(filtered);

    if (observer_log) Logger_Update();

#if BL_EXTENDED_STATS
    bemf_module_squared = (int64_t)bemf_alpha_filtered_q15 * bemf_alpha_filtered_q15 + (int64_t)bemf_beta_filtered_q15 * bemf_beta_filtered_q15;

    if (bemf_module_squared < bemf_module_min) bemf_module_min = bemf_module_squared;
    if (bemf_module_squared > bemf_module_max) bemf_module_max = bemf_module_squared;
#endif

    rotor_phase_error = (int32_t)(observer_phase - rotor_phase);

    if (observer_m3) ++m3_observed;
    observer_ready = 0U;
    }

/* Unico punto di apertura. Il valore neutro e' stato scritto e ricaricato
 * per due periodi. Inibire la preemption durante la modifica della maschera. */
static inline void Live_Begin(void)
    {
    uint32_t key = DisableGlobalIRQ();
    if (trip || !enable_request || foc_mode || !Live_Settings() || (run_stage != RUN_PRIME) || (valid_frames < 1000U) || ((run_kind != 2U) && (run_kind != 3U) && (run_kind != 4U)))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        EnableGlobalIRQ(key);
        return;
        }
    if ((Peak3(current_u_raw, current_v_raw, current_w_raw) >= LIVE_SIGNAL_RAW) || (duty_u_next_q15 != 16384) || (duty_v_next_q15 != 16384) || (duty_w_next_q15 != 16384))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        EnableGlobalIRQ(key);
        return;
        }
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS)
        {
        Trip_Stop(TRIP_MASK, current_u_raw, current_v_raw, current_w_raw);
        EnableGlobalIRQ(key);
        return;
        }
    uint16_t mask = (uint16_t)((BOARD_PWM_BASEADDR)->MASK & (uint16_t)~OC_BITS);
#ifdef PWM_MASK_UPDATE_MASK
    mask |= PWM_MASK_UPDATE_MASK(OC_MODULES);
#endif
    live = 1U;
    run_stage = RUN_OPEN;
    enable_request = 0U;
    (BOARD_PWM_BASEADDR)->MASK = mask;
    (BOARD_PWM_BASEADDR)->SM[0].CTRL2 |= PWM_CTRL2_FORCE_MASK;
    (BOARD_PWM_BASEADDR)->SM[1].CTRL2 |= PWM_CTRL2_FORCE_MASK;
    (BOARD_PWM_BASEADDR)->SM[2].CTRL2 |= PWM_CTRL2_FORCE_MASK;
    __DSB();
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != 0U) Trip_Stop(TRIP_MASK, current_u_raw, current_v_raw, current_w_raw);
    EnableGlobalIRQ(key);
    }

static inline void Live_End(void)
    {
    uint32_t key = DisableGlobalIRQ();
    OC_Block();
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS) Trip_Stop(TRIP_MASK, current_u_raw, current_v_raw, current_w_raw);
    if (!trip)
        {
        live = 0U;
        run_stage = RUN_DONE;
        valid_frames = 0U;
        run_stamp = m2_frame;
        run_permit = ((run_kind == 2U) && run_qualified) ? 1U : 0U;
        }
    EnableGlobalIRQ(key);
    }

/* Le scadenze dipendono solo dal PWM, anche se SCANF rimane bloccata. */
static inline void Live_Update(void)
    {
    if (trip) return;
    if (!Live_Settings())
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        return;
        }
    if (enable_request)
        {
        if (run_prime != 0U) --run_prime;
        else Live_Begin();
        return;
        }
    if (++live_frames >= LIVE_MAX_FRAMES)
        {
        Trip_Stop(TRIP_TIMEOUT, current_u_raw, current_v_raw, current_w_raw);
        return;
        }
    if (run_stage == RUN_OPEN)
        {
        const uint32_t end = (run_kind == 2U) ? LIVE_OL_END : LIVE_CHECK;
        if (live_frames < end) return;
        run_qualified = ((ol_end_count == M3_WINDOW) && (run_signs == 63U) && (ol_end_peak < LIVE_ENTRY_MAX)) ? 1U : 0U;
        if (run_kind == 2U) Live_End();
        else if (foc_mode || (ol_end_count != M3_WINDOW) || (run_signs != 63U)) Trip_Stop(TRIP_SIGNAL, current_u_raw, current_v_raw, current_w_raw);
        else if (run_kind == 4U)
            {
            run_stage = RUN_M3;
            M3_Begin(true);
            }
        else if ((run_kind == 3U) && run_qualified)
            {
            run_stage = RUN_M3;
            M3_Begin(false);
            }
        else Trip_Stop(TRIP_SIGNAL, current_u_raw, current_v_raw, current_w_raw);
        }
    else if (run_stage == RUN_M3)
        {
        if (m3_state == TEST_DONE)
            {
            if ((m3_reason == END_NORMAL) && ((m3_count != M3_WINDOW) || (m3_sent != M3_WINDOW) || (m3_returned != M3_RETURN) || (m3_observed != 2U * M3_WINDOW + M3_RETURN)))
                {
                Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
                return;
                }
            run_stage = RUN_TAIL;
            run_tail = LIVE_TAIL;
            }
        else if (foc_mode != 3U) Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        }
    else if (run_stage == RUN_TAIL)
        {
        if (--run_tail == 0U) Live_End();
        }
    else Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
    }

void FLEXPWM0_SUBMODULE0_IRQHandler(void)
    {
    static uint32_t phase = 0U;

    if (!scope_m3_only || (foc_mode == 3U) || ((run_stage == RUN_OPEN) && ((run_kind == 3U) || (run_kind == 4U)) && (live_frames == LIVE_CHECK - 1U))) GPIO_PinWrite(GPIO2, 4U, 1U);

    PWM_ClearStatusFlags(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1Flag);

    const uint32_t frame = m2_frame;
    m2_frame = frame + 1U;

    const uint16_t ldok_mask = PWM_MCTRL_LDOK(kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2);
    if (!trip && (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != (live ? 0U : OC_BITS))) Trip_Stop(TRIP_MASK, current_u_raw, current_v_raw, current_w_raw);
    const bool watching = live || enable_request || ((foc_mode == 3U) && (m3_state != TEST_WAIT));
    if (watching)
        {
        bool missing = (adc_frame != frame);
        bool busy = (((BOARD_PWM_BASEADDR)->MCTRL & ldok_mask) != 0U);
        if (missing || busy) Timing_Stop(missing ? (busy ? 8U : 1U) : 2U, frame, current_u_raw, current_v_raw, current_w_raw);
        else if (!observer_ready) Timing_Stop(11U, frame, current_u_raw, current_v_raw, current_w_raw);
        }
    if (run_permit && ((uint32_t)(m2_frame - run_stamp) >= LIVE_PERMIT_TICKS)) run_permit = 0U;
    if (live || enable_request) Live_Update();
    if (trip)
        {
        SDK_ISR_EXIT_BARRIER;
        return;
        }
    if ((foc_mode == 2U) && (((BOARD_PWM_BASEADDR)->MCTRL & ldok_mask) != 0U))
        {
        /* Non scrivere una terna parziale se un modulo e' ancora occupato. */
        M2_Stop(M2_LDOK_PENDING);
        Observer_Consume(frame);
        if (!trip) GPIO_PinWrite(GPIO2, 4U, 0U);
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    /* Copia per il campione ADC del periodo che inizia adesso. */
    m2_ref_alpha = voltage_alpha_next_q15;
    m2_ref_beta = voltage_beta_next_q15;
    m2_ref_index = lut_index;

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
    if (enable_request) vd_ref = 0;
    else if (live && (live_frames < LIVE_RAMP)) vd_ref = (int32_t)((LIVE_TARGET_Q15 * live_frames) / LIVE_RAMP);
    int32_t vq_ref = 0;

    // Inverse Park (Q15)
    int32_t valpha = (vd_ref * cos_theta - vq_ref * sin_theta) >> 15;
    int32_t vbeta = (vd_ref * sin_theta + vq_ref * cos_theta) >> 15;

    voltage_alpha_next_q15 = valpha;
    voltage_beta_next_q15 = vbeta;

    PWM_Duties_t duty = PWM_MakeDuties(valpha, vbeta);
    if (foc_mode == 2U) duty = M2_Select(frame, cos_index, duty);
    else if (foc_mode == 3U)
        {
        /* x 4 scarta la terna virtuale. Registri e osservatore usano
         * lo stesso comando nominale della SVPWM in anello aperto. */
        if (m3_shadow || (live && (run_kind == 4U))) (void)M3_Select(cos_index, duty);
        else duty = M3_Select(cos_index, duty);
        }
    if (trip)
        {
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    duty_u_next_q15 = duty.u;
    duty_v_next_q15 = duty.v;
    duty_w_next_q15 = duty.w;

    // Q15 to unsigned 16-bit duty cycle
    uint16_t pwm_0 = (uint16_t)((duty.u * 65535U + 16384U) >> 15);
    uint16_t pwm_1 = (uint16_t)((duty.v * 65535U + 16384U) >> 15);
    uint16_t pwm_2 = (uint16_t)((duty.w * 65535U + 16384U) >> 15);

    PWM_UpdatePwmDutycycleHighAccuracy(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_0);
    PWM_UpdatePwmDutycycleHighAccuracy(BOARD_PWM_BASEADDR, kPWM_Module_1, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_1);
    PWM_UpdatePwmDutycycleHighAccuracy(BOARD_PWM_BASEADDR, kPWM_Module_2, kPWM_PwmA, kPWM_SignedCenterAligned, pwm_2);

    PWM_SetPwmLdok(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2, true);

    /* Prima i comandi PWM. Poi il calcolo necessario alla Park successiva. */
    Observer_Consume(frame);
    if (watching && (NVIC_GetPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn) != 0U)) Timing_Stop(3U, frame, current_u_raw, current_v_raw, current_w_raw);
    if (watching && (NVIC_GetPendingIRQ(ADC0_IRQn) != 0U)) Timing_Stop(10U, frame, current_u_raw, current_v_raw, current_w_raw);
    if (!trip) GPIO_PinWrite(GPIO2, 4U, 0U);

    SDK_ISR_EXIT_BARRIER;
    }

void ADC0_IRQHandler(void)
    {
    GPIO_PinWrite(GPIO2, 0U, 1U);

    const uint32_t frame = m2_frame;
    const uint32_t phase_at_sample = rotor_phase;
    const uint32_t observer_in_use = observer_ready;

    lpadc_conv_result_t result;
    uint16_t adc_values[4];

    for (uint8_t i = 0; i < 4U; i++)
        {
        if (!LPADC_GetConvResult(ADC0, &result))
            {
            Trip_Stop(TRIP_FIFO, 0, 0, 0);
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

    if (!adc_cal_valid)
        {
        GPIO_PinWrite(GPIO2, 0U, 0U);
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    // Offset compensation
    int32_t raw_u = (int32_t)adc_values[0] - adc_offset_u;
    int32_t raw_v = (int32_t)adc_values[1] - adc_offset_v;
    int32_t raw_w = (int32_t)adc_values[2] - adc_offset_w;

    if (trip)
        {
        Fault_Sample(frame, raw_u, raw_v, raw_w);
        GPIO_PinWrite(GPIO2, 0U, 0U);
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    if (Current_OK(raw_u, raw_v, raw_w, adc_values))
        {
        if ((adc_frame == frame) && (valid_frames != 0U) && (live || enable_request || (foc_mode == 3U))) Timing_Stop(4U, frame, raw_u, raw_v, raw_w);
        else if (observer_in_use) Timing_Stop(9U, frame, raw_u, raw_v, raw_w);
        }
    if (trip)
        {
        GPIO_PinWrite(GPIO2, 0U, 0U);
        SDK_ISR_EXIT_BARRIER;
        return;
        }

    current_u_raw = raw_u;
    current_v_raw = raw_v;
    current_w_raw = raw_w;

#if BL_EXTENDED_STATS
    current_sum_raw = raw_u + raw_v + raw_w;

    Current_Phase_Average_Update(raw_u, raw_v, raw_w);
#endif

    // Inductance_Current_Check(raw_u, raw_v, raw_w);

    // Clarke: ADC counts, Q15 coefficients
    int32_t ialpha = (2 * raw_u - raw_v - raw_w) / 3;
    int32_t ibeta = (int32_t)(((bl_current_product_t)(raw_v - raw_w) * INV_SQRT3_Q15) >> 15);

    // Sensorless observer
    (void)Voltage_Estimation_Update(raw_u, raw_v, raw_w);
#if BL_EXTENDED_STATS
    voltage_module_squared = (int64_t)voltage_alpha_q15 * voltage_alpha_q15 + (int64_t)voltage_beta_q15 * voltage_beta_q15;
    if (voltage_module_squared < voltage_module_min) voltage_module_min = voltage_module_squared;
    if (voltage_module_squared > voltage_module_max) voltage_module_max = voltage_module_squared;
#endif

    const bool running_m3 = (foc_mode == 3U) && (m3_state != TEST_WAIT);
    uint32_t cos_index = running_m3 ? M3_Angle(phase_at_sample) : (uint32_t)(((uint64_t)phase_at_sample * LUT_SIZE) >> 32);
    // LUT
    uint32_t sin_index = cos_index + 2700U;
    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    int32_t cos_theta = cos_lut_q15[cos_index];
    int32_t sin_theta = cos_lut_q15[sin_index];

    /* Con |i| < 6000 conteggi per fase, |ialpha| <= 8000 e |ibeta| <= 6930.
     * I prodotti di Park e del modello resistivo usano 64 bit. */
    int32_t id = (int32_t)(((bl_current_product_t)ialpha * cos_theta + (bl_current_product_t)ibeta * sin_theta) >> 15);
    int32_t iq = (int32_t)((-(bl_current_product_t)ialpha * sin_theta + (bl_current_product_t)ibeta * cos_theta) >> 15);

    if (live && (run_stage == RUN_OPEN))
        {
        const uint32_t end = (run_kind == 2U) ? LIVE_OL_END : LIVE_CHECK;
        if ((live_frames >= end - M3_WINDOW) && (live_frames < end)) End_Sample(raw_u, raw_v, raw_w, id, iq);
        }

    // Publish results in ADC counts
    current_alpha_raw = ialpha;
    current_beta_raw = ibeta;
    current_d_raw = id;
    current_q_raw = iq;

#if BL_EXTENDED_STATS
    Current_Average_Update(id, iq);
#endif

    if (running_m3)
        {
        M3_Sample(id, iq);
        }
    else
        {
        // Current errors
        int32_t error_d = id_ref_raw - id;
        int32_t error_q = iq_ref_raw - iq;

        if (m2_armed != 0U)
            M2_TrackNominal(error_d, error_q, cos_theta, sin_theta);
        else
            PI_TrackOpenLoop(error_d, error_q, cos_theta, sin_theta);

        // PI controllers
        int32_t vd = PI_Fixed_Update(&pi_d_fixed, error_d);
        int32_t vq = PI_Fixed_Update(&pi_q_fixed, error_q);

        // Voltage limitation and anti-windup
        Voltage_Limit(&vd, &vq);

        if (m2_armed != 0U)
            M2_Publish(frame, cos_index, vd, vq);
        else
            FOC_CheckUpdate(vd, vq, cos_theta, sin_theta);

        // Publish results
        vd_pi_q15 = vd;
        vq_pi_q15 = vq;
        }

    /* Conservare la fase di D2 prima che l'ISR PWM incrementi voltage_phase. */
    observer_phase = voltage_phase;
    observer_m3 = running_m3 ? 1U : 0U;
    observer_log = logger_active ? 1U : 0U;
    /* Un solo produttore ADC. Pubblicazione per ultima, dopo i dati. */
    if (!trip && (frame == m2_frame) && (NVIC_GetPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn) == 0U))
        {
        if (valid_frames < 20000U) ++valid_frames;
        adc_frame = frame;
        observer_ready = 1U;
        }
    else
        {
        valid_frames = 0U;
        if (live || enable_request || running_m3) Timing_Stop((frame != m2_frame) ? 5U : 6U, frame, raw_u, raw_v, raw_w);
        }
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
    int frequency = 40;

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

    PRINTF("BL - current test M3\n");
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
    pwmConfig.enableDebugMode = false;
    pwmConfig.forceTrigger = kPWM_Force_Local;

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
    OC_Block();
    if (!PWM_DRV_Init3PhPwm())
        {
        OC_Block();
        PRINTF("PWM setup failed.\r\n");
        return 1;
        }
    OC_Block();

    /* Set the load okay bit for all submodules to load registers from their buffer */
    PWM_SetPwmLdok(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2, true);

    f_pwm = APP_DEFAULT_PWM_FREQUENCY;


    amplitude_max = 1.0f / sqrtf(3.0f);

    amplitude_normalized = 0.08f;

    amplitude_q15 = 0;

    phase_step = (uint32_t)(int64_t)((double)frequency * 4294967296.0 / (double)f_pwm);

    /* Start the PWM generation from Submodules 0, 1 and 2 */
    PWM_StartTimer(BOARD_PWM_BASEADDR, kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2);

    PWM_ClearStatusFlags(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1Flag);
    PWM_EnableInterrupts(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1InterruptEnable);

    NVIC_ClearPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn);

    EnableIRQ(FLEXPWM0_SUBMODULE0_IRQn);

    /* Contatori e trigger attivi, tutte le uscite A/B mascherate. */
    ADC_CurrentCalibration();
    if (!adc_cal_valid) Timing_Stop(7U, m2_frame, 0, 0, 0);
    if ((adc_offset_u < 30000) || (adc_offset_u > 35500) || (adc_offset_v < 30000) || (adc_offset_v > 35500) || (adc_offset_w < 30000) || (adc_offset_w > 35500)) Trip_Stop(TRIP_OFFSET, 0, 0, 0);
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS) Trip_Stop(TRIP_MASK, 0, 0, 0);
    PRINTF("\r\nM3-L9. EndRms. PWM masked at boot. x 0 status/ack. m 3 DRY. x 2, x 3, x 4 ENABLE OUTPUTS. x 4 = virtual PI only on REAL open-loop PWM. x -1 software stop.\r\n");
    Output_Status(false);
    amplitude_q15 = (int32_t)roundf(amplitude_max * amplitude_normalized * 32768.0f);

    char command;
    float value;

    while (1U)
        {
        PRINTF("\r\nCommand: [f %d] [a %.2f] [i %d] [d %d] [l 0] [p 0] [r 0] [m 0/1/2/3] [x 0/-1/2/3/4] [t 0/1]",  frequency, amplitude_normalized, inductance_amplitude_q15, deadtime_q15);

        if (SCANF(" %c %f", &command, &value) == 2)
            {
            if (command == 'x')
                {
                Output_Command(value);
                continue;
                }
            if ((command == 'm') && (value == 0.0f) && m3_report)
                {
                M3_Read();
                continue;
                }
            if (trip || live || enable_request || (foc_mode == 3U))
                {
                PRINTF("\r\nBusy or latched fault. Use x 0 or m 0.\r\n");
                continue;
                }
            if ((command == 'm') && (value == 0.0f) && !m3_report && (run_kind != 0U) && !foc_mode && !m2_report)
                {
                PRINTF("\r\nNo M3 data for this run. Use x 0.\r\n");
                continue;
                }
            if ((command == 'm') && (value == 3.0f))
                {
                M3_Start();
                continue;
                }
            if ((command != 't') && !((command == 'm') && (value == 0.0f))) run_permit = 0U;
            /* Un cambio di f o a interrompe la prova prima del nuovo comando. */
            if (((command == 'f') || (command == 'a')) && (foc_mode == 2U)) M2_Command(0.0f);

            switch (command)
                {
                case 't':
                    if ((value == 0.0f) || (value == 1.0f))
                        {
                        scope_m3_only = (value == 1.0f) ? 1U : 0U;
                        PRINTF("\r\nP2_4 M3 only = %d\r\n", (int)scope_m3_only);
                        }
                    else PRINTF("\r\nt 0 continuous, t 1 M3 only\r\n");
                break;

                case 'f':
                    if ((value >= -50.0f) && (value <= 50.0f))
                        {
                        valid_frames = 0U;
                        frequency = value;
                        phase_step = (uint32_t)(int64_t)((double)frequency * 4294967296.0 / f_pwm);
                        }
                    else
                        PRINTF("\r\nFrequency out of range\r\n");
                break;

                case 'a':
                    if ((value >= 0.0f) && (value <= 0.20f))
                        {
                        valid_frames = 0U;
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
#if BL_EXTENDED_STATS
                    {
                    uint32_t primask = DisableGlobalIRQ();

                    bemf_module_min = UINT64_MAX;
                    bemf_module_max = 0;

                    voltage_module_min = UINT64_MAX;
                    voltage_module_max = 0;

                    EnableGlobalIRQ(primask);

                    PRINTF("\r\nBEMF statistics reset\r\n");
                    }
#else
                    PRINTF("\r\nExtended statistics disabled (BL_EXTENDED_STATS=0). M3 statistics active.\r\n");
#endif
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

                case 'm':
                    if ((value == 1.0f) || (value == 2.0f)) m3_report = false;
                    M2_Command(value);
                break;

                default:
                    PRINTF("\r\nUnknown command\r\n");
                break;
                }

            PRINTF("\r\nFrequency = %d Hz, Amplitude = %.2f\r\n", frequency , amplitude_normalized);
            }
        }
    }
