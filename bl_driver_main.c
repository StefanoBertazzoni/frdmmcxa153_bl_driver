/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * M3-L26 - FRDM-MCXA153, prova temporizzata con uscite REALI, 20 kHz.
 * NON alimentare il ponte per il collaudo dei pin. Driver disabilitati.
 * Verificare su tutte e sei le uscite polarita', dead time, avvio e arresto.
 * L'installazione richiede protezioni hardware indipendenti e arresto fisico.
 * Il codice non rileva tensione bus, rotore fermo, blocco CPU o guasti del driver.
 * Non usare breakpoint durante la prova di potenza.
 * Boot mascherato, 40 Hz, a 0.08, d 524. m 3 rimane DRY. Attendere 0.3 s per m 0.
 * m 4 DRY. A bus scollegato, dopo 0.3 s leggere m 0. In AVG prova
 * Entry_Sample con una finestra sintetica separata. Il campione 711 e'
 * un picco artificiale con modulo 3336, somma -372. La prova
 * contiene tre picchi isolati. Atteso OK in L23, PEAK in modo L22.
 * Il numero di frame SIM parte da zero. Nessun dato sintetico entra
 * in ADC, PI, osservatore o protezioni. Non rilascia consensi LIVE.
 * Non riproduce il carico completo di x 2 o x 3 con motore alimentato.
 * x 5 ABILITA il PWM REALE per ascolto. Durata massima nominale di 10 s
 * inclusa la rampa di 100 ms. Fase imposta a 40 Hz, ampiezza finale 0.08.
 * x 1 termina solo x 5. x -1 mantiene lo sgancio software con blocco.
 * x 5 non usa i PI e non concede Ready. La scadenza dipende dalla ISR PWM.
 * Dopo i primi 500 ms confronta anche le RMS campionate su blocchi di
 * 100 ms con 2000 conteggi per fase. Soglia di prova, non dato di targa.
 * Non riparte da solo. Il rotore puo' proseguire per inerzia.
 * L26. x 6 varia Id, x 7 varia Iq. Entrambi usano il percorso di x 3
 * (run_kind=3) con gli stessi controlli e il consenso monouso di x 2.
 * Run riporta il comando effettivo. Nei 1000 ms PI riduce il riferimento
 * scelto di 120 conteggi da 300 a 600 ms, lasciando invariato l'altro.
 * Se il riferimento scelto e' <= 120 esegue x 3 senza gradino (Step=SKIP).
 * Fase imposta a 40 Hz, nessuna stima della coppia da questa prova.
 * Win e Track usano il riferimento effettivo (Track ne riporta la media).
 * Edge confronta i primi 100 ms dopo ogni fronte con i 100 ms precedenti,
 * alla stessa fase imposta a 40 Hz. Media mobile di 5 ms, passo 2.5 ms.
 * T90_us e' il tempo a fine prima media >=90% confermata dalla successiva,
 * oppure NA. Over_raw stima l'eccesso sul gradino. Il massimo assoluto
 * della variazione sull'altro asse e' Qpk_raw in x 6 e Dpk_raw in x 7.
 * Sono stime sensibili al rumore residuo.
 * ErrD e ErrQ sono riferimento meno misura media negli ultimi 100 ms
 * del livello raggiunto. Tutte le correnti sono in conteggi ADC.
 * x 3, x 6, x 7 e m 5 hanno 20000 periodi PI (1 s), inclusi i primi 400
 * di transizione (20 ms). Seguono 19600 periodi a peso pieno (980 ms).
 * m 5 DRY a bus scollegato, uscite mascherate. Leggere m 0 dopo 1.3 s.
 * m 3, m 4 e x 4 mantengono 400 + 1600 periodi (100 ms totali).
 * La fase elettrica rimane imposta, senza regolazione di coppia o velocita'.
 * La rampa si applica al contributo PI rispetto al centro di precarica,
 * non alla tensione totale. I limiti dei PI e i contatori di saturazione
 * restano attivi sin dal primo campione. m 3 e x 4 simulano la stessa rampa.
 * Ramp e Full contano i comandi selezionati. Un eventuale rientro
 * anticipato o uno sgancio possono accorciare la prova.
 * x 0 dopo x 2, x 3 o x 4, nella stessa finestra OL di
 * EndRms, misura la fondamentale delle tre correnti su 4 periodi elettrici.
 * I1pk_raw = ampiezze di picco in conteggi ADC. Sum = modulo della somma
 * vettoriale delle tre fondamentali. Non e' la somma dei moduli.
 * Phase_deg in gradi elettrici. V-U e W-U sono riferiti a U. Un angolo
 * negativo indica ritardo. Per la sequenza U,V,W equilibrata ci si aspetta
 * V-U=-120.0, W-U=120.0 e W-V=-120.0. NA indica misura non disponibile.
 * L'analisi non modifica il consenso ai PI. Non usa l'angolo della PLL.
 * x 2, x 3 e x 4 usano lo stesso profilo nominale. Da 0 a 0.08 nei
 * primi 100 ms. Da 300 a 400 ms scendono a circa 0.075, poi costante.
 * x 3 usa lo stesso controllo RMS di x 5 dopo i primi 500 ms (Fault=11).
 * PIreal riporta i comandi PI accettati nel percorso PWM di x 3. Changed
 * conta quelli con correzione d/q diversa da zero rispetto alla precarica.
 * Track riassume tutti i campioni PI (rampa inclusa), non solo gli
 * ultimi 50 ms come nella L23. Win riporta blocchi da 2000 campioni
 * con medie, errori assoluti medi in conteggi ADC e saturazioni.
 * Start_ms e' relativo al primo campione PI. N<2000 indica un blocco
 * interrotto. N dei campioni puo' precedere di uno i comandi selezionati.
 * In caso di guasto il campione scartato da Current_OK non viene contato.
 * x 2 ABILITA il PWM per 1 s in anello aperto. Poi x 0 mostra picchi e Ready.
 * x 3 ABILITA il PWM solo dopo x 2 con Ready=1. Finestra di consenso 30 s.
 * x 4 ABILITA il PWM REALE, solo SVPWM nominale, con PI virtuali.
 * Non richiede Ready e non concede Ready. x 3 resta indipendente.
 * Tutte le prove LIVE partono da ampiezza zero con rampa di
 * ampiezza di 100 ms a 40 Hz imposti. Nessuna verifica meccanica di aggancio.
 * x 3 ripete 600 ms di anello aperto, rampa inclusa. Ricontrolla le 3 correnti,
 * calcola la media per 100 ms, PI per 1 s, rientro di 3.2 ms, altri 100 ms
 * in anello aperto, poi maschera. Leggere x 0 e m 0 a prova terminata.
 * x 3 termina normalmente a 36065 periodi PWM (1803.25 ms).
 * x 4 mantiene il profilo breve della L23, 18065 periodi PWM.
 * x 4 misura la richiesta rispetto al centro di ogni asse prima di M3_Clip.
 * P e I sono i singoli termini in Q15, I include la precarica. dP e dI
 * sono variazioni dal primo campione PI. I massimi assoluti sono indipendenti.
 * Sat conta una volta ogni campione limitato. SatBoth indica la sovrapposizione.
 * MaxSeqSat conta i campioni consecutivi anche se cambia l'asse limitato.
 * I controlli sui segni e sui campioni restano attivi. Con bus
 * scollegato x 4 puo' terminare con Fault=10. Per la prova DRY usare m 3.
 * Consenso sperimentale, uguale per OL e AVG. In ciascuna finestra di 2000
 * periodi si richiedono i sei segni. BL_ALLOW_ISOLATED_PEAKS=1
 * ammette fino a 3 periodi con picco in [3200,3600) per finestra.
 * Entrambi i vicini di ogni picco devono avere tutte le fasi < 2800
 * in modulo. Vale anche se cambia la fase. Dal quarto si ha HITS,
 * con un vicino >= 2800 CLUSTER. Da 3600 PEAK. Con l'opzione a 0
 * si ripristina il veto L22 a 3200. Sono conteggi di prova provvisori.
 * Nessun filtro sulle correnti. Resta invariata la base di LOAD.
 * Primo e ultimo periodo sotto 2800. MaxSeq include anche cambi di fase.
 * L20. OverN resta il numero di periodi in cui p=max(|U|,|V|,|W|) >= 2800.
 * Al posto di TOTAL si usa LOAD, somma ponderata su 100 ms. Ogni periodo
 * con p >= 2800 contribuisce max(p*p - 2800*2800, D/5), con
 * D = 3200*3200 - 2800*2800. La soglia empirica e' 20*D. Il minimo
 * equivale a contare cinque superamenti lievi come uno al limite.
 * Con 101 superamenti o piu' il consenso viene quindi sempre negato.
 * LoadPct e' la percentuale del limite, arrotondata solo in stampa.
 * Il confronto effettivo usa la somma intera. Non e' un modello termico.
 * PEAK, EDGE, REPEAT e gli sganci restano indipendenti da LOAD.
 * MaxSeq <= 5 in x 2, x 3 e x 4. Adjacent=1 indica almeno una coppia.
 * Il consenso OL richiede anche RMS < 2000 su ogni fase, senza
 * arrotondamento. x 2 termina comunque allo scadere, senza riavvio.
 * In x 3 rimane attivo lo sgancio RMS a blocchi anche in AVG e PI.
 * La regola riguarda solo l'ingresso. Lo sgancio resta sul singolo campione
 * di fase a 6000. Questi parametri di prova non sono limiti nominali.
 * x 4 riporta OL_OK e AVG_OK senza applicare i PI o concedere Ready.
 * Con x 0, Gate indica il primo motivo di rifiuto. WAIT = non valutata.
 * x 0 dopo 2 s per x 3, dopo 1.2 s per x 2 e x 4. Unita' Q15 di duty.
 * M3-L26 mantiene i guadagni della prova 2703/27 per entrambi gli assi.
 * Durante il PWM reale in anello aperto, con foc_mode=0, si omette la
 * verifica PI di banco. vd_pi_q15, vq_pi_q15 e pi_track_* mantengono
 * l'ultimo valore finche' M3 non li aggiorna. Correnti d/q, osservatore,
 * controlli di tempo, soglie, statistiche OL e AVG restano attivi.
 * L21. PeakSample in x 0 descrive il primo massimo in modulo per
 * finestra OL e AVG fra i campioni validi con picco >= 2800. Frame ha
 * la stessa origine di PeakFrame (picco globale). HitN conta i periodi
 * con picco >= 3200 nella finestra. Sum e' la somma istantanea con segno.
 * Questi dati non entrano nella decisione. Nessuna stampa in ISR.
 * BL_PEAK_TRACE=0 esclude la traccia a sette campioni. Con valore 1
 * si ripristinano le tracce opzionali di x 4. Ricontrollare i tempi.
 * Solo x 4 con BL_PEAK_TRACE=1, lettura con x 0 a fine prova. Le tracce registrano
 * il primo massimo assoluto fra le fasi in ciascuna finestra di 2000 periodi.
 * k=-3..3 e' lo scarto in periodi PWM dal picco (50 us nominali ciascuno).
 * U,V,W e Sum=U+V+W sono conteggi ADC con offset rimosso, senza filtri.
 * Lut e' m2_ref_index del comando, non la posizione misurata del rotore.
 * MeanAbsSum media |Sum| su tutta la finestra. OverN conta i periodi con
 * almeno una fase >= 2800 in modulo. OverMeanAbsSum media |Sum| solo su
 * questi periodi (-1 se assenti). I campioni di contorno possono appartenere
 * alla finestra adiacente e non entrano nelle statistiche della finestra.
 * Il residuo da solo non identifica l'origine dei picchi. Nessuna correzione
 * dei campioni o modifica a protezioni, permessi, riferimenti e PWM.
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
 * 6 guasto, 7 ascolto. Run indica l'ultima richiesta. Ready abilita x 3, x 6 o x 7.
 * MaxU/V/W = massimi assoluti di fase dall'apertura. Signs=63 indica entrambe
 * le polarita' viste su ogni fase negli ultimi 100 ms della verifica in OL.
 * AvgSigns verifica di nuovo i sei segni durante la media prima dei PI.
 * Bit 0/1 U+/-, 2/3 V+/-, 4/5 W+/-. Soglie empiriche e modificabili:
 * 800 conteggi per i segni. Signs=63 e Gate=OL Result=OK richiesti per x 2.
 * Peak misura l'intera prova, PeakFrame indica il primo massimo (indice da 0).
 * EndPeak misura solo gli ultimi 2000 periodi di RUN_OPEN, prima di M3.
 * Sono i periodi 10000..11999 in x 3 e x 4, 18000..19999 in x 2.
 * EndN indica quanti campioni sono stati acquisiti in questa finestra.
 * x 3 ripete la verifica OL e richiede anche Gate=AVG Result=OK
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
 *        10 correnti incompatibili con la prova PI, 11 RMS eccessiva in x 3 e x 5.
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
#error "M3-L26 richiede una soglia di 6000 conteggi per fase"
#endif
#ifndef BL_PEAK_TRACE
#define BL_PEAK_TRACE 0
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

