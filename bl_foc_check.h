#ifndef BL_FOC_CHECK_H
#define BL_FOC_CHECK_H

#include <stdint.h>

/*
 * FRDM-MCXA153 - Prova in anello aperto, solo diagnostica.
 *
 * Includere subito dopo bl_pi_tracking.h in bl_driver_main.c.
 * Lasciare PI_TrackOpenLoop attiva, prima dei PI.
 * Dopo Voltage_Limit(&vd, &vq) nella ISR ADC aggiungere la chiamata
 *     FOC_CheckUpdate(vd, vq, cos_theta, sin_theta);
 * Usare seno e coseno della Park delle correnti, dello stesso campione.
 * Nel main, dentro switch (command), aggiungere
 *     case 'm':
 *         FOC_ModeCommand(value);
 *         break;
 *
 * m 1 azzera le statistiche e acquisisce 2000 campioni validi.
 * m 0 termina la misura e stampa le statistiche, anche se parziali.
 * Gli aggiornamenti si fermano automaticamente al campione 2000.
 * Gestione per main e ISR ADC sullo stesso core, senza stampe in ISR.
 *
 * Il confronto riguarda i duty software Q15 del periodo corrente,
 * prima della conversione in tick e prima del dead time hardware.
 * Non verifica l'angolo assoluto, il ritardo fino al prossimo reload
 * o la stabilita' in anello chiuso. Non scrive PWM, PI o riferimenti.
 */

#define FOC_CHECK_SAMPLES 2000U

static volatile uint32_t foc_mode = 0U;
static volatile uint32_t foc_samples = 0U;
static volatile uint32_t foc_pi_mismatch = 0U;
static volatile uint32_t foc_max_duty_error = 0U;

static inline uint32_t FOC_DutyDiff(int32_t duty, int32_t reference)
    {
    if (duty < 0) duty = 0;
    if (duty > 32768) duty = 32768;
    return (uint32_t)((duty >= reference) ? (duty - reference) : (reference - duty));
    }

static inline void FOC_CheckUpdate(int32_t vd, int32_t vq, int32_t cos_theta, int32_t sin_theta)
    {
    if (foc_mode != 1U) return;

    const int32_t u = duty_u_applied_q15;
    const int32_t v = duty_v_applied_q15;
    const int32_t w = duty_w_applied_q15;

    if ((vd != pi_track_vd_q15) || (vq != pi_track_vq_q15)) foc_pi_mismatch++;

    /* Park inversa con la fase usata dalla Park diretta. */
    const int32_t alpha = (int32_t)(((int64_t)vd * cos_theta - (int64_t)vq * sin_theta) >> 15);
    const int32_t beta = (int32_t)(((int64_t)vd * sin_theta + (int64_t)vq * cos_theta) >> 15);

    /* Stesse operazioni e stessi arrotondamenti della ISR PWM. */
    const int32_t a = -(alpha >> 1);
    const int32_t b = (28378 * beta) >> 15;
    const int32_t vu = alpha;
    const int32_t vv = a + b;
    const int32_t vw = a - b;
    int32_t vmax = vu;
    int32_t vmin = vu;

    if (vv > vmax) vmax = vv;
    if (vw > vmax) vmax = vw;
    if (vv < vmin) vmin = vv;
    if (vw < vmin) vmin = vw;

    const int32_t center = 16384 - ((vmax + vmin) >> 1);
    const uint32_t eu = FOC_DutyDiff(center + vu, u);
    const uint32_t ev = FOC_DutyDiff(center + vv, v);
    const uint32_t ew = FOC_DutyDiff(center + vw, w);
    uint32_t peak = foc_max_duty_error;

    if (eu > peak) peak = eu;
    if (ev > peak) peak = ev;
    if (ew > peak) peak = ew;

    foc_max_duty_error = peak;
    foc_samples++;
    if (foc_samples >= FOC_CHECK_SAMPLES) foc_mode = 0U;
    }

static inline void FOC_ModeCommand(float value)
    {
    if (value == 1.0f)
        {
        foc_mode = 0U;
        foc_samples = 0U;
        foc_pi_mismatch = 0U;
        foc_max_duty_error = 0U;
        foc_mode = 1U;
        PRINTF("\r\nFOC check started. Read with m 0. PWM open loop.\r\n");
        }
    else if (value == 0.0f)
        {
        foc_mode = 0U;
        PRINTF("\r\nN=%d PI_mismatch=%d Duty_max_Q15=%d\r\n", (int)foc_samples, (int)foc_pi_mismatch, (int)foc_max_duty_error);
        }
    else
        {
        PRINTF("\r\nUse m 1 to start or m 0 to stop and read.\r\n");
        }
    }

#endif
