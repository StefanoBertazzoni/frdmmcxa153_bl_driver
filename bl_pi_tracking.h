#ifndef BL_PI_TRACKING_H
#define BL_PI_TRACKING_H

#include <stdint.h>

/*
 * Solo per la prova in anello aperto. Il PWM deve continuare a usare
 * amplitude_q15 e la fase imposta, senza leggere le uscite dei PI.
 *
 * Includere subito prima di ADC0_IRQHandler, dopo la definizione
 * di PI_Fixed_t e delle variabili del driver.
 * Chiamare dopo error_d/error_q e subito prima dei due PI_Fixed_Update:
 *
 *     PI_TrackOpenLoop(error_d, error_q, cos_theta, sin_theta);
 *
 * Usa la stessa Park del campione ADC e i duty assegnati al ciclo attivo.
 * Richiede una terna coerente di duty, aggiornata prima del campione.
 * Non usare le tensioni corrette per il dead time dell'osservatore.
 * Il PI esistente accumula ki_ts * errore PRIMA di calcolare l'uscita.
 * Se cambia questa convenzione, va cambiato anche il precarico.
 *
 * In assenza di saturazione, al termine dell'ISR vd_pi_q15 e vq_pi_q15
 * devono coincidere con pi_track_vd_q15 e pi_track_vq_q15 dello stesso ciclo.
 * Il test verifica il calcolo, non l'aggancio del PLL o la stabilita' in retroazione.
 * Non abilita la commutazione in anello chiuso.
 */

#if !defined(PI_OUT_SHIFT) || (PI_OUT_SHIFT != 15)
#error "BL PI tracking richiede PI_OUT_SHIFT = 15"
#endif

static volatile int32_t pi_track_vd_q15 = 0;
static volatile int32_t pi_track_vq_q15 = 0;

static inline void PI_TrackOpenLoop(int32_t error_d, int32_t error_q, int32_t cos_theta, int32_t sin_theta)
    {
    const int32_t u = duty_u_applied_q15;
    const int32_t v = duty_v_applied_q15;
    const int32_t w = duty_w_applied_q15;

    const int32_t alpha = (2 * u - v - w) / 3;
    const int32_t beta = (int32_t)(((int64_t)(v - w) * INV_SQRT3_Q15) >> 15);

    const int32_t vd = (int32_t)(((int64_t)alpha * cos_theta + (int64_t)beta * sin_theta) >> 15);
    const int32_t vq = (int32_t)(((int64_t)beta * cos_theta - (int64_t)alpha * sin_theta) >> 15);

    pi_d_fixed.integral = (int64_t)vd * (1LL << PI_OUT_SHIFT) - ((int64_t)pi_d_fixed.kp + pi_d_fixed.ki_ts) * error_d;
    pi_q_fixed.integral = (int64_t)vq * (1LL << PI_OUT_SHIFT) - ((int64_t)pi_q_fixed.kp + pi_q_fixed.ki_ts) * error_q;

    pi_track_vd_q15 = vd;
    pi_track_vq_q15 = vq;
    }

#endif