#define PI_KP_Q30        2703
#define PI_KI_TS_Q30     27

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
#define M3_TRACK_BLOCKS 10U
#define M3_LONG_FRAMES (M3_TRACK_BLOCKS * M3_WINDOW)
#if (M3_LONG_FRAMES != APP_DEFAULT_PWM_FREQUENCY) || (M3_LONG_FRAMES * 65536ULL > 2147483647ULL)
#error "Controllare la durata PI e i limiti delle somme di tracking"
#endif
#define M3_STEP_RAW 120
#define M3_STEP_START (3U * M3_WINDOW)
#define M3_STEP_END (6U * M3_WINDOW)
#define STEP_BIN 50U
#define STEP_BINS (M3_WINDOW / STEP_BIN)
#define STEP_PERIOD (APP_DEFAULT_PWM_FREQUENCY / 40U / STEP_BIN)
#if M3_WINDOW != 2000U || M3_TRACK_BLOCKS != 10U || STEP_BIN != 50U || STEP_PERIOD != 10U
#error "Ricalcolare finestre e fase delle prove x 6 e x 7"
#endif
#define M3_RETURN 64U
#define M3_BLEND_FRAMES 400U
#if (M3_BLEND_FRAMES < 1U) || (M3_BLEND_FRAMES > (M3_WINDOW / 2U))
#error "La seconda meta' della finestra PI deve avere peso pieno"
#endif
#define M3_CORRECTION_Q15 160
#define M3_DUTY_LIMIT_Q15 384U
#define M3_SAT_MAX 20U

enum { TRIP_NONE, TRIP_PHASE, TRIP_FIFO, TRIP_TIMING, TRIP_OFFSET, TRIP_MASK, TRIP_MANUAL, TRIP_CONTROL, TRIP_ADC_RANGE, TRIP_TIMEOUT, TRIP_SIGNAL, TRIP_LISTEN_RMS };
enum { TEST_IDLE, TEST_WAIT, TEST_AVG, TEST_PI, TEST_RETURN, TEST_DONE, TEST_FAULT };
enum { END_NORMAL, END_CANCEL, END_SATURATION, END_FAULT };

#define LIVE_RAMP 2000U
#define LIVE_CHECK 12000U
#define LIVE_OL_END 20000U
#define LIVE_TAIL 2000U
#define LIVE_MAX_FRAMES 21000U
/* Solo x 3. Una scadenza oltre l'ultimo periodo regolare. */
#define LIVE_X3_END (LIVE_CHECK + M3_WINDOW + M3_LONG_FRAMES + M3_RETURN + 1U + LIVE_TAIL)
#define LIVE_X3_TIMEOUT (LIVE_X3_END + 1U)
#define LISTEN_KIND 5U
#define LISTEN_FRAMES (10U * APP_DEFAULT_PWM_FREQUENCY)
#define LISTEN_SETTLE (APP_DEFAULT_PWM_FREQUENCY / 2U)
#define LISTEN_BLOCK (APP_DEFAULT_PWM_FREQUENCY / 10U)
#define LISTEN_RMS_RAW 2000U
#define LISTEN_SQ_LIMIT (1ULL * LISTEN_BLOCK * LISTEN_RMS_RAW * LISTEN_RMS_RAW)
#define LIVE_PERMIT_TICKS 600000U
#define LIVE_SIGNAL_RAW 800
#define LIVE_ENTRY_MAX 2800U
/* Consenso temporaneo di banco. A 0 ripristina il criterio L22.
 * ENTRY_PEAK_EXCL resta la base di HitN e LoadPct in entrambi i modi. */
#ifndef BL_ALLOW_ISOLATED_PEAKS
#define BL_ALLOW_ISOLATED_PEAKS 1
#endif
#define ENTRY_PEAK_EXCL 3200U
#define ENTRY_ISOLATED_EXCL 3600U
#define ENTRY_ISOLATED_MAX 3U
#if ((BL_ALLOW_ISOLATED_PEAKS != 0) && (BL_ALLOW_ISOLATED_PEAKS != 1)) || (ENTRY_ISOLATED_EXCL <= ENTRY_PEAK_EXCL) || (ENTRY_ISOLATED_EXCL >= OC_PHASE_LIMIT_RAW)
#error "Controllare il criterio di consenso per i picchi isolati"
#endif
#define ENTRY_EQUIV_MAX 20U
#define ENTRY_SEQ_MAX 5U
#define ENTRY_SPAN_SQ (ENTRY_PEAK_EXCL * ENTRY_PEAK_EXCL - LIVE_ENTRY_MAX * LIVE_ENTRY_MAX)
#define ENTRY_LOAD_FLOOR (ENTRY_SPAN_SQ / 5U)
#define ENTRY_LOAD_LIMIT (1ULL * ENTRY_EQUIV_MAX * ENTRY_SPAN_SQ)
#if (M3_WINDOW != LISTEN_BLOCK) || (LIVE_CHECK != LISTEN_SETTLE + M3_WINDOW)
#error "Controllare l'allineamento delle finestre RMS e di ingresso"
#endif
#if (ENTRY_PEAK_EXCL <= LIVE_ENTRY_MAX) || (ENTRY_PEAK_EXCL >= OC_PHASE_LIMIT_RAW) || (ENTRY_EQUIV_MAX >= M3_WINDOW) || (ENTRY_EQUIV_MAX == 0U) || (ENTRY_LOAD_FLOOR == 0U)
#error "Controllare le soglie di consenso M3"
#endif
#define LIVE_TARGET_Q15 1513
#define LIVE_HOLD_Q15 1419
#define LIVE_DROP_START 6000U
#define LIVE_DROP_LEN 2000U
#if (LIVE_HOLD_Q15 <= 0) || (LIVE_HOLD_Q15 >= LIVE_TARGET_Q15) || (LIVE_DROP_LEN == 0U) || (LIVE_DROP_START < LIVE_RAMP) || ((LIVE_DROP_START + LIVE_DROP_LEN + M3_WINDOW) > LIVE_CHECK)
#error "Controllare il profilo nominale prima della finestra di consenso"
#endif
#define REARM_QUIET_FRAMES 1000U
#define REARM_MAX_RAW 800U
enum { RUN_IDLE, RUN_PRIME, RUN_OPEN, RUN_M3, RUN_TAIL, RUN_DONE, RUN_FAULT, RUN_LISTEN };
static volatile uint32_t run_stage, run_kind, run_permit, run_stamp, run_prime, run_tail;
static volatile uint32_t run_u, run_v, run_w, run_signs, run_qualified, avg_signs;
static volatile uint32_t live_frames, live_peak, live_peak_frame;
static volatile uint32_t listen_stop, listen_count;
static volatile uint64_t listen_sq_u, listen_sq_v, listen_sq_w;
static volatile uint32_t ol_end_peak, ol_end_count;
static volatile uint32_t ol_max_u, ol_max_v, ol_max_w;
static volatile uint32_t ol_over_u, ol_over_v, ol_over_w;
static volatile uint32_t ol_seq_u, ol_seq_v, ol_seq_w;
static volatile uint32_t ol_max_seq_u, ol_max_seq_v, ol_max_seq_w;
static volatile uint64_t ol_sq_u, ol_sq_v, ol_sq_w;
static volatile int32_t ol_sum_d, ol_sum_q;

/* Sei accumulatori per la proiezione sincrona di U, V, W.
 * 2000 * 5999 * 128 < INT32_MAX. Nessun buffer dei campioni. */
#if (LUT_SIZE != 3600U) || (M3_WINDOW != 2000U) || (M3_STEP_40HZ != 8589934U)
#error "Verificare base dei tempi e LUT per la misura delle fasi"
#endif
#if (M3_WINDOW * 128ULL * (OC_PHASE_LIMIT_RAW - 1U)) > 2147483647ULL
#error "Ridimensionare gli accumulatori delle fondamentali"
#endif
#define OL_PHASE_MIN_RAW 100
typedef struct
    {
    int32_t re;
    int32_t im;
    } OL_Phasor_t;

static volatile OL_Phasor_t ol_u1, ol_v1, ol_w1;
static volatile uint32_t quiet_count, quiet_frame, reset_required;
static volatile uint32_t trip, live, enable_request, adc_frame, valid_frames;
static volatile uint32_t observer_ready, observer_m3, observer_phase, observer_log;
static volatile uint32_t m3_observed;
static volatile int32_t trip_u, trip_v, trip_w;
static volatile uint32_t m3_state, m3_reason, m3_cancel, m3_count, m3_sent, m3_returned, m3_sat, m3_streak;
static volatile uint32_t m3_offset, m3_peak, m3_first, m3_current_peak, m3_active_peak, m3_live;
static volatile int32_t m3_id_ref, m3_iq_ref, m3_vd0, m3_vq0, m3_vd, m3_vq;
static int32_t m3_sum_d, m3_sum_q;
static volatile uint32_t real_changed, real_samples;
static volatile uint32_t m3_pi_frames, track_slot;
typedef struct
    {
    int32_t d, q, abs_d, abs_q;
    uint32_t sat;
    } TrackBlock_t;
static volatile TrackBlock_t track_blocks[M3_TRACK_BLOCKS];
/* Il flag di comando cambia solo dopo aver accettato una nuova prova.
 * I dati parziali non vengono mai usati per stimare i transitori. */
enum { STEP_NONE = 0, STEP_ID = 6, STEP_IQ = 7 };
static volatile uint32_t run_step;
static volatile int32_t step_delta;
typedef struct
    {
    int32_t d, q;
    } StepBin_t;
static volatile StepBin_t step_bins[4][STEP_BINS];
static uint32_t step_left, step_index;
static int32_t step_d, step_q;

typedef struct
    {
    int32_t d, q;
    } CurrentRefs_t;

/* Riferimenti identici nel PI, nelle statistiche e nel report. */
static inline CurrentRefs_t Step_References(uint32_t n)
    {
    CurrentRefs_t ref = {m3_id_ref, m3_iq_ref};
    if ((n >= M3_STEP_START) && (n < M3_STEP_END))
        {
        if (run_step == STEP_IQ) ref.q += step_delta;
        else if (run_step == STEP_ID) ref.d += step_delta;
        }
    return ref;
    }

/* Finestre 3,4 e 6,7. Le somme sono pubblicate solo ogni 50 campioni.
 * Nessuna divisione o pulizia dell'intero buffer nella ISR. */
static inline void Step_Sample(uint32_t slot, bool begin, int32_t id, int32_t iq)
    {
    if ((slot != 2U) && (slot != 3U) && (slot != 5U) && (slot != 6U)) return;
    if (begin)
        {
        step_index = 0U;
        step_left = STEP_BIN;
        step_d = 0;
        step_q = 0;
        }
    step_d += id;
    step_q += iq;
    if (--step_left != 0U) return;
    const uint32_t row = (slot < 5U) ? slot - 2U : slot - 3U;
    if (step_index < STEP_BINS)
        {
        step_bins[row][step_index].d = step_d;
        step_bins[row][step_index].q = step_q;
        ++step_index;
        }
    step_left = STEP_BIN;
    step_d = 0;
    step_q = 0;
    }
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

/* La soglia di ingresso e' distinta da OC_PHASE_LIMIT_RAW.
 * Un periodo conta al massimo una volta, anche con due fasi oltre soglia.
 * Il produttore ADC aggiorna solo campioni validi. La ISR PWM decide una
 * volta per finestra. Il main legge solo a prova conclusa. */
enum { ENTRY_WAIT, ENTRY_OK, ENTRY_COUNT, ENTRY_SIGNS, ENTRY_PEAK, ENTRY_EDGE, ENTRY_REPEAT, ENTRY_LOAD, ENTRY_RMS, ENTRY_HITS, ENTRY_CLUSTER };

typedef struct
    {
    uint32_t n, over, seq, first, max_seq, result;
    uint64_t load;
    uint32_t diag_peak, diag_frame, diag_hits;
    uint32_t last_hit, clustered;
    int32_t diag_u, diag_v, diag_w;
    } EntryWindow_t;

static volatile EntryWindow_t entry_ol, entry_avg;
static volatile EntryWindow_t entry_sim;
static volatile bool m3_sim;

static inline void Entry_Reset(volatile EntryWindow_t *gate)
    {
    gate->n = 0U;
    gate->over = 0U;
    gate->load = 0U;
    gate->seq = 0U;
    gate->first = 0U;
    gate->max_seq = 0U;
    gate->result = ENTRY_WAIT;
    gate->diag_peak = 0U;
    gate->diag_hits = 0U;
    gate->last_hit = 0U;
    gate->clustered = 0U;
    /* I dati della terna sono validi solo se diag_peak >= LIVE_ENTRY_MAX. */
    }

static inline void Entry_Sample(volatile EntryWindow_t *gate, int32_t u, int32_t v, int32_t w, uint32_t frame)
    {
    const uint32_t peak = Peak3(u, v, w);
    const uint32_t n = gate->n;
    if (peak >= LIVE_ENTRY_MAX)
        {
        const uint32_t seq = gate->seq + 1U;
        gate->seq = seq;
        if (seq > gate->max_seq) gate->max_seq = seq;
        ++gate->over;
        const uint32_t hit = (peak >= ENTRY_PEAK_EXCL);
        if (hit) ++gate->diag_hits;
        /* seq > 1 significa che anche il campione precedente era >= 2800.
         * last_hit viene letto solo in quel caso. Dopo un campione basso
         * seq riparte da 1 e last_hit viene sostituito prima dell'uso. */
        if ((seq > 1U) && (hit || gate->last_hit)) gate->clustered = 1U;
        gate->last_hit = hit;
        if (peak > gate->diag_peak)
            {
            gate->diag_frame = frame;
            gate->diag_u = u;
            gate->diag_v = v;
            gate->diag_w = w;
            gate->diag_peak = peak;
            }
        /* Un solo picco per periodo. Current_OK ha gia' escluso p >= 6000.
         * p*p entra in 32 bit. Solo la somma richiede 64 bit. */
        const uint32_t excess = peak * peak - LIVE_ENTRY_MAX * LIVE_ENTRY_MAX;
        gate->load += (excess < ENTRY_LOAD_FLOOR) ? ENTRY_LOAD_FLOOR : excess;
        if (n == 0U) gate->first = 1U;
        }
    else gate->seq = 0U;
    gate->n = n + 1U;
    }

static inline bool Entry_Decide(volatile EntryWindow_t *gate, uint32_t count, uint32_t signs, uint32_t peak)
    {
    uint32_t result = ENTRY_OK;
    if ((count != M3_WINDOW) || (gate->n != M3_WINDOW)) result = ENTRY_COUNT;
    else if (signs != 63U) result = ENTRY_SIGNS;
#if BL_ALLOW_ISOLATED_PEAKS
    /* Rifiutare anche un massimo non documentato nella stessa finestra. */
    else if ((peak >= ENTRY_ISOLATED_EXCL) ||
             (((peak >= ENTRY_PEAK_EXCL) || gate->diag_hits) &&
              ((peak != gate->diag_peak) || !gate->diag_hits))) result = ENTRY_PEAK;
    else if (gate->diag_hits > ENTRY_ISOLATED_MAX) result = ENTRY_HITS;
    else if (gate->clustered) result = ENTRY_CLUSTER;
#else
    else if (peak >= ENTRY_PEAK_EXCL) result = ENTRY_PEAK;
#endif
    else if (gate->first || gate->seq) result = ENTRY_EDGE;
    else if (gate->max_seq > ENTRY_SEQ_MAX) result = ENTRY_REPEAT;
    else if (gate->load > ENTRY_LOAD_LIMIT) result = ENTRY_LOAD;
    /* OL. I totali provengono dagli stessi 2000 campioni, senza
     * moltiplicazioni aggiuntive nella ISR ADC. In x 3 Listen_Check
     * sorveglia sia OL che AVG prima del primo comando PI. */
    else if ((gate == &entry_ol) &&
             ((ol_sq_u >= LISTEN_SQ_LIMIT) || (ol_sq_v >= LISTEN_SQ_LIMIT) ||
              (ol_sq_w >= LISTEN_SQ_LIMIT))) result = ENTRY_RMS;
    gate->result = result;
    return result == ENTRY_OK;
    }

static void Entry_Print(const char *label, const volatile EntryWindow_t *gate)
    {
    const char *why;
    switch (gate->result)
        {
        case ENTRY_WAIT: why = "WAIT"; break;
        case ENTRY_OK: why = "OK"; break;
        case ENTRY_COUNT: why = "COUNT"; break;
        case ENTRY_SIGNS: why = "SIGNS"; break;
        case ENTRY_PEAK: why = "PEAK"; break;
        case ENTRY_HITS: why = "HITS"; break;
        case ENTRY_CLUSTER: why = "CLUSTER"; break;
        case ENTRY_EDGE: why = "EDGE"; break;
        case ENTRY_REPEAT: why = "REPEAT"; break;
        case ENTRY_LOAD: why = "LOAD"; break;
        case ENTRY_RMS: why = "RMS"; break;
        default: why = "INVALID"; break;
        }
    /* Solo a prova conclusa, con uscite ferme. Nessuna divisione in ISR. */
    const uint32_t pct10 = (uint32_t)((gate->load * 1000ULL + ENTRY_LOAD_LIMIT / 2U) / ENTRY_LOAD_LIMIT);
    PRINTF("Gate=%s Result=%s N=%d OverN=%d Adjacent=%d MaxSeq=%d SeqLimit=%d LoadPct=%d.%d\r\n",
           label, why, (int)gate->n, (int)gate->over, (int)(gate->max_seq >= 2U),
           (int)gate->max_seq, (int)ENTRY_SEQ_MAX, (int)(pct10 / 10U), (int)(pct10 % 10U));
    if (gate->diag_peak >= LIVE_ENTRY_MAX)
        {
        const int u = (int)gate->diag_u;
        const int v = (int)gate->diag_v;
        const int w = (int)gate->diag_w;
        PRINTF("PeakSample=%s Frame=%d Abs=%d U=%d V=%d W=%d Sum=%d HitN=%d Cluster=%d\r\n",
               label, (int)gate->diag_frame, (int)gate->diag_peak, u, v, w,
               u + v + w, (int)gate->diag_hits, (int)gate->clustered);
        }
    }

/* Solo m 4. Includere il valore di soglia, un massimo ripetuto e un
 * superamento piu' basso. Non toccare i dati o i consensi delle prove reali. */
static inline void Sim_Sample(uint32_t k)
    {
    if (k == 700U) Entry_Sample(&entry_sim, 3200, -1600, -1600, k);
    else if (k == 711U) Entry_Sample(&entry_sim, -3336, 1432, 1532, k);
    else if (k == 1311U) Entry_Sample(&entry_sim, 1668, -3336, 1668, k);
    else if (k == 1500U) Entry_Sample(&entry_sim, -1400, -1400, 2800, k);
    else Entry_Sample(&entry_sim, 0, 0, 0, k);
    }

static void Sim_Report(void)
    {
    /* Segni attesi delle terne di prova. Mai usare il risultato per Ready. */
    (void)Entry_Decide(&entry_sim, m3_count, 63U, entry_sim.diag_peak);
    const bool masked = ((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == OC_BITS;
    const bool pass = masked && !live && !enable_request && !run_permit &&
        !trip && !timing_code && !m3_live && (m3_state == TEST_DONE) &&
        (m3_reason == END_NORMAL) && (m3_sent == M3_WINDOW) &&
        (m3_returned == M3_RETURN) && (m3_observed == 2U * M3_WINDOW + M3_RETURN) &&
        (entry_sim.result == (BL_ALLOW_ISOLATED_PEAKS ? ENTRY_OK : ENTRY_PEAK)) && (entry_sim.over == 4U) &&
        (entry_sim.max_seq == 1U) && (entry_sim.diag_hits == 3U) &&
        (entry_sim.diag_frame == 711U) && (entry_sim.diag_peak == 3336U) &&
        (entry_sim.diag_u == -3336) && (entry_sim.diag_v == 1432) &&
        (entry_sim.diag_w == 1532);
    Entry_Print("SIM", &entry_sim);
    PRINTF("PeakTest=%s Mask=%d Live=%d Timing=%d Fault=%d\r\n",
           pass ? "PASS" : "FAIL", (int)masked, (int)live, (int)timing_code, (int)trip);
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

/* ADC. Proiezione su exp(-j*theta), con theta del PWM campionato.
 * Il prodotto in Q15 viene ridotto a Q7 prima della somma. */
static inline void OL_Project(volatile OL_Phasor_t *p, int32_t i, int32_t c, int32_t s)
    {
    p->re += (i * c) >> 8;
    p->im -= (i * s) >> 8;
    }

static inline void OL_FundamentalSample(int32_t u, int32_t v, int32_t w, uint32_t index)
    {
    const uint32_t sine = (index >= 900U) ? (index - 900U) : (index + 2700U);
    const int32_t c = cos_lut_q15[index];
    const int32_t s = cos_lut_q15[sine];
    OL_Project(&ol_u1, u, c, s);
    OL_Project(&ol_v1, v, c, s);
    OL_Project(&ol_w1, w, c, s);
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
    Entry_Sample(&entry_ol, u, v, w, live_frames);
    End_Over(au, &ol_over_u, &ol_seq_u, &ol_max_seq_u);
    End_Over(av, &ol_over_v, &ol_seq_v, &ol_max_seq_v);
    End_Over(aw, &ol_over_w, &ol_seq_w, &ol_max_seq_w);
    ol_sq_u += au * au;
    ol_sq_v += av * av;
    ol_sq_w += aw * aw;
    ol_sum_d += id;
    ol_sum_q += iq;
    OL_FundamentalSample(u, v, w, m2_ref_index);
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

/* Solo main, dopo lo stop. Ricerca nel primo quadrante per prodotto
 * vettoriale. La LUT fornisce un passo di 0.1 gradi, senza libm aggiuntiva.
 * Le somme delle tre fasi possono superare int32_t, quindi si usa int64_t. */
static int OL_Polar(int64_t re, int64_t im, int *angle)
    {
    const int64_t x = (re < 0) ? -re : re;
    const int64_t y = (im < 0) ? -im : im;
    int low = 0;
    int high = 900;
    while ((high - low) > 1)
        {
        const int mid = (low + high) / 2;
        if (y * cos_lut_q15[mid] > x * cos_lut_q15[900 - mid]) low = mid;
        else high = mid;
        }
    const int64_t dlow = y * cos_lut_q15[low] - x * cos_lut_q15[900 - low];
    const int64_t dhigh = x * cos_lut_q15[900 - high] - y * cos_lut_q15[high];
    const int k = (dlow <= dhigh) ? low : high;
    int phase10 = (re < 0) ? 1800 - k : k;
    *angle = (im < 0) ? -phase10 : phase10;

    /* Ampiezza di picco = 2/N per il modulo della proiezione.
     * Entrambe le proiezioni usano la LUT con picco 32767. */
    const int64_t dot = x * cos_lut_q15[k] + y * cos_lut_q15[900 - k];
    const int64_t scale = (int64_t)M3_WINDOW * 32767 * 32767;
    return (int)((dot * 512 + scale / 2) / scale);
    }

static void OL_PrintDelta(const char *label, int a, int b, int amp_a, int amp_b)
    {
    /* Soglia solo di visualizzazione, mai usata da Entry_Decide. */
    if ((amp_a < OL_PHASE_MIN_RAW) || (amp_b < OL_PHASE_MIN_RAW))
        {
        PRINTF(" %s=NA", label);
        return;
        }
    int diff = a - b;
    if (diff > 1800) diff -= 3600;
    if (diff <= -1800) diff += 3600;
    const int mag = (diff < 0) ? -diff : diff;
    PRINTF(" %s=%s%d.%d", label, (diff < 0) ? "-" : "", mag / 10, mag % 10);
    }

static void OL_FundamentalReport(void)
    {
    int u10, v10, w10, unused;
    const int u = OL_Polar(ol_u1.re, ol_u1.im, &u10);
    const int v = OL_Polar(ol_v1.re, ol_v1.im, &v10);
    const int w = OL_Polar(ol_w1.re, ol_w1.im, &w10);
    const int sum = OL_Polar((int64_t)ol_u1.re + ol_v1.re + ol_w1.re,
                             (int64_t)ol_u1.im + ol_v1.im + ol_w1.im, &unused);
    PRINTF("I1pk_raw U=%d V=%d W=%d Sum=%d\r\n", u, v, w, sum);
    PRINTF("Phase_deg");
    OL_PrintDelta("V-U", v10, u10, v, u);
    OL_PrintDelta("W-U", w10, u10, w, u);
    OL_PrintDelta("W-V", w10, v10, w, v);
    PRINTF("\r\n");
    }

static inline bool Nominal40(void)
    {
    if (phase_step != M3_STEP_40HZ) return false;
    if (amplitude_q15 == 1513) return true;
    return !live && ((amplitude_q15 == 1891) || (amplitude_q15 == 1892));
    }

/* x 3 e x 5, dopo il controllo istantaneo di tutte le fasi. Il prodotto
 * di due conteggi con modulo < 6000 entra in int32_t. Accumulo a 64 bit. */
static inline void Listen_Check(int32_t u, int32_t v, int32_t w)
    {
    if (live_frames < LISTEN_SETTLE) return;
    listen_sq_u += (uint32_t)(u * u);
    listen_sq_v += (uint32_t)(v * v);
    listen_sq_w += (uint32_t)(w * w);
    if (++listen_count < LISTEN_BLOCK) return;
    if ((listen_sq_u >= LISTEN_SQ_LIMIT) || (listen_sq_v >= LISTEN_SQ_LIMIT) || (listen_sq_w >= LISTEN_SQ_LIMIT))
        {
        Trip_Stop(TRIP_LISTEN_RMS, u, v, w);
        return;
        }
    listen_count = 0U;
    listen_sq_u = 0U;
    listen_sq_v = 0U;
    listen_sq_w = 0U;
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

#if BL_PEAK_TRACE
/* Due tracce indipendenti, una sola storia circolare. Il percorso di
 * misura segue i controlli ADC. Non si azzerano gli array in sezione critica:
 * la storia si riempie prima di OL e si stampano solo finestre complete. */
typedef struct
    {
    int16_t u, v, w;
    uint16_t lut;
    } TraceSample_t;

typedef struct
    {
    uint32_t peak, frame, n, after;
    uint32_t sum_abs, over_n, over_abs;
    TraceSample_t sample[7];
    } PeakTrace_t;

static volatile PeakTrace_t trace_ol, trace_avg;
static volatile TraceSample_t trace_history[4];

static inline void Trace_Reset(volatile PeakTrace_t *t)
    {
    t->peak = 0U;
    t->frame = 0U;
    t->n = 0U;
    t->after = 0U;
    t->sum_abs = 0U;
    t->over_n = 0U;
    t->over_abs = 0U;
    }

static inline void Trace_Follow(volatile PeakTrace_t *t, TraceSample_t point)
    {
    const uint32_t k = t->after;
    if ((t->n != 0U) && (k < 3U))
        {
        t->sample[4U + k] = point;
        t->after = k + 1U;
        }
    }

static inline void Trace_Window(volatile PeakTrace_t *t, uint32_t frame, TraceSample_t point, uint32_t peak)
    {
    const int32_t sum = (int32_t)point.u + point.v + point.w;
    const uint32_t mag = (uint32_t)(sum < 0 ? -sum : sum);
    /* 2000 * 3 * 5999 < 2^32. Uno stesso periodo conta una sola volta. */
    t->sum_abs += mag;
    if (peak >= LIVE_ENTRY_MAX)
        {
        ++t->over_n;
        t->over_abs += mag;
        }
    if ((t->n == 0U) || (peak > t->peak))
        {
        t->peak = peak;
        t->frame = frame;
        t->sample[0] = trace_history[(frame - 3U) & 3U];
        t->sample[1] = trace_history[(frame - 2U) & 3U];
        t->sample[2] = trace_history[(frame - 1U) & 3U];
        t->sample[3] = point;
        t->after = 0U;
        }
    else Trace_Follow(t, point);
    ++t->n;
    }

static inline void Trace_Capture(int32_t u, int32_t v, int32_t w)
    {
    const uint32_t n = live_frames;
    const uint32_t start = LIVE_CHECK - M3_WINDOW;
    if ((n < start - 3U) || (n >= LIVE_CHECK + M3_WINDOW + 3U)) return;
    const TraceSample_t point = {(int16_t)u, (int16_t)v, (int16_t)w, (uint16_t)m2_ref_index};
    if (n < LIVE_CHECK)
        {
        if ((n >= start) && (run_stage == RUN_OPEN)) Trace_Window(&trace_ol, n, point, Peak3(u, v, w));
        }
    else
        {
        if (n < LIVE_CHECK + 3U) Trace_Follow(&trace_ol, point);
        if ((run_stage == RUN_M3) && (m3_state == TEST_AVG)) Trace_Window(&trace_avg, n, point, Peak3(u, v, w));
        else if (n >= LIVE_CHECK + M3_WINDOW) Trace_Follow(&trace_avg, point);
        }
    trace_history[n & 3U] = point;
    }

static void Trace_Print(const char *label, const volatile PeakTrace_t *t)
    {
    const uint32_t count = t->n;
    if ((count != M3_WINDOW) || (t->after != 3U)) return;
    const uint32_t over = t->over_n;
    const int mean = (int)((t->sum_abs + count / 2U) / count);
    const int mean_over = over ? (int)((t->over_abs + over / 2U) / over) : -1;
    PRINTF("Trace=%s Frame=%d Peak=%d MeanAbsSum=%d OverN=%d OverMeanAbsSum=%d\r\n", label, (int)t->frame, (int)t->peak, mean, (int)over, mean_over);
    PRINTF("k,U,V,W,Sum,Lut\r\n");
    for (int j = 0; j < 7; ++j)
        {
        const TraceSample_t point = t->sample[j];
        const int sum = (int)point.u + point.v + point.w;
        PRINTF("%d,%d,%d,%d,%d,%d\r\n", j - 3, (int)point.u, (int)point.v, (int)point.w, sum, (int)point.lut);
        }
    }

#endif /* BL_PEAK_TRACE */

static void Output_Status(bool acknowledge);

static void Output_Command(float value)
    {
    if (value == -1.0f) Trip_Stop(TRIP_MANUAL, current_u_raw, current_v_raw, current_w_raw);
    else if (value == 1.0f)
        {
        const uint32_t key = DisableGlobalIRQ();
        const bool active = !trip && (run_kind == LISTEN_KIND) && (live || enable_request);
        if (active) listen_stop = 1U;
        EnableGlobalIRQ(key);
        if (active) PRINTF("\r\nx 5 stop requested.\r\n");
        else PRINTF("\r\nx 1 stops x 5 only. x -1 to trip.\r\n");
        return;
        }
    else if ((value == 2.0f) || (value == 3.0f) || (value == 4.0f) || (value == 5.0f) || (value == 6.0f) || (value == 7.0f))
        {
        const uint32_t step = (value == 7.0f) ? STEP_IQ : ((value == 6.0f) ? STEP_ID : STEP_NONE);
        const uint32_t kind = step ? 3U : (uint32_t)value;
        uint32_t key = DisableGlobalIRQ();
        bool allow = !trip && !live && !enable_request && !foc_mode && Live_Settings() && (valid_frames >= 1000U);
        if ((kind == 3U) && !Live_Ready()) allow = false;
        if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS) allow = false;
        if (allow)
            {
            run_permit = 0U;
            run_qualified = 0U;
            run_step = step;
            run_kind = kind;
            if ((kind == LISTEN_KIND) || (kind == 3U))
                {
                listen_stop = 0U;
                listen_count = 0U;
                listen_sq_u = 0U;
                listen_sq_v = 0U;
                listen_sq_w = 0U;
                }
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
            ol_u1 = (OL_Phasor_t){0, 0};
            ol_v1 = (OL_Phasor_t){0, 0};
            ol_w1 = (OL_Phasor_t){0, 0};
            Entry_Reset(&entry_ol);
            Entry_Reset(&entry_avg);
#if BL_PEAK_TRACE
            if (kind == 4U)
                {
                Trace_Reset(&trace_ol);
                Trace_Reset(&trace_avg);
                }
#endif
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
        if (allow && (kind == LISTEN_KIND)) PRINTF("\r\nx 5 REAL PWM, OL 40 Hz 0.08, 10 s max. x 1 stop, x -1 trip.\r\n");
        else if (allow && (kind == 4U)) PRINTF("\r\nx 4 REAL PWM, OL 0.08 to 0.075. PI comparison only. Read x 0 after 1.2 s. x -1 to trip.\r\n");
        else if (allow && (step == STEP_IQ)) PRINTF("\r\nx 7 REAL PWM, gated PI 1 s. Iq step -%d raw at 300..600 ms, Id fixed. x -1 to trip. Read x 0 after 2 s.\r\n", M3_STEP_RAW);
        else if (allow && (step == STEP_ID)) PRINTF("\r\nx 6 REAL PWM, gated PI 1 s. Id step -%d raw at 300..600 ms, Iq fixed. x -1 to trip. Read x 0 after 2 s.\r\n", M3_STEP_RAW);
        else if (allow && (kind == 3U)) PRINTF("\r\nx 3 REAL PWM 0.08 to 0.075, gated PI 20 ms blend + 980 ms full. x -1 to trip. Read x 0 after 2 s.\r\n");
        else if (allow) PRINTF("\r\nx 2 REAL PWM 0.08 to 0.075, OL 1 s. x -1 to trip. Read x 0 after 1.2 s.\r\n");
        else PRINTF("\r\nRefused. Check x 0, f 40, a 0.08, d 524, idle for 50 ms. x 3, x 6 or x 7 requires Ready=1.\r\n");
        return;
        }
    else if (value != 0.0f) PRINTF("\r\nx 0 status/ack, x 2 OL, x 3 OL+PI, x 6 OL+PI Id step, x 7 OL+PI Iq step, x 4 OL+virtual PI, x 5 listen 10 s, x 1 stop listen, x -1 latch off.\r\n");
    Output_Status(value == 0.0f);
    }

static void M3_ReportBlend(void)
    {
    const uint32_t n = m3_sent;
    const uint32_t ramp = (n < M3_BLEND_FRAMES) ? n : M3_BLEND_FRAMES;
    PRINTF("Ramp=%d Full=%d\r\n", (int)ramp, (int)(n - ramp));
    }

/* Lettura solo a confronto fermo, fuori dalle ISR. */
static void Shadow_Report(void)
    {
    if (!m3_report || !m3_shadow || (foc_mode == 3U)) return;
    const uint32_t n = m3_sent;
    M3_ReportBlend();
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

/* Solo main, dopo la prova. Le somme sono calcolate su tutti i campioni
 * validi, anche quando il blocco finale e' parziale. */
/* Solo main, dopo fine prova. Prima del fronte, quattro periodi
 * elettrici forniscono la media per ogni fase. La sottrazione riduce
 * la componente periodica senza modificare la retroazione del PI. */
static void Step_Edge(uint32_t row, int direction, uint32_t last)
    {
    const volatile StepBin_t *pre = step_bins[row];
    const volatile StepBin_t *post = step_bins[row + 1U];
    const int cycles = (int)(STEP_BINS / STEP_PERIOD);
    const int scale = 2 * cycles * (int)STEP_BIN;
    int32_t old_d = 0;
    int32_t old_q = 0;
    const bool q_step = (run_step == STEP_IQ);
    int peak_response = 0;
    int peak_cross = 0;
    int t90 = 0;
    bool above = false;
    for (uint32_t i = 0U; i < STEP_BINS; ++i)
        {
        int32_t d = post[i].d * cycles;
        int32_t q = post[i].q * cycles;
        for (uint32_t j = i % STEP_PERIOD; j < STEP_BINS; j += STEP_PERIOD)
            {
            d -= pre[j].d;
            q -= pre[j].q;
            }
        if (i != 0U)
            {
            const int move_d = d + old_d;
            const int move_q = q + old_q;
            const int response = direction * (q_step ? move_q : move_d);
            const int other = q_step ? move_d : move_q;
            const int cross = (other < 0) ? -other : other;
            if (response > peak_response) peak_response = response;
            if (cross > peak_cross) peak_cross = cross;
            const bool hit = (response >= (M3_STEP_RAW * 9 * scale / 10));
            if (hit && above && !t90) t90 = (int)i * 2500;
            above = hit;
            }
        old_d = d;
        old_q = q;
        }
    const int excess = End_Mean(peak_response, scale) - M3_STEP_RAW;
    const CurrentRefs_t ref = Step_References(last * M3_WINDOW);
    const int err_d = ref.d - End_Mean(track_blocks[last].d, (int)M3_WINDOW);
    const int err_q = ref.q - End_Mean(track_blocks[last].q, (int)M3_WINDOW);
    PRINTF("Edge=%s ", (direction < 0) ? "DOWN" : "UP");
    if (t90) PRINTF("T90_us=%d ", t90);
    else PRINTF("T90_us=NA ");
    PRINTF("Over_raw=%d %s=%d ErrD=%d ErrQ=%d\r\n",
           (excess > 0) ? excess : 0, q_step ? "Dpk_raw" : "Qpk_raw",
           End_Mean(peak_cross, scale), err_d, err_q);
    }

static void Track_Report(void)
    {
    const uint32_t total = real_samples;
    if (!total || (total > M3_LONG_FRAMES) || live || enable_request || foc_mode) return;
    int32_t d = 0, q = 0, ad = 0, aq = 0;
    int32_t ref_d_sum = 0;
    int32_t ref_q_sum = 0;
    const bool step = m3_live && (run_step != STEP_NONE);
    const bool q_step = step && (run_step == STEP_IQ);
    if (q_step) PRINTF("Step Iq_base=%d Delta=%d Id_ref=%d Start_ms=300 End_ms=600\r\n",
                       (int)m3_iq_ref, (int)step_delta, (int)m3_id_ref);
    else if (step) PRINTF("Step Id_base=%d Delta=%d Iq_ref=%d Start_ms=300 End_ms=600\r\n",
                          (int)m3_id_ref, (int)step_delta, (int)m3_iq_ref);
    for (uint32_t i = 0U; i * M3_WINDOW < total; ++i)
        {
        const volatile TrackBlock_t *b = &track_blocks[i];
        const uint32_t left = total - i * M3_WINDOW;
        const int n = (int)((left < M3_WINDOW) ? left : M3_WINDOW);
        const CurrentRefs_t ref = Step_References(i * M3_WINDOW);
        ref_d_sum += ref.d * n;
        ref_q_sum += ref.q * n;
        d += b->d;
        q += b->q;
        ad += b->abs_d;
        aq += b->abs_q;
        PRINTF("Win=%d Start_ms=%d N=%d Id_avg=%d Iq_avg=%d MAE_d=%d MAE_q=%d Sat=%d",
               (int)i + 1, (int)i * 100, n, End_Mean(b->d, n), End_Mean(b->q, n),
               End_Mean(b->abs_d, n), End_Mean(b->abs_q, n), (int)b->sat);
        if (q_step) PRINTF(" Iq_ref=%d", (int)ref.q);
        else if (step) PRINTF(" Id_ref=%d", (int)ref.d);
        PRINTF("\r\n");
        }
    PRINTF("Track N=%d Id_ref=%d Id_avg=%d MAE_d=%d Iq_ref=%d Iq_avg=%d MAE_q=%d\r\n",
           (int)total, End_Mean(ref_d_sum, (int)total), End_Mean(d, (int)total), End_Mean(ad, (int)total),
           End_Mean(ref_q_sum, (int)total), End_Mean(q, (int)total), End_Mean(aq, (int)total));
    if (!step) return;
    if (!step_delta) PRINTF("Step=SKIP %s too small\r\n", q_step ? "Iq_base" : "Id_base");
    else if ((total != M3_LONG_FRAMES) || (m3_sent != total) ||
             (m3_reason != END_NORMAL) || (m3_returned != M3_RETURN) ||
             (run_stage != RUN_DONE) || timing_code || trip)
        PRINTF("Step=INCOMPLETE\r\n");
    else
        {
        Step_Edge(0U, -1, 5U);
        Step_Edge(2U, 1, 9U);
        }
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
    const int command_id = ((kind == 3) && run_step) ? (int)run_step : kind;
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
    if (kind != (int)LISTEN_KIND) PRINTF("EndPeak=%d EndN=%d PeakFrame=%d\r\n", end_peak, end_count, peak_frame);
    /* Il main avvia ogni nuova prova. Finche' e' qui, a uscite ferme
     * i totali sono immutabili, senza sospendere le ISR per le radici. */
    if (frozen && (end_count > 0))
        {
        PRINTF("EndRmsU=%d EndRmsV=%d EndRmsW=%d\r\n", End_Rms(ol_sq_u, (uint32_t)end_count), End_Rms(ol_sq_v, (uint32_t)end_count), End_Rms(ol_sq_w, (uint32_t)end_count));
        PRINTF("OverU=%d OverV=%d OverW=%d OverLimit=%d\r\n", (int)ol_over_u, (int)ol_over_v, (int)ol_over_w, (int)LIVE_ENTRY_MAX);
        PRINTF("MaxSeqU=%d MaxSeqV=%d MaxSeqW=%d\r\n", (int)ol_max_seq_u, (int)ol_max_seq_v, (int)ol_max_seq_w);
        PRINTF("EndMaxU=%d EndMaxV=%d EndMaxW=%d IdAvg=%d IqAvg=%d\r\n", (int)ol_max_u, (int)ol_max_v, (int)ol_max_w, End_Mean(ol_sum_d, end_count), End_Mean(ol_sum_q, end_count));
        }
    PRINTF("Run=%d Stage=%d Frames=%d MaxU=%d MaxV=%d MaxW=%d Signs=%d AvgSigns=%d Ready=%d\r\n", command_id, stage, frames, pu, pv, pw, signs, avg, ready);
    PRINTF("Timing=%d At=%d Frame=%d ADC=%d\r\n", code, at, expected, received);
    if (frozen && (kind != 0) && (kind != (int)LISTEN_KIND))
        {
        if (masked && !code && (end_count == (int)M3_WINDOW)) OL_FundamentalReport();
        else PRINTF("Phase_deg NA N=%d Timing=%d Mask=%d\r\n", end_count, code, masked);
        Entry_Print("OL", &entry_ol);
        if ((kind == 3) || (kind == 4)) Entry_Print("AVG", &entry_avg);
        }
    if (frozen && (kind == 3) && m3_report && m3_live && !m3_shadow && (foc_mode != 3U))
        {
        M3_ReportBlend();
        PRINTF("PIreal N=%d Changed=%d Return=%d Status=%d Sat=%d First_Q15=%d Duty_max_Q15=%d PIpeak_raw=%d\r\n",
               (int)m3_sent, (int)real_changed, (int)m3_returned, (int)m3_reason, (int)m3_sat, (int)m3_first, (int)m3_peak, (int)m3_active_peak);
        Track_Report();
        }
    if (frozen && (kind == 4)) Shadow_Report();
#if BL_PEAK_TRACE
    if (frozen && masked && !fault && (kind == 4) && (stage == RUN_DONE))
        {
        Trace_Print("OL", &trace_ol);
        Trace_Print("AVG", &trace_avg);
        }
#endif
    if (fault)
        {
        PRINTF("Cleared=%d FaultNow=%d QuietN=%d ResetRequired=%d\r\n", (int)cleared, (int)trip, quiet, hard);
        if (cleared && !trip) PRINTF("PWM masked. Wait 50 ms before x 2, x 4 or x 5. New x 2 required for x 3, x 6 or x 7.\r\n");
        }
    }

/* Chiamata solo dalla ISR PWM o dal main con interrupt sospesi. */
static inline void M3_Begin(bool shadow)
    {
    m3_sim = false;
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
    step_delta = 0;
    m3_id_ref = 0;
    m3_iq_ref = 0;
    m3_sum_d = 0;
    m3_sum_q = 0;
    real_samples = 0U;
    real_changed = 0U;
    track_slot = 0U;
    m3_pi_frames = (live && !shadow) ? M3_LONG_FRAMES : M3_WINDOW;
    m3_live = live;
    m3_report = true;
    m2_report = false;
    m3_state = TEST_WAIT;
    foc_mode = 3U;
    }

static void M3_StartDry(bool simulate, bool long_test)
    {
    uint32_t key = DisableGlobalIRQ();
    if ((((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS) || trip || live || enable_request || foc_mode || !adc_cal_valid || (valid_frames < 10U) || !Nominal40() || inductance_active || inductance_request)
        {
        EnableGlobalIRQ(key);
        PRINTF("\r\nDry test refused. Check x 0, f 40, a 0.08 or 0.10.\r\n");
        return;
        }
    run_permit = 0U;
    M3_Begin(false);
    if (long_test && !simulate) m3_pi_frames = M3_LONG_FRAMES;
    if (simulate)
        {
        Entry_Reset(&entry_sim);
        m3_sim = true;
        }
    EnableGlobalIRQ(key);
    if (simulate) PRINTF("\r\nm 4 DRY. SIM data only. Expected %s. PWM masked.\r\n",
                         BL_ALLOW_ISOLATED_PEAKS ? "OK" : "PEAK");
    if (long_test && !simulate)
        {
        PRINTF("\r\nm 5 DRY. PWM masked. AVG 100 ms + PI 1 s + return 3.2 ms. Read m 0 after 1.3 s.\r\n");
        return;
        }
    PRINTF("\r\nM3 Live=%d. AVG 100 ms + PI 100 ms + return 3.2 ms. Read m 0 after 0.3 s.\r\n", (int)m3_live);
    }

static void M3_StartMode(bool simulate)
    {
    M3_StartDry(simulate, false);
    }

static void M3_Start(void)
    {
    M3_StartMode(false);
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
    M3_ReportBlend();
    PRINTF("\r\nM3 Live=%d State=%d Status=%d Fault=%d AVG=%d N=%d Return=%d\r\n", (int)m3_live, (int)m3_state, (int)m3_reason, (int)trip, (int)m3_count, (int)m3_sent, (int)m3_returned);
    PRINTF("Obs=%d\r\n", (int)m3_observed);
    PRINTF("Id_ref=%d Iq_ref=%d Ipeak_raw=%d PIpeak_raw=%d First_Q15=%d Duty_max_Q15=%d Sat=%d\r\n", (int)m3_id_ref, (int)m3_iq_ref, (int)m3_current_peak, (int)m3_active_peak, (int)m3_first, (int)m3_peak, (int)m3_sat);
    Timing_Report();
    if (m3_sim) Sim_Report();
    if (!m3_live && (m3_pi_frames == M3_LONG_FRAMES)) Track_Report();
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

/* Arrotondamento simmetrico al Q15 piu' vicino anche per delta < 0. */
static inline int32_t M3_WeightedDelta(int32_t delta, uint32_t sent)
    {
    const int32_t scaled = delta * (int32_t)sent;
    const int32_t half = (int32_t)M3_BLEND_FRAMES / 2;
    return (scaled + ((scaled < 0) ? -half : half)) / (int32_t)M3_BLEND_FRAMES;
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
            if (m3_live && !m3_shadow && (run_step != STEP_NONE))
                {
                const int32_t base = (run_step == STEP_IQ) ? m3_iq_ref : m3_id_ref;
                if (base > M3_STEP_RAW) step_delta = -M3_STEP_RAW;
                }
            }
        return;
        }
    if (m3_state != TEST_PI) return;
    const uint32_t sent = m3_sent;
    const CurrentRefs_t ref = Step_References(sent);
    const int32_t ed = ref.d - id;
    const int32_t eq = ref.q - iq;
    bool first = (sent == 0U);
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
    /* Solo x 3 e m 5. Inizializzazione al primo campione di ciascun
     * blocco. Nessuna divisione, stampa o copia dell'intero buffer in ISR. */
    if (m3_pi_frames == M3_LONG_FRAMES)
        {
        const uint32_t slot = track_slot;
        const uint32_t n = real_samples;
        if ((slot >= M3_TRACK_BLOCKS) || (n != sent))
            {
            Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
            return;
            }
        volatile TrackBlock_t *b = &track_blocks[slot];
        const uint32_t start = slot * M3_WINDOW;
        if (n == start)
            {
            b->d = id;
            b->q = iq;
            b->abs_d = (int32_t)Shadow_Abs(ed);
            b->abs_q = (int32_t)Shadow_Abs(eq);
            b->sat = (m3_streak != 0U);
            }
        else
            {
            b->d += id;
            b->q += iq;
            b->abs_d += (int32_t)Shadow_Abs(ed);
            b->abs_q += (int32_t)Shadow_Abs(eq);
            if (m3_streak) ++b->sat;
            }
        if (step_delta) Step_Sample(slot, n == start, id, iq);
        if (n + 1U == start + M3_WINDOW) track_slot = slot + 1U;
        real_samples = n + 1U;
        }
    /* m3_sent e' il numero di comandi PI gia' selezionati dal PWM.
     * Ponderare solo lo scostamento dal centro, dopo l'anti-windup.
     * La richiesta integrale e la protezione per saturazione restano
     * quelle del PI completo. Il rientro parte dalla correzione pesata.
     * |delta| <= 160, quindi entrambi i prodotti entrano in int32_t. */
    if (sent < M3_BLEND_FRAMES)
        {
        vd = m3_vd0 + M3_WeightedDelta(vd - m3_vd0, sent);
        vq = m3_vq0 + M3_WeightedDelta(vq - m3_vq0, sent);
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
            const bool avg_ok = live && Entry_Decide(&entry_avg, m3_count, avg_signs, m3_current_peak);
            if (m3_shadow)
                {
                shadow_avg_peak = m3_current_peak;
                shadow_avg_ok = avg_ok ? 1U : 0U;
                }
            if (live && ((avg_signs != 63U) || (entry_avg.n != M3_WINDOW) || (!m3_shadow && (!run_qualified || !avg_ok))))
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
        else if (m3_live && ((vd != m3_vd0) || (vq != m3_vq0))) ++real_changed;
        ++m3_sent;
        if (m3_streak >= M3_SAT_MAX)
            {
            m3_reason = END_SATURATION;
            m3_state = TEST_RETURN;
            }
        else if (m3_sent >= m3_pi_frames) m3_state = TEST_RETURN;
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
    if (trip || !enable_request || foc_mode || !Live_Settings() || (run_stage != RUN_PRIME) || (valid_frames < 1000U) || ((run_kind != 2U) && (run_kind != 3U) && (run_kind != 4U) && (run_kind != LISTEN_KIND)))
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
    run_stage = (run_kind == LISTEN_KIND) ? RUN_LISTEN : RUN_OPEN;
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
    /* La richiesta di arresto vale anche durante la precarica mascherata. */
    if ((run_kind == LISTEN_KIND) && listen_stop)
        {
        enable_request = 0U;
        Live_End();
        return;
        }
    if (enable_request)
        {
        if (run_prime != 0U) --run_prime;
        else Live_Begin();
        return;
        }
    /* Durata separata. Il timeout breve degli altri comandi resta invariato. */
    if (run_kind == LISTEN_KIND)
        {
        if ((run_stage != RUN_LISTEN) || foc_mode || !live)
            {
            Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
            return;
            }
        if (++live_frames >= LISTEN_FRAMES) Live_End();
        return;
        }
    const uint32_t timeout = (run_kind == 3U) ? LIVE_X3_TIMEOUT : LIVE_MAX_FRAMES;
    if (++live_frames >= timeout)
        {
        Trip_Stop(TRIP_TIMEOUT, current_u_raw, current_v_raw, current_w_raw);
        return;
        }
    if (run_stage == RUN_OPEN)
        {
        const uint32_t end = (run_kind == 2U) ? LIVE_OL_END : LIVE_CHECK;
        if (live_frames < end) return;
        run_qualified = Entry_Decide(&entry_ol, ol_end_count, run_signs, ol_end_peak) ? 1U : 0U;
        if (run_kind == 2U) Live_End();
        else if (foc_mode || (ol_end_count != M3_WINDOW) || (entry_ol.n != M3_WINDOW) || (run_signs != 63U)) Trip_Stop(TRIP_SIGNAL, current_u_raw, current_v_raw, current_w_raw);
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
            const uint32_t expected = (run_kind == 3U) ? M3_LONG_FRAMES : M3_WINDOW;
            if ((m3_reason == END_NORMAL) &&
                ((m3_count != M3_WINDOW) || (m3_sent != expected) ||
                 (m3_returned != M3_RETURN) || (m3_observed != M3_WINDOW + expected + M3_RETURN) ||
                 ((run_kind == 3U) && ((real_samples != expected) || (track_slot != M3_TRACK_BLOCKS)))))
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
    else if (live && (run_kind != LISTEN_KIND) && (live_frames >= LIVE_DROP_START))
        {
        /* Solo il vettore nominale. La richiesta seriale rimane a 0.08. */
        const uint32_t elapsed = live_frames - LIVE_DROP_START;
        vd_ref = LIVE_HOLD_Q15;
        if (elapsed < LIVE_DROP_LEN)
            {
            vd_ref = LIVE_TARGET_Q15 - (int32_t)(((LIVE_TARGET_Q15 - LIVE_HOLD_Q15) * elapsed) / LIVE_DROP_LEN);
            }
        }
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
        else if (live && ((run_kind == LISTEN_KIND) || (run_kind == 3U))) Listen_Check(raw_u, raw_v, raw_w);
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

#if BL_PEAK_TRACE
    if (live && (run_kind == 4U)) Trace_Capture(raw_u, raw_v, raw_w);
#endif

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
        if (live && (run_stage == RUN_M3) && (m3_state == TEST_AVG)) Entry_Sample(&entry_avg, raw_u, raw_v, raw_w, live_frames);
        else if (!live && m3_sim && (m3_state == TEST_AVG)) Sim_Sample(m3_count);
        M3_Sample(id, iq);
        }
    /* In OL reale il PWM usa il vettore nominale. M3_PrepareVoltage
     * ricalcola il centro e M3_Sample precarica entrambi gli integratori
     * al primo campione PI. Nessun dato di tracking OL serve a M3. */
    else if (!live || (foc_mode != 0U))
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
    PRINTF("\r\nM3-L26. x 2/3/4 OL 0.08 to 0.075. x 3 gated real PI 20 ms blend + 980 ms full.\r\n");
#if BL_ALLOW_ISOLATED_PEAKS
    PRINTF("Entry < %d. Up to %d isolated peaks >= %d per window. Neighbors < %d.\r\n",
           (int)ENTRY_ISOLATED_EXCL, (int)ENTRY_ISOLATED_MAX, (int)ENTRY_PEAK_EXCL, (int)LIVE_ENTRY_MAX);
#else
    PRINTF("Entry L22 < %d.\r\n", (int)ENTRY_PEAK_EXCL);
#endif
    PRINTF("LoadPct<=100. SeqLimit=5. OL RMS<2000. PWM masked at boot. x 0 status/ack. m 3 DRY. m 4 DRY PeakTest. m 5 DRY PI 1 s. x 2, x 3, x 4, x 5, x 6, x 7 ENABLE OUTPUTS. x 6 = x 3 with Id step. x 7 = x 3 with Iq step. x 5 listen 10 s, x 1 stop listen. x 4 = virtual PI only on REAL open-loop PWM. x -1 software stop.\r\n");
    Output_Status(false);
    amplitude_q15 = (int32_t)roundf(amplitude_max * amplitude_normalized * 32768.0f);

    char command;
    float value;

    while (1U)
        {
        PRINTF("\r\nCommand: [f %d] [a %.2f] [i %d] [d %d] [l 0] [p 0] [r 0] [m 0/1/2/3/4/5] [x 0/-1/1/2/3/4/5/6/7] [t 0/1]",  frequency, amplitude_normalized, inductance_amplitude_q15, deadtime_q15);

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
            if ((command == 'm') && (value == 5.0f))
                {
                M3_StartDry(false, true);
                continue;
                }
            if ((command == 'm') && (value == 4.0f))
                {
                M3_StartMode(true);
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
