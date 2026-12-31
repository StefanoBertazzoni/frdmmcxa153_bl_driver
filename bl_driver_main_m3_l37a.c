/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * M3-L37a - FRDM-MCXA153, prove con uscite REALI, x 8 continuo, 20 kHz.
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
 * x 1 termina x 5, x 8, x 9, m 6, m 7 e m 10. x -1 mantiene lo sgancio software con blocco.
 * x 5 non usa i PI e non concede Ready. La scadenza dipende dalla ISR PWM.
 * Dopo i primi 500 ms confronta anche le RMS campionate su blocchi di
 * 100 ms con 2000 conteggi per fase. Soglia di prova, non dato di targa.
 * Non riparte da solo. Il rotore puo' proseguire per inerzia.
 * L29b. n 1 misura passiva per 1 s, n 0 lettura senza riarmo.
 * PWM sempre mascherati. Nessun avvio, nessuna modifica della calibrazione.
 * U/V/W in conteggi dopo sottrazione offset. RMS include la media.
 * RMSac e' calcolato togliendo la media della finestra. Hits800 include
 * entrambi i segni. Clean50ms conta blocchi disgiunti da 1000 campioni
 * tutti sotto soglia, non e' un consenso. QuietBest e MaxSeq in campioni.
 * Il confronto con e senza bus richiede acquisizioni distinte, il firmware
 * non identifica lo stato del bus. Nessun dato di n 1 entra nei PI.
 * L29a. Riduzione RAM di 1280 byte tramite unione delle diagnostiche
 * a gradino e I/f. Invariati campionamento, logger e protezioni.
 * L37a. Preparazione I/f a PWM mascherato e interrupt abilitati.
 * Verifica di nuovo i consensi prima della pubblicazione atomica.
 * Durante RUN_PRIME I/f non si aggiorna il PI ausiliario di tracking OL.
 * Prime37 mostra CNT di SM0 alla prima e all'ultima ISR ADC di attesa,
 * prima del controllo di scadenza. Nessun recupero automatico del fault.
 * L37. Passaggio singolo I/f -> FOC -> I/f con arresto automatico.
 * m 10 da fermo a bus DC scollegato. PWM mascherato, origine SIM.
 * x 9 richiede m 10 riuscito nello stesso boot e x 8 gia' a regime.
 * x 8 rimane in I/f se x 9 e' rifiutato. x 1 stop, x -1 trip software.
 * Durate, riferimenti, guadagni, soglie e sganci invariati da L36e.
 * T37 si aggancia al comando anche in REAL. LeftMin e' misurato prima
 * del controllo finale ADC e non comprende l'epilogo dell'interrupt.
 * Duty37 misura la variazione fra terne SVPWM richieste, non i gate.
 * In SIM la terna e' osservata prima di sostituirla con il neutro.
 * FOC37 riporta le correnti ai tick di calcolo. Align37 le riallinea
 * al comando di due periodi prima. I dati sono conteggi, non Nm.
 * L36e. PI I/f a 32 bit con limiti dimostrati e verificati sotto.
 * T36 Active misura il margine minimo alla pubblicazione ADC sui
 * campioni validi di m 10 dal primo ingresso alla fine del ritorno.
 * Restano esclusi l'epilogo della ISR e i campioni scartati.
 * L36d. Correzione del solo report a motore fermo. Il clock di
 * ingresso e quello del contatore SM0 possono essere diversi.
 * Se il divisore non e' leggibile, si stampano i conteggi grezzi.
 * L36c. m 10 a bus DC scollegato. T36 legge SM0.CNT senza
 * modificare il timer. x 0 dopo lo stop mostra i tempi in ns intorno
 * al primo blend. Gli estremi sono interni alle ISR, prima dei check
 * delle scadenze. Left e' la distanza da VAL1 al punto di misura.
 * Un margine positivo piccolo non garantisce il completamento in tempo.
 * In DRY la corrente del modello e' gia' in dq I/f. Si ruota di 8 gradi
 * una volta sola. La proiezione reale usa ancora il PLL e le correnti ADC.
 * L36b. ADC: solo durante ingresso, FOC pieno e ritorno, prepara
 * Park rotorica e PI per n. A VAL1 il PWM controlla tag, stima e limiti,
 * completa il precarico iniziale e applica il peso per il duty n+2.
 * Il check di 500 campioni resta in PWM. Nessun comando differito.
 * H36 Frame indica dati H36 assenti o fuori sequenza. La supervisione
 * delle scadenze ADC/PWM resta indipendente e attiva anche in DRY.
 * L36a. H36 gira a VAL1, dopo la verifica della pubblicazione ADC
 * e prima di IF_Advance, della Park inversa e di Observer_Consume.
 * Nessun periodo aggiuntivo. I/f e protezioni ADC restano nella ISR ADC.
 * x 9 usa il primo campione acquisito dopo il comando. Un x 1 che
 * arriva tra ADC e PWM puo' iniziare il rientro gia' a quel VAL1.
 * Timing=6 indica PWM pendente al controllo finale ADC.
 * Timing=10 indica ADC pendente al controllo finale PWM.
 * L36. m 10 da fermo: DRY automatico, uscite mascherate. Usare x 0 dopo 3 s.
 * x 9 da x 8 a regime, solo dopo m 10 riuscito nello stesso boot e senza
 * m 9 nella sessione. x 8 da solo resta I/f continuo. Un rifiuto di x 9
 * non arresta x 8. x 1 richiede il rientro e lo stop, x -1 sgancia.
 * Controllo preventivo 25 ms, ingresso 20 ms, FOC 5 ms, ritorno 20 ms,
 * rilascio I/f 100 ms e stop automatico. Fault 15 per perdita delle
 * condizioni di prova, con Reason in H36. Nessun riavvio automatico.
 * I contatori sono comandi calcolati, non una conferma hardware.
 * Ref D/Q del rotore stimato proiettati una volta, nessun boost.
 * La media Full e' su soli 5 ms. Non e' una misura della coppia.
 * Le indicazioni L35 e precedenti riguardano i rispettivi comandi.
 * L35. Due replay FOC passivi sugli stessi 500 campioni. m 9 acquisisce
 * come in L33. Per i dati ADC leggere x 0 dopo lo stop e a PWM mascherati.
 * In DRY la sorgente resta SIM. Ref e precarico identici per PLL e FIR.
 * Nella seconda prova il FIR entra gradualmente da k=167 a k=249.
 * Confronto delle uscite FOC virtuali pure con I/f su k=249..499.
 * Compare_Q15 resta quello L33 sull'intera registrazione. Nessun cambio
 * alle ISR, alla PLL attiva, ai limiti o alle uscite. Nessun nuovo avvio.
 * L34. Aggiunge diagnostica al replay di m 9, solo in x 0 a PWM
 * mascherati. Nessun filtro sul controllo o sulle protezioni. I risultati
 * Shadow33 e Compare_Q15 usano ancora la PLL originale. Filtro sperimentale
 * di fase solo per il confronto a 40 Hz, ritardo nominale 4.167 ms sulla
 * variazione lenta dell'angolo relativo. Nessuna misura meccanica.
 * L33. m 9 registra 500 frame consecutivi (25 ms) durante m 7 o x 8.
 * Stesse equazioni di L32. Il confronto avviene a posteriori in x 0,
 * solo a PWM mascherati. Per x 8 fermare con x 1 prima del replay.
 * In m 7 i vettori sono sintetici. In x 8 i campioni provengono da ADC,
 * BEMF e PLL. I/f conserva il comando. Nessun passaggio al controllo FOC.
 * La RAM di l 0 e m 9 e' condivisa. Prima di riusarla leggere con p 0
 * l'eventuale log precedente. Un nuovo avvio I/f azzera il confronto.
 * L31. m 8, solo a bus scollegato, uscite mascherate e scheda inattiva.
 * Simulazione numerica sincrona nel main. Non legge correnti fisiche,
 * non scrive PWM o PI del motore e non concede permessi di avviamento.
 * Risultato immediato in console, m 0 e x 0 restano ai test precedenti.
 * Transizione virtuale I/f -> FOC, rilascio di Id, gradino di Iq.
 * Seconda prova con perdita della BEMF simulata durante la transizione.
 * A Id zero il modello passa da 40 a 41 Hz elettrici, il comando I/f resta
 * a 40 Hz. Velocita' meccanica vincolata. Non simula avvio, stallo o carico.
 * PASS descrive il modello, non e' una validazione del ponte o del PLL reale.
 * L30. RotorEst e' solo diagnostica calcolata in main, a regime I/f.
 * x 0 conserva Delta_deg della L29 e aggiunge DeltaCorr_deg tra il comando
 * applicato e la stima rotorica allo stesso campione ADC. Lag40_deg e'
 * l'anticipo per il solo filtro di uscita BEMF alla frequenza imposta.
 * Id_raw e Iq_raw sono le medie di 50 Park rotoriche su 100 ms. IFd_raw
 * e IFq_raw usano gli stessi 50 campioni con l'angolo I/f applicato.
 * Last100ms continua a usare tutti i 2000 campioni, anche in DRY.
 * La proiezione non certifica aggancio o coppia. Nessun uso nei PI,
 * nel generatore di fase, negli sganci o nel calcolo dei duty.
 * In DRY la corrente dell'ADC e' distinta da quella del modello PI.
 * RotorEst resta NA in DRY, con fase indefinita o PLL non coerente
 * con il verso positivo. Il primo blocco completo termina a N=24000.
 * L29. Diagnostica passiva BEMF/PLL. Nessuna commutazione al sensorless.
 * x 0 indica l'ultimo blocco completo di regime I/f, anche dopo x 1.
 * Obs100ms: 50 campioni ogni 2 ms, Fpll e min/max in mHz elettrici.
 * EndN indica il campione finale. La prima finestra termina a N=24000.
 * Delta_deg: fase del comando meno fase elettrica stimata del rotore
 * secondo la convenzione di rotor_phase_error. Media circolare, senza
 * correzione del ritardo del filtro. Dev_deg: massimo scarto dalla media.
 * BEMF_rms_Q15: modulo RMS del vettore filtrato. BEMF40_Q15: modulo
 * della componente sincrona con il comando, inclusi errori di modello.
 * AlignPct: proiezione media su PLL prima dell'aggiornamento, normalizzata
 * al modulo RMS della BEMF. Puo' essere negativa. NegN conta i passi PLL
 * negativi fra i 50 campioni. Dati diagnostici, nessun consenso o sgancio.
 * DRY_ADC usa le letture fisiche con uscite mascherate, mai la pianta
 * numerica dei PI. L'accordo con 40 Hz non prova il sincronismo meccanico.
 * L28. m 6 prova numerica I/f di 1.6 s, m 7 numerica continua.
 * Entrambe a bus scollegato, Run=9, Dry=1, PWM mascherati.
 * x 8 PWM REALE, solo a rotore fermo. Nessun x 2 preliminare.
 * L29c. m 7 e x 8, dopo il caricamento del neutro, cercano una finestra
 * di 1000 campioni consecutivi con tutte le fasi in modulo < 800 raw.
 * PWM mascherati durante la ricerca. Al primo successo x 8 parte subito.
 * Dopo 20000 campioni senza successo, Fault 14. Nessun nuovo tentativo.
 * Asse d virtuale, Iq_ref=0. Id 0..1500 in 100 ms, allineamento per
 * altri 200 ms, rampa 0..40 Hz elettrici in 800 ms, poi regime continuo.
 * x 0 legge l'ultimo blocco di 100 ms. x 1 annulla la precarica oppure
 * riduce Id in 100 ms a frequenza congelata e maschera le uscite.
 * x -1 sgancio software alla ricezione. Nessuna ripartenza automatica.
 * La perdita della console NON ferma il motore. Niente controllo termico.
 * Sgancio per fase e RMS da subito, saturazione persistente (Fault 12),
 * errore medio d o q oltre 750 dal terzo blocco in marcia (Fault 13).
 * In DRY IFwin riporta i dati del modello, non le misure.
 * Il modello include un disturbo di 100 conteggi su q fra 500 e 600 ms.
 * Il picco di fase e gli sganci usano comunque le letture ADC fisiche.
 * In assenza di stima di posizione non riconosce in modo certo lo stallo.
 * x 0 tenta lo sblocco per massimo 5000 frame. Il requisito di 1000
 * campioni consecutivi e tutti i controlli di riarmo sono invariati.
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
 * M3-L37a mantiene i guadagni della prova 2703/27 per entrambi gli assi.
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
 * Dopo Cleared=1 attendere altri 50 ms. x 3, x 6 e x 7 richiedono un nuovo x 2.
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
 * 6 guasto, 7 ascolto, 8 I/f. Run indica l'ultima richiesta. Ready abilita x 3, x 6 o x 7.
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
 *        12 saturazione I/f, 13 tracking I/f, 14 precheck, 15 prova FOC L36.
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
#error "M3-L37a richiede una soglia di 6000 conteggi per fase"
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

/* Current_OK precede la Clarke. Con |fase| < 6000 il filtro
 * del dead time parte da 0 e rimane fra gli estremi in ingresso.
 * Per la BEMF si conserva la larghezza dei prodotti originale. */
#if OC_PHASE_LIMIT_RAW == 6000 && INV_SQRT3_Q15 == 18919 && INVERTER_R_Q20 == 64138 && DEADTIME_FILTER_K_Q15 == 4763
typedef int32_t bl_adc_product_t;
#else
typedef int64_t bl_adc_product_t;
#endif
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
/* Capture e logger si escludono. Un record da 32 byte per frame.
 * Conservare a 32 bit le fasi, lo step e la BEMF. Correnti Clarke
 * gia' validate e tensioni I/f limitate rientrano nei 16 bit. */
#define S32_N 500U
typedef struct
    {
    uint32_t frame, cmd, phase;
    int32_t step, ea, eb;
    int16_t ia, ib, va, vb;
    } Shadow33Sample_t;
static union
    {
    int16_t log[LOGGER_SAMPLES][LOGGER_CHANNELS];
    volatile Shadow33Sample_t capture[S32_N];
    } trace33;
typedef char Trace33Fits[(sizeof(trace33) == sizeof(trace33.log)) ? 1 : -1];
static bool logger_dumped;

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
    logger_dumped = false;
    logger_index = 0;
    logger_active = true;
    }

static inline void Logger_Update(void)
    {
    static uint32_t decimation = 0;

    if (!logger_active) return;

    if (++decimation < LOGGER_DECIMATION) return;

    decimation = 0;


    trace33.log[logger_index][0] = (int16_t)voltage_alpha_q15;
    trace33.log[logger_index][1] = (int16_t)voltage_beta_q15;
    trace33.log[logger_index][2] = (int16_t)bemf_vra_q15;
    trace33.log[logger_index][3] = (int16_t)bemf_vrb_q15;
    trace33.log[logger_index][4] = (int16_t)bemf_vla_q15;
    trace33.log[logger_index][5] = (int16_t)bemf_vlb_q15;
    trace33.log[logger_index][6] = (int16_t)bemf_alpha_filtered_q15;
    trace33.log[logger_index][7] = (int16_t)bemf_beta_filtered_q15;

    /*
    trace33.log[logger_index][0] = (int16_t)current_u_raw;
    trace33.log[logger_index][1] = (int16_t)current_v_raw;
    trace33.log[logger_index][2] = (int16_t)current_w_raw;
    trace33.log[logger_index][3] = (int16_t)iu_filtered;
    trace33.log[logger_index][4] = (int16_t)iv_filtered;
    trace33.log[logger_index][5] = (int16_t)iw_filtered;
    trace33.log[logger_index][6] = (int16_t)voltage_alpha_q15;
    trace33.log[logger_index][7] = (int16_t)voltage_beta_q15;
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
        PRINTF("%d,%d,%d,%d,%d,%d,%d,%d,%d\r\n", (int)i, (int)trace33.log[i][0], (int)trace33.log[i][1], (int)trace33.log[i][2], (int)trace33.log[i][3], (int)trace33.log[i][4], (int)trace33.log[i][5], (int)trace33.log[i][6], (int)trace33.log[i][7]);
        }
    logger_dumped = true;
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

    correction -= (int32_t)(((bl_adc_product_t)INVERTER_R_Q20 * current) >> 20);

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

enum { TRIP_NONE, TRIP_PHASE, TRIP_FIFO, TRIP_TIMING, TRIP_OFFSET, TRIP_MASK, TRIP_MANUAL, TRIP_CONTROL, TRIP_ADC_RANGE, TRIP_TIMEOUT, TRIP_SIGNAL, TRIP_LISTEN_RMS, TRIP_IF_SAT, TRIP_IF_TRACK, TRIP_IF_PRECHECK, TRIP_HANDOVER };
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
enum { RUN_IDLE, RUN_PRIME, RUN_OPEN, RUN_M3, RUN_TAIL, RUN_DONE, RUN_FAULT, RUN_LISTEN, RUN_IF, RUN_NOISE };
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
static volatile uint32_t quiet_best, quiet_hits, quiet_gaps, quiet_peak;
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
/* Una scrittura ogni 40 periodi a regime. Due banchi da circa 1 kB.
 * Il PWM scrive quello non pubblicato. Il main ripete la lettura se
 * cambia la generazione. Nessuna copia in massa, divisione o stampa in ISR. */
#define OBS_STRIDE 40U
#define OBS_N (M3_WINDOW / OBS_STRIDE)
#if (M3_WINDOW % OBS_STRIDE) || (PLL_PHASE_STEP_MAX * 1ULL * OBS_STRIDE >= 2147483648ULL)
#error "Controllare decimazione e riporto di fase della PLL"
#endif
typedef struct
    {
    uint32_t phase, delta;
    int32_t step;
    /* In crociera I/f la BEMF filtrata e la Clarke rientrano in 16 bit.
     * Riservare INT16_MIN per scartare dati fuori scala. */
    int16_t a, b, ia, ib;
    } ObsPoint_t;

typedef struct
    {
    uint32_t phase_start, high, low;
    ObsPoint_t point[OBS_N];
    } ObsBank_t;

/* Stessa occupazione RAM dei due banchi L29c. */
typedef char ObsBankSizeCheck[(sizeof(ObsBank_t) == 1012U) ? 1 : -1];

#define NOISE_MODE 5U
#define NOISE_KIND 10U
#define NOISE_SAMPLES APP_DEFAULT_PWM_FREQUENCY
#if (NOISE_SAMPLES != 20000U) || (REARM_QUIET_FRAMES != 1000U) || (REARM_MAX_RAW != 800U)
#error "Controllare finestra e soglie della diagnostica n 1"
#endif
typedef struct
    {
    uint64_t squares;
    int32_t sum, low, high;
    uint32_t hits, seq, longest;
    } NoisePhase_t;

typedef struct
    {
    NoisePhase_t phase[3];
    uint32_t hits, multi, quiet, best, seq, longest, clean, pos;
    } NoiseData_t;

/* L29a. Le prove a gradino x 6/7 e le prove I/f x 8, m 6/7 sono
 * mutuamente esclusive. Output_Dispatch accetta una sola prova alla volta.
 * Il gradino legge le quattro righe solo a prova completa. IF_Reset
 * invalida la generazione e Obs_Collect pubblica solo banchi completi.
 * Nessun buffer di controllo, protezione o logger e' condiviso. */
static volatile union
    {
    StepBin_t step_bins[4][STEP_BINS];
    ObsBank_t obs_bank[2];
    NoiseData_t noise; /* Solo n 1. Nessun banco aggiuntivo. */
    } run_diag;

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
        run_diag.step_bins[row][step_index].d = step_d;
        run_diag.step_bins[row][step_index].q = step_q;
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

/* Avviamento I/f. Unita' interne in conteggi ADC e Q15 di tensione.
 * L'asse d virtuale punta lungo il vettore di corrente imposto.
 * Non rappresenta l'asse del magnete. Nessuna retroazione di velocita'. */
#define IF_REAL_KIND 8U
#define IF_DRY_KIND 9U
#define IF_DRY_MODE 4U
#define IF_CURRENT_RAW 1500
#define IF_VOLTAGE_Q15 LIVE_TARGET_Q15
#define IF_RISE M3_WINDOW
#define IF_ALIGN (3U * M3_WINDOW)
#define IF_ACCEL (8U * M3_WINDOW)
#define IF_HOLD (4U * M3_WINDOW)
#define IF_RELEASE (IF_ALIGN + IF_ACCEL + IF_HOLD)
#define IF_END (IF_RELEASE + M3_WINDOW)
#define IF_WINDOWS (IF_END / M3_WINDOW)
#define IF_ERR_RAW 750
#if (IF_CURRENT_RAW >= LISTEN_RMS_RAW) || (IF_END != 32000U) || (LISTEN_BLOCK != M3_WINDOW)
#error "Controllare profilo I/f e protezioni"
#endif
typedef struct
    {
    int32_t d, q, ref;
    uint32_t sat;
    } IF_Window_t;

static volatile IF_Window_t if_windows[IF_WINDOWS];
static volatile uint32_t if_samples, if_step, if_sat, if_streak, if_vmax_sq;
static volatile int32_t if_vd, if_vq;
/* Il profilo si ferma a IF_CRUISE anche se i contatori di frame
 * vanno a riporto. Solo l'ADC aggiorna il registro circolare. */
#define IF_CRUISE (IF_ALIGN + IF_ACCEL)
#define IF_CHECK_FRAMES REARM_QUIET_FRAMES
#define IF_CHECK_TIMEOUT APP_DEFAULT_PWM_FREQUENCY /* un secondo di campioni */
#if (IF_CHECK_TIMEOUT < IF_CHECK_FRAMES) || (IF_CHECK_TIMEOUT > 65535U)
#error "Durata del controllo preliminare I/f non valida"
#endif
typedef struct
    {
    uint16_t n, quiet, best, hits;
    } IF_Precheck_t;
static volatile IF_Precheck_t if_pre;
static uint32_t if_fraction;
static volatile uint32_t if_slot, if_pos, if_filled, if_high;
static volatile uint32_t if_profile, if_stop, if_left, if_continuous;
static volatile int32_t if_ref, if_stop_from;
static volatile int32_t if_model_d, if_model_q; /* ADC -> VAL1, solo DRY */
typedef struct { int32_t integral; } IF_PI_t;
static IF_PI_t if_pi_d, if_pi_q;

/* L36: prova singola. Il PI I/f continua in parallelo e mantiene la
 * fase imposta a 40 Hz per il rientro. Solo x 9 puo' selezionare la
 * miscela reale, e solo su x 8 gia' attivo. Nessuna apertura di MASK. */
enum { H36_IDLE, H36_WAIT, H36_CHECK, H36_IN, H36_FULL, H36_BACK,
       H36_DONE, H36_CANCEL, H36_FAIL };
enum { H36_OK, H36_STATE, H36_SPEED, H36_EMF, H36_PHASE, H36_MEAN,
       H36_VOLTAGE, H36_DIFF, H36_OTHER, H36_TIMING, H36_FRAME };
#define H36_CHECK_N 500U
#define H36_RAMP    400U
#define H36_HOLD    100U
#define H36_SIM_DELTA 95443718U
#define H36_DEG 11930465U
#if APP_DEFAULT_PWM_FREQUENCY != 20000UL || IF_CURRENT_RAW != 1500
#error "L36: rivedere soglie, tempi e riferimento"
#endif
typedef struct
    {
    uint32_t state, dry, reason, check, up, full, back, weight, cancel;
    int32_t sum_delta, sum_d, sum_q, emf_sum, err_sum;
    int32_t id, iq, d_full, q_full;
    uint32_t worst, first, sat;
    } H36_Report_t;
static volatile H36_Report_t h36;

/* Ogni calcolo n prepara il comando per n+2. Contatori relativi
 * k=1..400 ingresso, 401..500 pieno, 501..900 ritorno.
 * Lo stato e' azzerato da IF_Reset prima di ciascuna sessione.
 * Solo ISR PWM scrive i risultati, letti dal main dopo lo stop. */
typedef struct
    {
    PWM_Duties_t prev;
    uint32_t armed, n, first, to_full, to_back, last, peak, peak_k;
    int32_t d, q;
    uint32_t aligned;
    } H37_Diag_t;
static volatile H37_Diag_t h37;

/* Misura passiva. Nessun calcolo di durata e nessuna stampa nelle ISR.
 * Il contatore SM0 e' signed center aligned. */
#ifndef L36C_TIMING
#if defined(__arm__) || defined(__thumb__) || defined(CPU_MCXA153VLH)
#define L36C_TIMING 1
#else
#define L36C_TIMING 0
#endif
#endif
#if L36C_TIMING
#define T36_CNT ((int16_t)(BOARD_PWM_BASEADDR)->SM[0].CNT)
#define T36_BASE (IF_CRUISE + M3_WINDOW + H36_CHECK_N - 2U)
#define T36_ROWS 6U
typedef struct { int16_t enter, end; } T36_Pair;
static volatile T36_Pair t36_pwm[T36_ROWS], t36_adc[T36_ROWS];
static volatile uint32_t t36_pmask, t36_amask, t37_base;
static volatile uint32_t t36_count, t36_worst_n;
static volatile int32_t t36_latest;
static volatile T36_Pair prime37_first, prime37_last;
static volatile uint32_t prime37_n;
static inline void T36_Record(volatile T36_Pair *rows, volatile uint32_t *mask,
                              int16_t start, int16_t end)
    {
    const uint32_t k = live_frames - t37_base;
    if (k < T36_ROWS && h36.state != H36_IDLE)
        {
        rows[k].enter = start;
        rows[k].end = end;
        *mask |= 1U << k;
        }
    }
#endif
static volatile uint32_t h36_dry_ok;
static volatile uint32_t h36_skip_published;
/* Il singolo posto viene scritto prima di observer_ready. Il PWM
 * consuma lo stesso n una volta sola. id/iq sono integratori Q30. */
static volatile struct
    {
    int32_t id, iq, vd, vq, d, q;
    uint32_t tag;
    } h36_work;
static inline bool H36_Active(void)
    {
    const uint32_t s = h36.state;
    return s >= H36_WAIT && s <= H36_BACK;
    }
static void H36_Start(void);
static void H36_Report(void);

static inline bool IF_Kind(uint32_t k)
    {
    return (k == IF_REAL_KIND) || (k == IF_DRY_KIND);
    }

enum { S32_IDLE, S32_RUN, S32_DONE, S32_MISS, S32_STOP, S32_SIGNAL, S33_STORED };
typedef struct
    {
    uint32_t frame, cmd, phase;
    int32_t step;
    BL_Vector_t current, emf, voltage;
    } Shadow32Point_t;
static volatile uint32_t shadow32_state, shadow32_cancel, shadow32_n, shadow32_sim;
static void Shadow32_Report(void);

/* Dopo LDOK e PLL_Update. ADC n, comando n, tensione I/f per n+2.
 * L'ISR e' l'unico produttore. Nessun lavoro arretrato tra periodi.
 * Il main controlla i numeri di frame su tutti i record nel replay. */
static inline void Shadow32_Publish(uint32_t frame, BL_Vector_t emf)
    {
    if (trip || if_stop || if_left || run_stage != RUN_IF || if_profile != IF_CRUISE)
        {
        shadow32_cancel = S32_STOP;
        return;
        }
    const uint32_t n = shadow32_n;
    if (n >= S32_N || logger_active)
        {
        shadow32_cancel = S32_MISS;
        return;
        }
    volatile Shadow33Sample_t *p = &trace33.capture[n];
    p->frame = frame;
    p->cmd = observer_phase - M3_STEP_40HZ;
    p->phase = pll_phase;
    p->step = pll_phase_step;
    p->ia = (int16_t)current_alpha_raw;
    p->ib = (int16_t)current_beta_raw;
    p->ea = emf.alpha;
    p->eb = emf.beta;
    p->va = (int16_t)voltage_alpha_next_q15;
    p->vb = (int16_t)voltage_beta_next_q15;
    shadow32_n = n + 1U;
    if (n + 1U == S32_N)
        {
        __DMB();
        shadow32_state = S33_STORED;
        }
    }

static volatile uint32_t obs_generation;
static uint32_t obs_div, obs_index, obs_prev;
static bool obs_started;

/* Dopo IF_Update e PLL_Update, la prima visita coincide con la fine
 * dell'accelerazione. L'angolo iniziale serve solo come estremo sinistro.
 * La riduzione a 500 Hz riguarda esclusivamente la diagnostica. */
static inline void Obs_Collect(BL_Vector_t filtered)
    {
    /* Al primo tick di rilascio l'ADC consumato appartiene ancora
     * al regime. Includerlo se completa una finestra. */
    if ((run_stage != RUN_IF) || (if_profile != IF_CRUISE)) return;
    if (if_left && (if_left != M3_WINDOW)) return;
    if (!obs_started)
        {
        obs_started = true;
        obs_prev = pll_phase;
        return;
        }
    if (++obs_div < OBS_STRIDE) return;
    obs_div = 0U;
    const uint32_t gen = obs_generation;
    volatile ObsBank_t *bank = &run_diag.obs_bank[gen & 1U];
    volatile ObsPoint_t *p = &bank->point[obs_index];
    p->phase = pll_phase;
    p->step = pll_phase_step;
    p->delta = (uint32_t)rotor_phase_error;
    /* current_alpha/beta_raw appartengono allo stesso ADC della BEMF.
     * observer_ready impedisce la sovrascrittura prima del consumo.
     * Current_OK limita |ia| a 8000, |ib| a 6930 conteggi. */
    p->ia = (int16_t)current_alpha_raw;
    p->ib = (int16_t)current_beta_raw;
    p->a = ((uint32_t)filtered.alpha + 32767U <= 65534U) ? (int16_t)filtered.alpha : INT16_MIN;
    p->b = ((uint32_t)filtered.beta  + 32767U <= 65534U) ? (int16_t)filtered.beta  : INT16_MIN;
    if (++obs_index == OBS_N)
        {
        bank->phase_start = obs_prev;
        obs_prev = pll_phase;
        bank->high = if_high;
        bank->low = if_samples;
        obs_index = 0U;
        /* Zero significa nessun blocco. Conservare la parita' al riporto. */
        obs_generation = (gen == UINT32_MAX) ? 2U : gen + 1U;
        }
    }

/* Solo main, da fermo. Nessuna ISR I/f e' attiva durante il reset.
 * I consensi di avvio sono ricontrollati in IF_Arm prima di pubblicare. */
static void IF_Reset(bool continuous)
    {
    h36_skip_published = 0U;
    h36 = (H36_Report_t){0};
    h37 = (H37_Diag_t){0};
#if L36C_TIMING
    prime37_n = 0U;
    t37_base = T36_BASE;
    t36_pmask = t36_amask = 0U;
    t36_count = t36_worst_n = 0U;
    t36_latest = -32768;
#endif
    h36_work.tag = UINT32_MAX; /* nessun candidato pubblicato */
    shadow32_state = S32_IDLE;
    shadow32_cancel = 0U;
    shadow32_n = 0U;
    obs_generation = 0U;
    obs_started = false;
    obs_index = 0U;
    obs_div = 0U;
    if_pre = (IF_Precheck_t){0};
    if_continuous = continuous ? 1U : 0U;
    if_stop = 0U;
    if_left = 0U;
    if_ref = 0;
    if_stop_from = 0;
    if_profile = 0U;
    if_high = 0U;
    if_pos = 0U;
    if_filled = 0U;
    if_samples = 0U;
    if_step = 0U;
    if_fraction = 0U;
    if_slot = 0U;
    if_sat = 0U;
    if_streak = 0U;
    if_vmax_sq = 0U;
    if_vd = 0;
    if_vq = 0;
    if_pi_d.integral = 0;
    if_pi_q.integral = 0;
    if_model_d = 0;
    if_model_q = 0;
    }

/* Il PWM prepara il prossimo angolo. L'ADC usa sempre m2_ref_index,
 * corrispondente al duty gia' caricato. Accumulatore con resto esatto. */
static inline uint32_t IF_Advance(uint32_t angle, uint32_t n)
    {
    if (if_left) return angle + if_step;
    if (n < IF_ALIGN) return 0U;
    if (n < IF_ALIGN + IF_ACCEL)
        {
        uint32_t inc = M3_STEP_40HZ / IF_ACCEL;
        if_fraction += M3_STEP_40HZ % IF_ACCEL;
        if (if_fraction >= IF_ACCEL)
            {
            if_fraction -= IF_ACCEL;
            ++inc;
            }
        if_step += inc;
        }
    return angle + if_step;
    }

static inline int32_t IF_Reference(uint32_t n)
    {
    if (n < IF_RISE) return (int32_t)(n * IF_CURRENT_RAW / IF_RISE);
    return IF_CURRENT_RAW;
    }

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
        if (IF_Kind(run_kind) && (H36_Active() ||
            ((h36.state == H36_DONE || h36.state == H36_CANCEL) &&
             (live || foc_mode == IF_DRY_MODE))))
            {
            if (!h36.reason) h36.reason = (cause == TRIP_TIMING) ? H36_TIMING : H36_OTHER;
            h36.state = H36_FAIL;
            }
        quiet_count = 0U;
        if (shadow32_state == S32_RUN) shadow32_cancel = S32_STOP;
        quiet_frame = m2_frame;
        quiet_best = 0U;
        quiet_hits = 0U;
        quiet_gaps = 0U;
        quiet_peak = 0U;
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

/* Chiamare solo dopo Current_OK. Il limite di 6000 rende sicuri
 * x*x, la somma su 20000 frame e l'accumulo a 64 bit. */
static inline uint32_t Noise_Phase(volatile NoisePhase_t *p, int32_t x)
    {
    p->squares += (uint32_t)(x * x);
    p->sum += x;
    if (x < p->low) p->low = x;
    if (x > p->high) p->high = x;
    if ((uint32_t)((x < 0) ? -x : x) < REARM_MAX_RAW)
        {
        p->seq = 0U;
        return 0U;
        }
    ++p->hits;
    if (++p->seq > p->longest) p->longest = p->seq;
    return 1U;
    }

static inline void Noise_Sample(int32_t u, int32_t v, int32_t w)
    {
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS)
        {
        Trip_Stop(TRIP_MASK, u, v, w);
        return;
        }
    if (live || enable_request || (run_kind != NOISE_KIND) ||
        (foc_mode != NOISE_MODE) || (live_frames >= NOISE_SAMPLES))
        {
        Trip_Stop(TRIP_CONTROL, u, v, w);
        return;
        }
    volatile NoiseData_t *d = &run_diag.noise;
    uint32_t hits = Noise_Phase(&d->phase[0], u);
    hits += Noise_Phase(&d->phase[1], v);
    hits += Noise_Phase(&d->phase[2], w);
    const uint32_t peak = Peak3(u, v, w);
    if (peak > live_peak) live_peak = peak;
    if (hits)
        {
        ++d->hits;
        if (hits > 1U) ++d->multi;
        d->quiet = 0U;
        if (++d->seq > d->longest) d->longest = d->seq;
        }
    else
        {
        d->seq = 0U;
        if (++d->quiet > d->best) d->best = d->quiet;
        }
    if (++d->pos == REARM_QUIET_FRAMES)
        {
        if (d->quiet >= REARM_QUIET_FRAMES) ++d->clean;
        d->pos = 0U;
        }
    ++live_frames;
    }

/* Solo con fault attivo. Un campione per periodo PWM, anche al wrap. */
static inline void Fault_Sample(uint32_t frame, int32_t u, int32_t v, int32_t w)
    {
    if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS)
        {
        reset_required = 1U;
        OC_Block();
        }
    const uint32_t peak = Peak3(u, v, w);
    if (peak > quiet_peak) quiet_peak = peak;
    if (peak >= REARM_MAX_RAW) ++quiet_hits;
    if (((frame - quiet_frame) != 1U) || (frame != m2_frame)) ++quiet_gaps;
    if ((frame - quiet_frame) != 1U) quiet_count = 0U;
    const bool duplicate = (frame == quiet_frame);
    quiet_frame = frame;
    if (duplicate || reset_required || (frame != m2_frame) || (peak >= REARM_MAX_RAW)) quiet_count = 0U;
    else if (quiet_count < REARM_QUIET_FRAMES) ++quiet_count;
    if (quiet_count > quiet_best) quiet_best = quiet_count;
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
    if (!IF_Kind(run_kind) && (live_frames < LISTEN_SETTLE)) return;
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
    if (live || (run_stage == RUN_IF))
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

/* Solo main, su x 0 esplicito. La richiesta non resta pendente. Se mancano
 * i tick PWM il limite di polling termina l'attesa senza sbloccare il fault.
 * Gli IRQ restano abilitati tranne che durante il controllo atomico finale. */
static bool Fault_WaitAck(int *quiet, uint32_t *elapsed, uint32_t start)
    {
    uint32_t prev = start;
    uint32_t spins = 0U;
    while (trip && !reset_required && !live && !enable_request && !foc_mode)
        {
        const uint32_t now = m2_frame;
        *elapsed = now - start;
        if ((*elapsed >= 5000U) || (++spins >= 100000U)) break;
        if (now == prev) continue;
        prev = now;
        spins = 0U;
        *quiet = (int)quiet_count;
        if (*quiet != (int)REARM_QUIET_FRAMES) continue;
        const uint32_t key = DisableGlobalIRQ();
        *elapsed = m2_frame - start;
        *quiet = (int)quiet_count;
        const bool ok = (*elapsed < 5000U) && Fault_Acknowledge();
        EnableGlobalIRQ(key);
        if (ok) return true;
        }
    return false;
    }


static void Output_Status(bool acknowledge);

/* Prova esclusivamente passiva. Non passa mai da Live_Begin.
 * Si accetta solo a riposo e si annulla ogni consenso precedente. */
static void Noise_Start(void)
    {
    const uint32_t key = DisableGlobalIRQ();
    const bool allow = !trip && !reset_required && !live && !enable_request &&
        !foc_mode && !m2_armed && !adc_cal_active && adc_cal_valid &&
        !logger_active && !inductance_request && !inductance_active &&
        (valid_frames >= REARM_QUIET_FRAMES) &&
        (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == OC_BITS);
    if (allow)
        {
        run_permit = 0U;
        run_qualified = 0U;
        run_step = STEP_NONE;
        m2_report = false;
        m3_report = false;
        obs_generation = 0U;
        run_kind = NOISE_KIND;
        run_stage = RUN_PRIME;
        live_frames = 0U;
        live_peak = 0U;
        ol_end_count = 0U;
        run_diag.noise = (NoiseData_t){0};
        for (uint32_t i = 0U; i < 3U; ++i)
            {
            run_diag.noise.phase[i].low = OC_PHASE_LIMIT_RAW;
            run_diag.noise.phase[i].high = -OC_PHASE_LIMIT_RAW;
            }
        foc_mode = NOISE_MODE;
        }
    EnableGlobalIRQ(key);
    if (allow) PRINTF("\r\nNoise ADC 1 s. PWM masked. Read n 0 after 1.2 s.\r\n");
    else PRINTF("\r\nNoise refused. Check fault, mask, idle and 50 ms of valid ADC.\r\n");
    }

/* Nessun calcolo su dati attivi. Una finestra interrotta resta parziale.
 * Varianza calcolata prima di arrotondare la media. */
static void Noise_Report(uint32_t n)
    {
    const volatile NoiseData_t *d = &run_diag.noise;
    PRINTF("Noise=%s N=%d Hits800=%d Multi=%d MaxSeq=%d QuietBest=%d Clean50ms=%d/%d\r\n",
           (n == NOISE_SAMPLES) ? "DONE" : "PARTIAL", (int)n, (int)d->hits,
           (int)d->multi, (int)d->longest, (int)d->best, (int)d->clean,
           (int)(n / REARM_QUIET_FRAMES));
    if (!n || (n > NOISE_SAMPLES)) return;
    for (uint32_t i = 0U; i < 3U; ++i)
        {
        const volatile NoisePhase_t *p = &d->phase[i];
        const int64_t sum = p->sum;
        const uint64_t centered = p->squares * n - (uint64_t)(sum * sum);
        const uint32_t nn = n * n;
        PRINTF("%s Mean=%d RMS=%d RMSac=%d Min=%d Max=%d Hits800=%d MaxSeq=%d\r\n",
               (i == 0U) ? "U" : ((i == 1U) ? "V" : "W"),
               End_Mean(p->sum, (int)n), End_Rms(p->squares, n), End_Rms(centered, nn),
               (int)p->low, (int)p->high, (int)p->hits, (int)p->longest);
        }
    }

/* Il solo produttore di comandi e' il main. In idle l'ADC continua a
 * pubblicare campioni e puo' sganciare, ma non aggiorna i dati I/f.
 * Mai cancellare un trip o pubblicare una partenza se cambia il consenso. */
static inline bool IF_CanArm(void)
    {
    return !trip && !reset_required && !live && !enable_request && !foc_mode &&
           !m2_armed && !adc_cal_active && (run_stage == RUN_IDLE || run_stage == RUN_DONE) &&
           Live_Settings() && valid_frames >= 1000U &&
           (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == OC_BITS);
    }

static bool IF_Arm(bool dry, bool continuous, bool handover)
    {
    if (!IF_CanArm()) return false;
    /* Gli azzeramenti e i confronti float restano fuori dalla sezione
     * critica. Le statistiche OL si inizializzano solo nelle prove OL. */
    IF_Reset(continuous);
    listen_stop = 0U;
    listen_count = 0U;
    listen_sq_u = 0U;
    listen_sq_v = 0U;
    listen_sq_w = 0U;
    run_signs = 0U;
    avg_signs = 0U;
    run_u = run_v = run_w = 0U;
    live_frames = live_peak = live_peak_frame = 0U;
    ol_end_count = ol_end_peak = 0U;
    const uint32_t key = DisableGlobalIRQ();
    const bool allow = IF_CanArm();
    if (allow)
        {
        run_permit = 0U;
        run_qualified = 0U;
        run_step = STEP_NONE;
        run_kind = dry ? IF_DRY_KIND : IF_REAL_KIND;
        run_prime = continuous ? 3U : 2U;
        m3_report = false;
        m2_report = false;
        if (handover)
            {
            h36_dry_ok = 0U;
            h36.dry = 1U;
            h36.state = H36_WAIT;
            }
        run_stage = RUN_PRIME;
        if (dry) foc_mode = IF_DRY_MODE;
        else enable_request = 1U;
        }
    EnableGlobalIRQ(key);
    return allow;
    }

static void Output_Dispatch(float value, bool dry_if)
    {
    if (value == -1.0f) Trip_Stop(TRIP_MANUAL, current_u_raw, current_v_raw, current_w_raw);
    else if (value == 1.0f)
        {
        const uint32_t key = DisableGlobalIRQ();
        const bool noise_stop = !trip && (foc_mode == NOISE_MODE);
        if (noise_stop)
            {
            foc_mode = 0U;
            run_stage = RUN_DONE;
            valid_frames = 0U;
            }
        const bool active = !trip && (run_kind == LISTEN_KIND) && (live || enable_request);
        const bool stop_if = !trip && IF_Kind(run_kind) &&
                             (live || enable_request || (foc_mode == IF_DRY_MODE));
        if (active) listen_stop = 1U;
        if (stop_if)
            {
            if_stop = 1U;
            if (shadow32_state == S32_RUN && !shadow32_cancel) shadow32_cancel = S32_STOP;
            }
        EnableGlobalIRQ(key);
        if (noise_stop) PRINTF("\r\nNoise stopped. PWM masked.\r\n");
        else if (active) PRINTF("\r\nx 5 stop requested.\r\n");
        else if (stop_if) PRINTF("\r\nI/f stop requested.\r\n");
        else PRINTF("\r\nx 1 stops x 5, x 8 or I/f DRY. x -1 to trip.\r\n");
        return;
        }
    else if ((value == 2.0f) || (value == 3.0f) || (value == 4.0f) || (value == 5.0f) || (value == 6.0f) || (value == 7.0f) || (value == 8.0f) || dry_if)
        {
        const uint32_t step = (value == 7.0f) ? STEP_IQ : ((value == 6.0f) ? STEP_ID : STEP_NONE);
        const uint32_t kind = dry_if ? IF_DRY_KIND : (step ? 3U : (uint32_t)value);
        bool allow;
        if (IF_Kind(kind))
            allow = IF_Arm(dry_if,!dry_if || value == 7.0f || value == 10.0f,
                           dry_if && value == 10.0f);
        else
            {
            uint32_t key = DisableGlobalIRQ();
            allow = !trip && !live && !enable_request && !foc_mode && Live_Settings() && (valid_frames >= 1000U);
            if ((kind == 3U) && !Live_Ready()) allow = false;
            if (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS) allow = false;
            if (allow)
                {
                run_permit = 0U;
                run_qualified = 0U;
                run_step = step;
                run_kind = kind;
                obs_generation = 0U;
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
            }
        if (allow && dry_if && value == 10.0f) PRINTF("\r\nm 10 DRY H37 automatic. PWM masked. Read x 0 after 3 s.\r\n");
        else if (allow && dry_if && if_continuous) PRINTF("\r\nm 7 continuous I/f DRY. PWM masked. Check up to 1 s. x 0 status, x 1 cancel/stop, x -1 trip.\r\n");
        else if (allow && dry_if) PRINTF("\r\nm 6 I/f DRY. PWM masked, simulated d/q feedback. Read m 0 after 2 s.\r\n");
        else if (allow && (kind == IF_REAL_KIND)) PRINTF("\r\nx 8 REAL PWM starts automatically after 50 ms quiet (check up to 1 s). I/f 1500 raw, 0 to 40 Hz, continuous. x 0 status, x 1 cancel/stop, x -1 trip.\r\n");
        else if (allow && (kind == LISTEN_KIND)) PRINTF("\r\nx 5 REAL PWM, OL 40 Hz 0.08, 10 s max. x 1 stop, x -1 trip.\r\n");
        else if (allow && (kind == 4U)) PRINTF("\r\nx 4 REAL PWM, OL 0.08 to 0.075. PI comparison only. Read x 0 after 1.2 s. x -1 to trip.\r\n");
        else if (allow && (step == STEP_IQ)) PRINTF("\r\nx 7 REAL PWM, gated PI 1 s. Iq step -%d raw at 300..600 ms, Id fixed. x -1 to trip. Read x 0 after 2 s.\r\n", M3_STEP_RAW);
        else if (allow && (step == STEP_ID)) PRINTF("\r\nx 6 REAL PWM, gated PI 1 s. Id step -%d raw at 300..600 ms, Iq fixed. x -1 to trip. Read x 0 after 2 s.\r\n", M3_STEP_RAW);
        else if (allow && (kind == 3U)) PRINTF("\r\nx 3 REAL PWM 0.08 to 0.075, gated PI 20 ms blend + 980 ms full. x -1 to trip. Read x 0 after 2 s.\r\n");
        else if (allow) PRINTF("\r\nx 2 REAL PWM 0.08 to 0.075, OL 1 s. x -1 to trip. Read x 0 after 1.2 s.\r\n");
        else PRINTF("\r\nRefused. Check x 0, f 40, a 0.08, d 524, idle for 50 ms. Ready=1 required for x 3, x 6 or x 7.\r\n");
        return;
        }
    else if (value != 0.0f) PRINTF("\r\nx 0 status/ack, x 2 OL, x 3 OL+PI, x 6 OL+PI Id step, x 7 OL+PI Iq step, x 8 I/f, x 9 FOC test during x 8, x 4 OL+virtual PI, x 5 listen 10 s, x 1 stop listen or I/f, x -1 latch off.\r\n");
    Output_Status(value == 0.0f);
    }

static void Output_Command(float value)
    {
    if (value == 9.0f) H36_Start();
    else Output_Dispatch(value, false);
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
    const volatile StepBin_t *pre = run_diag.step_bins[row];
    const volatile StepBin_t *post = run_diag.step_bins[row + 1U];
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

/* Conversione solo in main. Nessun formato long long richiesto alla console. */
static char *IF_Number(char buf[21], uint32_t high, uint32_t low)
    {
    uint64_t n = ((uint64_t)high << 32) | low;
    char *p = buf + 20;
    *p = '\0';
    do
        {
        *--p = (char)('0' + (n % 10U));
        n /= 10U;
        }
    while (n);
    return p;
    }

/* Tutte le elaborazioni di L29 avvengono nel main a interrupt attivi.
 * Conversione simmetrica in mHz. Un giro vale 2^32, un blocco 100 ms. */
static int Obs_Frequency(int64_t advance, int scale)
    {
    const int64_t mag = (advance < 0) ? -advance : advance;
    const int result = (int)((mag * scale + (1LL << 31)) >> 32);
    return (advance < 0) ? -result : result;
    }

static uint32_t Obs_Lut(uint32_t phase)
    {
    const uint32_t i = (uint32_t)(((uint64_t)phase * LUT_SIZE + 0x80000000ULL) >> 32);
    return i == LUT_SIZE ? 0U : i;
    }

static int Obs_Sin(uint32_t index)
    {
    return cos_lut_q15[(index + 2700U) % LUT_SIZE];
    }

typedef struct
    {
    uint32_t high, low;
    int freq, fmin, fmax, negative;
    int rms, fundamental, align, delta, dev;
    int id_rot, iq_rot, id_if, iq_if, delta_corr;
    bool angle_ok, rotor_ok, range_error;
    } ObsSummary_t;

/* Il passa-basso y[n] = y[n-1] + k*(x[n]-y[n-1]) ritarda la fondamentale
 * di atan2((1-k)*sin(w), 1-(1-k)*cos(w)), w=2*pi*40/20000, k=4763/32768.
 * 4.223639 gradi elettrici, un giro = 2^32. Solo per il regime I/f a 40 Hz.
 * Non corregge gli errori di modello o il filtro sul termine induttivo. */
#if (BEMF_FILTER_K_Q15 != 4763) || (APP_DEFAULT_PWM_FREQUENCY != 20000UL) || (M3_STEP_40HZ != 8589934U)
#error "Ricalcolare OBS_LAG40_PHASE per la nuova frequenza o il nuovo filtro"
#endif
#define OBS_LAG40_PHASE 50389980U

/* Media simmetrica in conteggi ADC. Accumulare prima di arrotondare. */
static int Obs_CurrentMean(int64_t sum)
    {
    const int64_t scale = (int64_t)OBS_N * 32767;
    return (int)((sum + ((sum < 0) ? -scale / 2 : scale / 2)) / scale);
    }

/* Solo main, su banco pubblicato. L'ADC ha usato m2_ref_index del duty
 * applicato. observer_phase punta gia' al comando successivo, come
 * pll_phase dopo PLL_Update. Riportare entrambi all'istante del campione.
 * L'angolo di Park I/f e' troncato allo stesso indice LUT dell'ADC. */
static void Obs_Rotor(const volatile ObsBank_t *bank, ObsSummary_t *r)
    {
    int64_t id_rot = 0, iq_rot = 0, id_if = 0, iq_if = 0;
    int32_t sum_cos = 0, sum_sin = 0;
    for (uint32_t i = 0U; i < OBS_N; ++i)
        {
        const ObsPoint_t p = bank->point[i];
        if (p.step <= 0) return;
        const uint32_t rotor_next = p.phase - 0x40000000U;
        const uint32_t theta = rotor_next - (uint32_t)p.step + OBS_LAG40_PHASE;
        const uint32_t applied = rotor_next + p.delta - M3_STEP_40HZ;
        const uint32_t rot = Obs_Lut(theta);
        const uint32_t cmd = (uint32_t)(((uint64_t)applied * LUT_SIZE) >> 32);
        const uint32_t diff = Obs_Lut(applied - theta);
        const int32_t cr = cos_lut_q15[rot], sr = Obs_Sin(rot);
        const int32_t ci = cos_lut_q15[cmd], si = Obs_Sin(cmd);
        const int64_t a = p.ia, b = p.ib;
        id_rot += a * cr + b * sr;
        iq_rot += b * cr - a * sr;
        id_if  += a * ci + b * si;
        iq_if  += b * ci - a * si;
        sum_cos += cos_lut_q15[diff];
        sum_sin += Obs_Sin(diff);
        }
    (void)OL_Polar(sum_cos, sum_sin, &r->delta_corr);
    r->id_rot = Obs_CurrentMean(id_rot);
    r->iq_rot = Obs_CurrentMean(iq_rot);
    r->id_if = Obs_CurrentMean(id_if);
    r->iq_if = Obs_CurrentMean(iq_if);
    r->rotor_ok = true;
    }

static ObsSummary_t Obs_Analyze(const volatile ObsBank_t *bank)
    {
    ObsSummary_t r = {0};
    r.high = bank->high;
    r.low = bank->low;
    uint32_t previous = bank->phase_start;
    int64_t advance = 0;
    int32_t slow = INT32_MAX;
    int32_t fast = INT32_MIN;
    int32_t sum_cos = 0;
    int32_t sum_sin = 0;
    int64_t in_phase = 0;
    int64_t sync_d = 0;
    int64_t sync_q = 0;
    uint64_t power = 0U;
    for (uint32_t i = 0U; i < OBS_N; ++i)
        {
        const ObsPoint_t p = bank->point[i];
        if ((p.a == INT16_MIN) || (p.b == INT16_MIN))
            {
            r.range_error = true;
            return r;
            }
        /* Differenza con segno modulo 2^32. La PLL e' limitata a 100 Hz. */
        const int32_t diff = (int32_t)(p.phase - previous);
        previous = p.phase;
        advance += diff;
        if (diff < slow) slow = diff;
        if (diff > fast) fast = diff;
        if (p.step < 0) ++r.negative;
        const uint32_t idx = Obs_Lut(p.delta);
        sum_cos += cos_lut_q15[idx];
        sum_sin += Obs_Sin(idx);
        /* La PLL confronta la BEMF con phase0 prima di integrare il passo.
         * Ricostruzione dell'angolo I/f dal delta memorizzato nello stesso tick. */
        const uint32_t before = Obs_Lut(p.phase - (uint32_t)p.step);
        const uint32_t rotor = (p.step >= 0) ? p.phase - 0x40000000U : p.phase + 0x40000000U;
        const uint32_t cmd = Obs_Lut(rotor + p.delta);
        const int64_t a = p.a;
        const int64_t b = p.b;
        power += (uint64_t)(a * a + b * b);
        in_phase += a * cos_lut_q15[before] + b * Obs_Sin(before);
        sync_d += a * cos_lut_q15[cmd] + b * Obs_Sin(cmd);
        sync_q += b * cos_lut_q15[cmd] - a * Obs_Sin(cmd);
        }
    r.freq = Obs_Frequency(advance, 10000);
    r.fmin = Obs_Frequency(slow, 10000 * OBS_N);
    r.fmax = Obs_Frequency(fast, 10000 * OBS_N);
    /* In I/f il limite di tensione e i limiti sugli ADC tengono le
     * componenti filtrate entro 32767. Ridurre prima di elevare al quadrato. */
    const int64_t scale = (int64_t)OBS_N * 32767;
    const int64_t d = sync_d / scale;
    const int64_t q = sync_q / scale;
    r.rms = (int)ISqrt32((uint32_t)(power / OBS_N));
    r.fundamental = (int)ISqrt32((uint32_t)(d * d + q * q));
    if (r.rms)
        {
        const int64_t denom = scale * r.rms;
        r.align = (int)((100 * in_phase + ((in_phase < 0) ? -denom / 2 : denom / 2)) / denom);
        if (r.align > 100) r.align = 100;
        if (r.align < -100) r.align = -100;
        }
    /* Direzione non definita se il vettore medio e' quasi nullo.
     * Solo la soglia di visualizzazione, mai un criterio di aggancio. */
    const int64_t strength = (int64_t)sum_cos * sum_cos + (int64_t)sum_sin * sum_sin;
    r.angle_ok = r.rms && (strength >= scale * scale / 4);
    if (r.angle_ok)
        {
        (void)OL_Polar(sum_cos, sum_sin, &r.delta);
        for (uint32_t i = 0U; i < OBS_N; ++i)
            {
            int diff = (int)Obs_Lut(bank->point[i].delta) - r.delta;
            if (diff > 1800) diff -= 3600;
            if (diff < -1800) diff += 3600;
            if (diff < 0) diff = -diff;
            if (diff > r.dev) r.dev = diff;
            }
        }
    /* Solo criteri di visualizzazione. La PLL rimane passiva. */
    if ((run_kind == IF_REAL_KIND) && r.angle_ok && (r.freq > 0) &&
        (r.negative == 0) && (r.align > 0)) Obs_Rotor(bank, &r);
    return r;
    }

static void Obs_Report(uint32_t gen, const ObsSummary_t *summary)
    {
    if (!gen)
        {
        PRINTF("Obs100ms=WAIT No complete cruise window.\r\n");
        return;
        }
    const ObsSummary_t r = *summary;
    if (r.range_error)
        {
        PRINTF("Obs100ms=RANGE RotorEst=NA\r\n");
        return;
        }
    char number[21];
    PRINTF("Obs100ms Src=%s EndN=%s Fpll_mHz=%d Min_mHz=%d Max_mHz=%d NegN=%d\r\n",
           (run_kind == IF_DRY_KIND) ? "DRY_ADC" : "ADC",
           IF_Number(number, r.high, r.low), r.freq, r.fmin, r.fmax, r.negative);
    PRINTF("BEMF_rms_Q15=%d BEMF40_Q15=%d", r.rms, r.fundamental);
    if (r.rms) PRINTF(" AlignPct=%d", r.align);
    else PRINTF(" AlignPct=NA");
    if (r.angle_ok)
        {
        const int mag = (r.delta < 0) ? -r.delta : r.delta;
        PRINTF(" Delta_deg=%s%d.%d Dev_deg=%d.%d\r\n", (r.delta < 0) ? "-" : "",
               mag / 10, mag % 10, r.dev / 10, r.dev % 10);
        }
    else PRINTF(" Delta_deg=NA Dev_deg=NA\r\n");
    if (run_kind == IF_DRY_KIND) PRINTF("RotorEst=NA DRY_ADC\r\n");
    else if (!r.rotor_ok) PRINTF("RotorEst=NA Check BEMF/PLL\r\n");
    else
        {
        const int mag = (r.delta_corr < 0) ? -r.delta_corr : r.delta_corr;
        PRINTF("RotorEst N=%d Lag40_deg=4.22 DeltaCorr_deg=%s%d.%d Id_raw=%d Iq_raw=%d IFd_raw=%d IFq_raw=%d\r\n",
               (int)OBS_N, (r.delta_corr < 0) ? "-" : "", mag / 10, mag % 10,
               r.id_rot, r.iq_rot, r.id_if, r.iq_if);
        }
    }

static void IF_PreReport(IF_Precheck_t p, uint32_t stage)
    {
    if (!if_continuous) return;
    const char *result = (p.quiet == IF_CHECK_FRAMES) ? "OK" :
                         (p.n >= IF_CHECK_TIMEOUT) ? "TIMEOUT" :
                         if_stop ? "CANCEL" : (stage == RUN_PRIME) ? "WAIT" : "ABORT";
    PRINTF("Check=%s N=%d Quiet=%d Best=%d Hits800=%d\r\n", result, (int)p.n,
           (int)p.quiet, (int)p.best, (int)p.hits);
    }

/* Copia ottimistica in main. Se interviene una ISR ripete la lettura,
 * senza sospendere PWM o ADC per il calcolo delle medie o per PRINTF.
 * Se il test termina durante la copia si passa al normale report finale. */
static bool IF_RunningReport(void)
    {
    if (!IF_Kind(run_kind)) return false;
    IF_Window_t last = {0, 0, 0, 0U};
    ObsSummary_t summary = {0};
    uint32_t gen;
    uint32_t frame, n, high, step, vmax, sat, ready, prime, peak;
    IF_Precheck_t pre;
    uint32_t active, masked, stage, remaining;
    int32_t ref;
    /* Leggere il blocco pubblicato prima di qualsiasi trasmissione.
     * Se viene pubblicato il successivo, ricominciare a IRQ attivi. */
    do
        {
        gen = obs_generation;
        if (gen) summary = Obs_Analyze(&run_diag.obs_bank[(gen - 1U) & 1U]);

        do
            {
            frame = m2_frame;
            n = if_samples;
            if (trip || !(live || enable_request || (foc_mode == IF_DRY_MODE))) return false;
            high = if_high;
            active = live;
            masked = (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == OC_BITS);
            stage = run_stage;
            prime = run_prime;
            pre = if_pre;
            if (if_continuous && (stage == RUN_PRIME))
                prime += IF_CHECK_FRAMES - pre.quiet;
            remaining = if_left;
            ref = if_ref;
            step = if_step;
            peak = live_peak;
            vmax = if_vmax_sq;
            sat = if_sat;
            ready = if_filled;
            if (ready) last = if_windows[(if_slot + IF_WINDOWS - 1U) % IF_WINDOWS];
            }
        while ((frame != m2_frame) || (n != if_samples) || trip);
        }
    while (gen != obs_generation);
    char number[21];
    PRINTF("\r\nRun=%d Live=%d Mask=%d Fault=0 Stage=%d Dry=%d N=%s Pre=%d StopN=%d\r\n",
           (int)run_kind, (int)active, (int)masked, (int)stage, (int)(run_kind == IF_DRY_KIND),
           IF_Number(number, high, n), (int)prime, (int)remaining);
    IF_PreReport(pre, stage);
    PRINTF("Id_ref=%d Fcmd_mHz=%d Peak=%d Vmax_Q15=%d Sat=%u\r\n", (int)ref,
           (int)(((uint64_t)step * 40000U) / M3_STEP_40HZ), (int)peak,
           (int)ISqrt32(vmax), (unsigned)sat);
    if (ready)
        PRINTF("Last100ms Id_ref=%d Id_avg=%d Iq_avg=%d Sat=%d\r\n",
               End_Mean(last.ref, M3_WINDOW), End_Mean(last.d, M3_WINDOW),
               End_Mean(last.q, M3_WINDOW), (int)last.sat);
    Obs_Report(gen, &summary);
    H36_Report();
    Shadow32_Report();
    return true;
    }

static void IF_Report(uint32_t kind)
    {
    char number[21];
    PRINTF("IF Dry=%d N=%s Target=%d Fcmd_mHz=%d Vmax_Q15=%d Sat=%u Continuous=%d\r\n",
           (int)(kind == IF_DRY_KIND), IF_Number(number, if_high, if_samples), IF_CURRENT_RAW,
           (int)(((uint64_t)if_step * 40000U) / M3_STEP_40HZ),
           (int)ISqrt32(if_vmax_sq), (unsigned)if_sat, (int)if_continuous);
    IF_PreReport(if_pre, run_stage);
#if L36C_TIMING
    if (prime37_n)
        PRINTF("Prime37 N=%u FirstIn=%d FirstEnd=%d LastIn=%d LastEnd=%d Unit=ticks\r\n",
               (unsigned)prime37_n,(int)prime37_first.enter,(int)prime37_first.end,
               (int)prime37_last.enter,(int)prime37_last.end);
#endif
    /* Uscite ormai mascherate, il banco resta stabile. */
    const uint32_t gen = obs_generation;
    ObsSummary_t summary = {0};
    if (gen) summary = Obs_Analyze(&run_diag.obs_bank[(gen - 1U) & 1U]);
    Obs_Report(gen, &summary);
    H36_Report();
    Shadow32_Report();
    /* Le ultime 16 finestre in ordine temporale, inclusa l'eventuale parziale. */
    const uint32_t partial = if_pos ? 1U : 0U;
    const uint32_t used = (if_filled < IF_WINDOWS) ? if_filled + partial : IF_WINDOWS;
    const uint32_t first = (if_slot + partial + IF_WINDOWS - used) % IF_WINDOWS;
    for (uint32_t i = 0U; i < used; ++i)
        {
        const volatile IF_Window_t *w = &if_windows[(first + i) % IF_WINDOWS];
        const int count = (int)((partial && (i + 1U == used)) ? if_pos : M3_WINDOW);
        PRINTF("IFwin=%d N=%d Id_ref=%d Id_avg=%d Iq_avg=%d Sat=%d\r\n",
               (int)i + 1, count, End_Mean(w->ref, count), End_Mean(w->d, count),
               End_Mean(w->q, count), (int)w->sat);
        }
    }

static void Output_Status(bool acknowledge)
    {
    if (foc_mode == NOISE_MODE)
        {
        PRINTF("\r\nNoise=BUSY N=%d Read n 0 after 1.2 s.\r\n", (int)live_frames);
        return;
        }
    if (IF_RunningReport()) return;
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
    const uint32_t frames = live_frames;
    int pu = (int)run_u;
    int pv = (int)run_v;
    int pw = (int)run_w;
    int signs = (int)run_signs;
    int avg = (int)avg_signs;
    int ready = (int)Live_Ready();
    int u = trip_u;
    int v = trip_v;
    int w = trip_w;
    const bool frozen = !live && !enable_request && (foc_mode != IF_DRY_MODE);
    const int code = (int)timing_code;
    const int at = (int)timing_state;
    const int expected = (int)timing_expected;
    const int received = (int)timing_adc;
    int quiet = (int)quiet_count;
    const uint32_t start = m2_frame;
    uint32_t elapsed = 0U;
    bool cleared = acknowledge && fault && Fault_Acknowledge();
    EnableGlobalIRQ(key);
    if (acknowledge && fault && !cleared) cleared = Fault_WaitAck(&quiet, &elapsed, start);
    const int hard = (int)reset_required;
    const int best = (int)quiet_best;
    const int hits = (int)quiet_hits;
    const int gaps = (int)quiet_gaps;
    const int qpeak = (int)quiet_peak;
    PRINTF("\r\nLive=%d Mask=%d Fault=%d Limit=%d Peak=%d U=%d V=%d W=%d\r\n", active, masked, fault, (int)OC_PHASE_LIMIT_RAW, peak, u, v, w);
    if (!IF_Kind((uint32_t)kind) && (kind != (int)LISTEN_KIND) && (kind != (int)NOISE_KIND)) PRINTF("EndPeak=%d EndN=%d PeakFrame=%d\r\n", end_peak, end_count, peak_frame);
    /* Il main avvia ogni nuova prova. Finche' e' qui, a uscite ferme
     * i totali sono immutabili, senza sospendere le ISR per le radici. */
    if (frozen && (end_count > 0))
        {
        PRINTF("EndRmsU=%d EndRmsV=%d EndRmsW=%d\r\n", End_Rms(ol_sq_u, (uint32_t)end_count), End_Rms(ol_sq_v, (uint32_t)end_count), End_Rms(ol_sq_w, (uint32_t)end_count));
        PRINTF("OverU=%d OverV=%d OverW=%d OverLimit=%d\r\n", (int)ol_over_u, (int)ol_over_v, (int)ol_over_w, (int)LIVE_ENTRY_MAX);
        PRINTF("MaxSeqU=%d MaxSeqV=%d MaxSeqW=%d\r\n", (int)ol_max_seq_u, (int)ol_max_seq_v, (int)ol_max_seq_w);
        PRINTF("EndMaxU=%d EndMaxV=%d EndMaxW=%d IdAvg=%d IqAvg=%d\r\n", (int)ol_max_u, (int)ol_max_v, (int)ol_max_w, End_Mean(ol_sum_d, end_count), End_Mean(ol_sum_q, end_count));
        }
    char number[21];
    uint32_t high = IF_Kind((uint32_t)kind) ? if_high : 0U;
    if (high && (if_samples < frames)) --high;
    if (kind == (int)NOISE_KIND)
        PRINTF("Run=10 Stage=%d Frames=%d Ready=0\r\n", stage, (int)frames);
    else PRINTF("Run=%d Stage=%d Frames=%s MaxU=%d MaxV=%d MaxW=%d Signs=%d AvgSigns=%d Ready=%d\r\n",
           command_id, stage, IF_Number(number, high, frames), pu, pv, pw, signs, avg, ready);
    PRINTF("Timing=%d At=%d Frame=%d ADC=%d\r\n", code, at, expected, received);
    if (kind == (int)NOISE_KIND) Noise_Report(frames);
    else if (frozen && IF_Kind((uint32_t)kind)) IF_Report((uint32_t)kind);
    else if (frozen && (kind != 0) && (kind != (int)LISTEN_KIND))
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
        PRINTF("AckFrames=%d QuietBest=%d Hits800=%d Gaps=%d QuietPeak=%d\r\n",
               (int)elapsed, best, hits, gaps, qpeak);
        if (cleared && !trip) PRINTF("PWM masked. Wait 50 ms before x 2, x 4, x 5 or x 8. New x 2 required for x 3, x 6 or x 7.\r\n");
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

    Obs_Collect(filtered);
    if (shadow32_state == S32_RUN && !shadow32_cancel)
        Shadow32_Publish(frame, filtered);
    if (observer_m3) ++m3_observed;
    observer_ready = 0U;
    }

/* Unico punto di apertura. Il valore neutro e' stato scritto e ricaricato
 * per due periodi. Inibire la preemption durante la modifica della maschera. */
static inline void Live_Begin(void)
    {
    uint32_t key = DisableGlobalIRQ();
    if (trip || !enable_request || foc_mode || !Live_Settings() || (run_stage != RUN_PRIME) || (valid_frames < 1000U) || ((run_kind != 2U) && (run_kind != 3U) && (run_kind != 4U) && (run_kind != LISTEN_KIND) && (run_kind != IF_REAL_KIND)))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        EnableGlobalIRQ(key);
        return;
        }
    if ((run_kind == IF_REAL_KIND) && (!if_continuous || if_stop ||
        (if_pre.quiet != IF_CHECK_FRAMES) || (if_pre.n < IF_CHECK_FRAMES) || (if_pre.n > IF_CHECK_TIMEOUT)))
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
    run_stage = (run_kind == LISTEN_KIND) ? RUN_LISTEN :
                ((run_kind == IF_REAL_KIND) ? RUN_IF : RUN_OPEN);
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
        if (run_kind == IF_DRY_KIND && h36.dry && h36.state == H36_DONE &&
            h36.check == H36_CHECK_N && h36.up == H36_RAMP && h36.full == H36_HOLD &&
            h36.back == H36_RAMP && !h36.weight && !h36.sat && !h36.reason)
            h36_dry_ok = 1U;
        run_stage = RUN_DONE;
        valid_frames = 0U;
        run_stamp = m2_frame;
        run_permit = ((run_kind == 2U) && run_qualified) ? 1U : 0U;
        }
    EnableGlobalIRQ(key);
    }

/* I/f usa il PI completo con limite vettoriale assoluto e anti-windup.
 * Il limite di M3 era invece una correzione intorno alla tensione OL. */
static inline bool IF_Limit(int32_t *d, int32_t *q)
    {
    const uint32_t norm2 = (uint32_t)(*d * *d) + (uint32_t)(*q * *q);
    if (norm2 <= (uint32_t)IF_VOLTAGE_Q15 * IF_VOLTAGE_Q15) return false;
    uint32_t norm = ISqrt32(norm2);
    if (norm * norm < norm2) ++norm;
    const int32_t scale = (int32_t)(((uint32_t)IF_VOLTAGE_Q15 << 15) / norm);
    const int32_t ds = (*d * scale) / 32768;
    const int32_t qs = (*q * scale) / 32768;
    if_pi_d.integral += (ds - *d) * 32768;
    if_pi_q.integral += (qs - *q) * 32768;
    *d = ds;
    *q = qs;
    return true;
    }

/* Solo I/f. Integratori azzerati in IF_Reset. E' lo stesso ordine del
 * PI generico: integra, somma P, shift aritmetico, limita il vettore,
 * riporta nell'integrale la differenza tra tensione applicata e richiesta.
 * Al termine di ogni campione, anche dopo anti-windup,
 * I = Vlim * 32768 + resto[0..32767] - Kp*errore.
 * Quindi |I| <= 1513*32768 + 32767 + 2703*18000 < 100000000.
 * Al tick successivo |I + Ki*e + Kp*e| <= 149140000, |Vreq| <= 4552.
 * Il clamp del PI generico a +/-32767 non puo' intervenire. Anche
 * norma al quadrato, scala e correzione rientrano in int32_t.
 * Verifica preventiva per entrambi gli assi prima di aggiornare lo stato. */
#if PI_KP_Q30 != 2703 || PI_KI_TS_Q30 != 27 || PI_OUT_SHIFT != 15 || IF_VOLTAGE_Q15 != 1513
#error "L36e: verificare gli intervalli del PI I/f"
#endif
static inline bool IF_Pair(int32_t ref, int32_t d, int32_t q, int32_t *vd, int32_t *vq)
    {
    const int32_t id = if_pi_d.integral, iq = if_pi_q.integral;
    if ((uint32_t)ref > IF_CURRENT_RAW ||
        (uint32_t)d + 16500U > 33000U || (uint32_t)q + 18000U > 36000U ||
        (uint32_t)id + 100000000U > 200000000U ||
        (uint32_t)iq + 100000000U > 200000000U) return false;
    const int32_t ed = ref-d, eq = -q;
    const int32_t nd = id + PI_KI_TS_Q30*ed;
    const int32_t nq = iq + PI_KI_TS_Q30*eq;
    if_pi_d.integral = nd;
    if_pi_q.integral = nq;
    *vd = (nd + PI_KP_Q30*ed) >> PI_OUT_SHIFT;
    *vq = (nq + PI_KP_Q30*eq) >> PI_OUT_SHIFT;
    return true;
    }

static void H36_Fail(uint32_t why)
    {
    h36.reason = why;
    Trip_Stop(TRIP_HANDOVER, current_u_raw, current_v_raw, current_w_raw);
    }

/* Q15 con lo stesso arrotondamento di Obs_Lut. Nessuna divisione o
 * chiamata esterna nel calcolo dell'indice in entrambe le interrupt. */
#if defined(__GNUC__)
__attribute__((always_inline))
#endif
static inline BL_Vector_t H36_Rotate(BL_Vector_t v, uint32_t phase)
    {
    uint32_t i = (uint32_t)(((uint64_t)phase * LUT_SIZE + 0x80000000ULL) >> 32);
    if (i == LUT_SIZE) i = 0U;
    const int32_t c = cos_lut_q15[i];
    const int32_t s = cos_lut_q15[(i < 900U) ? i+2700U : i-900U];
    return (BL_Vector_t){(v.alpha*c - v.beta*s) >> 15,
                         (v.alpha*s + v.beta*c) >> 15};
    }

/* ADC n. In REAL, PLL predetto a n. In DRY si compongono le due rotazioni.
 * I dati non comandano l'inverter qui. VAL1 convalida anche il frame.
 * Al primo campione il precarico I = seed*32768 - Kp*err viene
 * suddiviso fra ADC e PWM: la parte dipendente dalla tensione si
 * aggiunge solo in PWM, dopo la verifica della stima rotorica.
 *
 * Il PI H36 si interrompe alla prima saturazione. Con |err| <= 18000
 * e 900 tick, |I| + |P| <= 1516*32768 + (2*2703 + 900*27)*18000
 * < 585 milioni. L'intervallo e' verificato anche prima delle somme.
 * I PI continui I/f hanno limiti distinti, vedere IF_Pair. */
#if PI_KP_Q30 != 2703 || PI_KI_TS_Q30 != 27 || PI_OUT_SHIFT != 15 || (2U*H36_RAMP + H36_HOLD > 900U) || IF_VOLTAGE_Q15 > 1513
#error "L36b: ricalcolare i limiti del PI breve"
#endif
#if defined(__GNUC__)
__attribute__((noinline))
#endif
static void H36_Prepare(uint32_t n, int32_t d, int32_t q)
    {
    const BL_Vector_t m = h36.dry ?
        H36_Rotate((BL_Vector_t){d,q},H36_SIM_DELTA) :
        H36_Rotate((BL_Vector_t){current_alpha_raw,current_beta_raw},
                   0x40000000U-pll_phase-OBS_LAG40_PHASE);
    const int32_t ed = h36.id - m.alpha, eq = h36.iq - m.beta;
    if ((uint32_t)ed+18000U > 36000U || (uint32_t)eq+18000U > 36000U)
        { H36_Fail(H36_STATE); return; }
    const int32_t pd = PI_KP_Q30*ed, pq = PI_KP_Q30*eq;
    int32_t id, iq;
    if (!h36.up)
        {
        id = -pd;
        iq = -pq;
        }
    else
        {
        id = h36_work.id;
        iq = h36_work.iq;
        if ((uint32_t)id+800000000U > 1600000000U || (uint32_t)iq+800000000U > 1600000000U)
            { H36_Fail(H36_VOLTAGE); return; }
        id += PI_KI_TS_Q30*ed;
        iq += PI_KI_TS_Q30*eq;
        }
    h36_work.id = id;
    h36_work.iq = iq;
    h36_work.vd = (id+pd) >> PI_OUT_SHIFT;
    h36_work.vq = (iq+pq) >> PI_OUT_SHIFT;
    h36_work.d = m.alpha;
    h36_work.q = m.beta;
    h36_work.tag = n;
    }

/* Il controllo usa il PLL gia' aggiornato dal PWM sul campione n-1.
 * pll_phase predice n. Il comando andra' al ponte a n+2. Confrontare
 * nello stesso riferimento, prima della Park inversa I/f e della SVPWM.
 * La proiezione della BEMF usa invece l'angolo del campione n-1. */
#if defined(__GNUC__)
__attribute__((noinline))
#endif
static void H36_Sample(int32_t d, int32_t q)
    {
    if (if_stop)
        {
        h36.cancel = 1U;
        if (!h36.weight) { h36.state = H36_CANCEL; return; }
        h36.state = H36_BACK;
        }
    if (h36.state == H36_WAIT)
        {
        if (!obs_generation)
            {
            if (if_samples-1U > IF_CRUISE + 2U*M3_WINDOW) H36_Fail(H36_STATE);
            return;
            }
        h36.state = H36_CHECK;
        }
    const bool dry = h36.dry != 0U;
    if (if_left || !if_continuous || if_profile != IF_CRUISE ||
        if_step != M3_STEP_40HZ || if_ref != IF_CURRENT_RAW || run_stage != RUN_IF ||
        enable_request || shadow32_state != S32_IDLE ||
        (dry ? (live || run_kind != IF_DRY_KIND || foc_mode != IF_DRY_MODE)
             : (!live || run_kind != IF_REAL_KIND || foc_mode || !h36_dry_ok)))
        { H36_Fail(H36_STATE); return; }

    const uint32_t cmd = voltage_phase - M3_STEP_40HZ;
    const uint32_t step = dry ? M3_STEP_40HZ : (uint32_t)pll_phase_step;
    if (step < M3_STEP_40HZ*9U/10U || step > M3_STEP_40HZ*11U/10U)
        { H36_Fail(H36_SPEED); return; }
    const uint32_t ph = dry ? cmd-H36_SIM_DELTA+0x40000000U-OBS_LAG40_PHASE : pll_phase;
    BL_Vector_t emf = {bemf_alpha_filtered_q15, bemf_beta_filtered_q15};
    if (dry) emf = H36_Rotate((BL_Vector_t){750,0}, ph-step);
    if ((uint32_t)emf.alpha + 2048U > 4096U || (uint32_t)emf.beta + 2048U > 4096U)
        { H36_Fail(H36_EMF); return; }
    const BL_Vector_t detector = H36_Rotate(emf, step-ph);
    if (detector.alpha < 300 || detector.alpha > 1200 ||
        detector.beta < -320 || detector.beta > 320)
        { H36_Fail(H36_EMF); return; }
    const uint32_t rotor = ph - 0x40000000U + OBS_LAG40_PHASE;
    const int32_t delta = (int32_t)(cmd-rotor);
    if (delta < -(int32_t)(H36_DEG*4U) || delta > (int32_t)(H36_DEG*20U))
        { H36_Fail(H36_PHASE); return; }

    if (h36.state == H36_CHECK)
        {
        /* Somma in unita' 2^-24 giri. La banda sopra esclude il wrap. */
        h36.sum_delta += delta / 256;
        h36.sum_d += d;
        h36.sum_q += q;
        h36.emf_sum += detector.alpha;
        h36.err_sum += detector.beta;
        if (++h36.check < H36_CHECK_N) return;
        const int32_t avg = End_Mean(h36.sum_delta,H36_CHECK_N)*256;
        const int32_t md = End_Mean(h36.sum_d,H36_CHECK_N);
        const int32_t mq = End_Mean(h36.sum_q,H36_CHECK_N);
        const int32_t e = End_Mean(h36.emf_sum,H36_CHECK_N);
        const int32_t er = End_Mean(h36.err_sum,H36_CHECK_N);
        if (avg < (int32_t)(H36_DEG*2U) || avg > (int32_t)(H36_DEG*15U) ||
            e < 500 || e > 1000 || er < -80 || er > 80 ||
            md < 1300 || md > 1700 || mq < -150 || mq > 150)
            { H36_Fail(H36_MEAN); return; }
        /* Congelare la proiezione della consegna. Nessun gradino di coppia. */
        const BL_Vector_t ref = H36_Rotate((BL_Vector_t){IF_CURRENT_RAW,0},(uint32_t)avg);
        h36.sum_delta = avg; /* Ora memorizza la media in unita' di fase. */
        h36.id = ref.alpha;
        h36.iq = ref.beta;
        h36_work.tag = live_frames; /* Il primo PI deve pubblicare n+1, anche al riporto. */
        h37.armed = 1U; /* Memorizza il riferimento I/f di questo periodo. */
        h36.state = H36_IN;
        return;
        }

    const int32_t base = h36.sum_delta;
    if (Peak3(delta-base,0,0) > H36_DEG*6U)
        { H36_Fail(H36_PHASE); return; }
    const uint32_t diff = cmd + 2U*M3_STEP_40HZ - (rotor + 2U*step);
    /* ADC ha gia' pubblicato n, ma live_frames non e' ancora avanzato.
     * Invalidare il posto anche al riporto del contatore. */
    if (h36_work.tag != live_frames)
        { H36_Fail(H36_FRAME); return; }
    h36_work.tag = live_frames-1U;
    const BL_Vector_t nominal = {if_vd,if_vq};
    const bool first = h36.up == 0U;
    int32_t vd, vq;
    if (first)
        {
        const BL_Vector_t seed = H36_Rotate(nominal,diff);
        vd = seed.alpha;
        vq = seed.beta;
        h36_work.id += vd*32768;
        h36_work.iq += vq*32768;
        }
    else
        {
        vd = h36_work.vd;
        vq = h36_work.vq;
        }
    /* Primo esperimento: la saturazione del PI rotorico interrompe la prova. */
    if (vd*vd + vq*vq > IF_VOLTAGE_Q15*IF_VOLTAGE_Q15)
        { ++h36.sat; H36_Fail(H36_VOLTAGE); return; }
    const BL_Vector_t foc = H36_Rotate((BL_Vector_t){vd,vq},0U-diff);
    const int32_t dd = foc.alpha-nominal.alpha, dq = foc.beta-nominal.beta;
    const uint32_t distance = Peak3(dd,dq,0);
    if (first) h36.first = distance;
    if (distance > h36.worst) h36.worst = distance;
    if (distance > 160U || (first && distance > 6U))
        { H36_Fail(H36_DIFF); return; }

    uint32_t w = h36.weight;
    if (h36.state == H36_IN && w < H36_RAMP && h36.up == w)
        {
        ++h36.up;
        if (++w == H36_RAMP) h36.state = H36_FULL;
        }
    else if (h36.state == H36_FULL && w == H36_RAMP && h36.full < H36_HOLD)
        {
        h36.d_full += h36_work.d;
        h36.q_full += h36_work.q;
        if (++h36.full == H36_HOLD) h36.state = H36_BACK;
        }
    else if (h36.state == H36_BACK && w && w <= H36_RAMP && h36.back < H36_RAMP)
        {
        ++h36.back;
        if (--w == 0U)
            {
            h36.state = h36.cancel ? H36_CANCEL : H36_DONE;
            if_stop = 1U;
            }
        }
    else { H36_Fail(H36_STATE); return; }
    h36.weight = w;
    const int32_t mix_d = nominal.alpha + (dd*(int32_t)w)/(int32_t)H36_RAMP;
    const int32_t mix_q = nominal.beta  + (dq*(int32_t)w)/(int32_t)H36_RAMP;
    if (mix_d*mix_d + mix_q*mix_q > IF_VOLTAGE_Q15*IF_VOLTAGE_Q15)
        { H36_Fail(H36_VOLTAGE); return; }
    if_vd = mix_d;
    if_vq = mix_q;
    }

static inline void IF_Sample(int32_t d, int32_t q)
    {
    const uint32_t n = if_samples;
    const uint32_t slot = if_slot;
    const uint32_t pos = if_pos, left = if_left, profile = if_profile;
    if ((n != live_frames) || (!if_continuous && (n >= IF_END)) ||
        (slot >= IF_WINDOWS) || (pos >= M3_WINDOW) || (left > M3_WINDOW))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        return;
        }
    /* Solo m 6, m 7 e m 10. Modello numerico del primo ordine per esercitare entrambi
     * i PI. I campioni fisici restano separati e alimentano le protezioni.
     * Nessuna stima della dinamica meccanica o del funzionamento del ponte. */
    if (run_kind == IF_DRY_KIND)
        {
        if (live || enable_request || (foc_mode != IF_DRY_MODE))
            {
            Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
            return;
            }
        const int32_t prev_d = if_model_d, prev_q = if_model_q;
        const int32_t load_q = ((profile >= 10000U) && (profile < 12000U)) ? 100 : 0;
        d = prev_d + (4 * if_vd - prev_d) / 8;
        q = prev_q + (4 * if_vq - prev_q - load_q) / 8;
        if_model_d = d;
        if_model_q = q;
        }
    const int32_t ref = left ?
        (int32_t)((left - 1U) * (uint32_t)if_stop_from / M3_WINDOW) :
        IF_Reference(profile);
    if_ref = ref;
    int32_t vd, vq;
    if (!IF_Pair(ref,d,q,&vd,&vq))
        {
        Trip_Stop(TRIP_CONTROL,current_u_raw,current_v_raw,current_w_raw);
        return;
        }
    const bool limited = IF_Limit(&vd, &vq);
    if (limited)
        {
        if (if_sat != UINT32_MAX) ++if_sat;
        ++if_streak;
        }
    const uint32_t norm2 = (uint32_t)(vd * vd + vq * vq);
    /* Un singolo LSB di arrotondamento dopo l'anti-windup non chiude
     * l'episodio. Contiamo solo i tagli, azzeriamo 8 Q15 sotto il limite. */
    if (!limited && (norm2 < (uint32_t)(IF_VOLTAGE_Q15 - 8) * (IF_VOLTAGE_Q15 - 8)))
        if_streak = 0U;
    if (norm2 > if_vmax_sq) if_vmax_sq = norm2;
    if_vd = vd;
    if_vq = vq;
    const uint32_t hstate = h36.state;
    if (hstate >= H36_IN && hstate <= H36_BACK)
        {
        H36_Prepare(n,d,q);
        if (trip) return;
        }
    if_samples = n + 1U;
    if (n == UINT32_MAX) ++if_high;

    volatile IF_Window_t *w = &if_windows[slot];
    if (pos == 0U)
        {
        w->d = d;
        w->q = q;
        w->ref = ref;
        w->sat = limited ? 1U : 0U;
        }
    else
        {
        w->d += d;
        w->q += q;
        w->ref += ref;
        if (limited) ++w->sat;
        }
    if_pos = pos + 1U;
    if (if_streak >= M3_SAT_MAX)
        {
        Trip_Stop(TRIP_IF_SAT, current_u_raw, current_v_raw, current_w_raw);
        return;
        }
    if (pos + 1U == M3_WINDOW)
        {
        if_pos = 0U;
        if_slot = (slot + 1U) % IF_WINDOWS;
        if (if_filled < IF_WINDOWS) ++if_filled;
        /* Verifica del vettore medio a fine allineamento e in marcia.
         * Puo' rilevare feedback assente, non la perdita di sincronismo. */
        if ((profile >= IF_ALIGN - 1U) && !left)
            {
            const int32_t err = w->ref - w->d;
            const int32_t tol = (int32_t)M3_WINDOW * IF_ERR_RAW;
            if ((err > tol) || (err < -tol) || (w->q > tol) || (w->q < -tol))
                Trip_Stop(TRIP_IF_TRACK, current_u_raw, current_v_raw, current_w_raw);
            }
        }
    }

/* PWM ancora mascherati. I primi due tick caricano il neutro.
 * Poi si controlla un campione ADC fresco per tick, incluso l'ultimo
 * prima dello sblocco. Un rifiuto non accoda tentativi successivi. */
static inline void IF_Prime(bool dry)
    {
    if (if_stop)
        {
        if (h36.state == H36_WAIT) h36.state = H36_CANCEL;
        enable_request = 0U;
        if (dry) foc_mode = 0U;
        Live_End();
        return;
        }
    if (run_prime)
        {
        --run_prime;
        return;
        }
    if (if_continuous)
        {
        /* La ISR PWM ha gia' verificato maschera e freschezza ADC.
         * Un disturbo azzera la sequenza, mai il tempo totale di attesa. */
        ++if_pre.n;
        if (Peak3(current_u_raw, current_v_raw, current_w_raw) >= REARM_MAX_RAW)
            {
            if_pre.quiet = 0U;
            ++if_pre.hits;
            }
        else
            {
            ++if_pre.quiet;
            if (if_pre.quiet > if_pre.best) if_pre.best = if_pre.quiet;
            }
        /* Anche il campione 20000 puo' completare la finestra. */
        if (if_pre.quiet < IF_CHECK_FRAMES)
            {
            if (if_pre.n >= IF_CHECK_TIMEOUT)
                Trip_Stop(TRIP_IF_PRECHECK, current_u_raw, current_v_raw, current_w_raw);
            return;
            }
        }
    if (dry) run_stage = RUN_IF;
    else Live_Begin();
    }

/* Un tick PWM per ogni campione. Nessuna attivazione in m 6 o m 7. */
static inline void IF_Update(void)
    {
    const bool dry = (run_kind == IF_DRY_KIND);
    if (!Live_Settings() || enable_request ||
        (dry ? (live || (foc_mode != IF_DRY_MODE)) : (!live || foc_mode || (run_kind != IF_REAL_KIND))))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        return;
        }
    if (dry && (run_stage == RUN_PRIME))
        {
        IF_Prime(true);
        return;
        }
    if ((run_stage != RUN_IF) || (if_samples != live_frames + 1U) ||
        (!if_continuous && (live_frames >= IF_END)))
        {
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        return;
        }
    /* VAL1. L'ADC ha terminato IF_Sample(n), inclusi i limiti e la
     * pubblicazione. Il PWM non ha ancora cambiato voltage_phase, PLL
     * o dati dell'osservatore. Il vettore risultante va al duty n+2.
     * Nessuna coda. Non rieseguire la verifica su dati precedenti a x 9. */
    if (H36_Active())
        {
        if (h36_skip_published) h36_skip_published = 0U;
        else
            {
            const int32_t d = dry ? if_model_d : current_d_raw;
            const int32_t q = dry ? if_model_q : current_q_raw;
            H36_Sample(d,q);
            if (trip) return;
            }
        }
    ++live_frames;
    if (if_left)
        {
        if (--if_left) return;
        if (if_ref || (listen_count != if_pos) ||
            (!if_continuous && !if_stop &&
             ((live_frames != IF_END) || (if_step != M3_STEP_40HZ) || if_pos)))
            {
            Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
            return;
            }
        if (dry) foc_mode = 0U;
        Live_End();
        return;
        }
    /* Memorizza una sola volta il riferimento corrente. Un secondo x 1
     * non prolunga il rilascio, neppure durante la salita iniziale. */
    if (if_stop || (!if_continuous && (live_frames == IF_RELEASE)))
        {
        if (H36_Active())
            {
            /* x 1 tra ADC e PWM: finire il rientro prima del rilascio. */
            if (h36.weight) return;
            h36.state = H36_CANCEL;
            }
        if_stop_from = if_ref;
        if_left = M3_WINDOW;
        return;
        }
    if (if_profile < IF_CRUISE) ++if_profile;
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
        if (run_kind == IF_REAL_KIND) IF_Prime(false);
        else if (run_prime != 0U) --run_prime;
        else Live_Begin();
        return;
        }
    if (run_kind == IF_REAL_KIND)
        {
        IF_Update();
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

/* Nessun effetto sul comando, nessuna stampa o divisione.
 * Il primo tick salva l'ultima terna interamente I/f. Un eventuale
 * annullamento conserva il prefisso e non produce un risultato DONE. */
static inline void H37_Observe(PWM_Duties_t duty)
    {
    if (h37.armed == 1U)
        {
        h37.prev = duty;
        h37.armed = 2U;
        return;
        }
    if (h36.state == H36_CANCEL || h36.state == H36_FAIL)
        {
        h37.armed = 0U;
        return;
        }
    const uint32_t k = h37.n + 1U;
    const uint32_t step = Peak3(duty.u-h37.prev.u,duty.v-h37.prev.v,duty.w-h37.prev.w);
    h37.prev = duty;
    h37.n = k;
    if (step > h37.peak)
        {
        h37.peak = step;
        h37.peak_k = k;
        }
    if (k == 1U) h37.first = step;
    if (k == H36_RAMP+1U) h37.to_full = step;
    if (k == H36_RAMP+H36_HOLD+1U) h37.to_back = step;
    /* k=403..502: corrente misurata mentre e' attivo il duty
     * emesso dal ramo FULL ai tick 401..500. Il calcolo arriva
     * due periodi prima del corrispondente campione di corrente. */
    if (k-(H36_RAMP+3U) < H36_HOLD && !h36.cancel)
        {
        h37.d += h36_work.d;
        h37.q += h36_work.q;
        ++h37.aligned;
        }
    if (k == 2U*H36_RAMP+H36_HOLD)
        {
        h37.last = step;
        h37.armed = 0U;
        }
    }

void FLEXPWM0_SUBMODULE0_IRQHandler(void)
    {
#if L36C_TIMING
    const int16_t t36_begin = T36_CNT;
#endif
    static uint32_t phase = 0U;

    if (!scope_m3_only || (run_stage == RUN_IF) || (foc_mode == 3U) || ((run_stage == RUN_OPEN) && ((run_kind == 3U) || (run_kind == 4U)) && (live_frames == LIVE_CHECK - 1U))) GPIO_PinWrite(GPIO2, 4U, 1U);

    PWM_ClearStatusFlags(BOARD_PWM_BASEADDR, kPWM_Module_0, kPWM_CompareVal1Flag);

    const uint32_t frame = m2_frame;
    m2_frame = frame + 1U;

    const uint16_t ldok_mask = PWM_MCTRL_LDOK(kPWM_Control_Module_0 | kPWM_Control_Module_1 | kPWM_Control_Module_2);
    if (!trip && (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != (live ? 0U : OC_BITS))) Trip_Stop(TRIP_MASK, current_u_raw, current_v_raw, current_w_raw);
    const bool watching = live || enable_request || (foc_mode == NOISE_MODE) || (foc_mode == IF_DRY_MODE) || ((foc_mode == 3U) && (m3_state != TEST_WAIT));
    if (watching)
        {
        bool missing = (adc_frame != frame);
        bool busy = (((BOARD_PWM_BASEADDR)->MCTRL & ldok_mask) != 0U);
        if (missing || busy) Timing_Stop(missing ? (busy ? 8U : 1U) : 2U, frame, current_u_raw, current_v_raw, current_w_raw);
        else if (!observer_ready) Timing_Stop(11U, frame, current_u_raw, current_v_raw, current_w_raw);
        }
    if (run_permit && ((uint32_t)(m2_frame - run_stamp) >= LIVE_PERMIT_TICKS)) run_permit = 0U;
    if ((foc_mode == NOISE_MODE) && !trip)
        {
        if (live || enable_request || (run_kind != NOISE_KIND) ||
            ((run_stage != RUN_PRIME) && (run_stage != RUN_NOISE)))
            Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
        else if (live_frames >= NOISE_SAMPLES)
            {
            run_stage = RUN_DONE;
            valid_frames = 0U;
            foc_mode = 0U;
            }
        else run_stage = RUN_NOISE;
        }
    else if ((foc_mode == IF_DRY_MODE) && !trip) IF_Update();
    else if (live || enable_request) Live_Update();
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
    const bool running_if = (run_stage == RUN_IF);
    if (running_if) phase = IF_Advance(phase, if_profile);
    else if ((run_stage == RUN_PRIME) && IF_Kind(run_kind)) phase = 0U;
    else phase += phase_step;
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
    if (running_if)
        {
        vd_ref = if_vd;
        vq_ref = if_vq;
        }
    else if (enable_request || (foc_mode == IF_DRY_MODE) || (foc_mode == NOISE_MODE)) vd_ref = 0;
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

    // Inverse Park (Q15)
    int32_t valpha = (vd_ref * cos_theta - vq_ref * sin_theta) >> 15;
    int32_t vbeta = (vd_ref * sin_theta + vq_ref * cos_theta) >> 15;

    voltage_alpha_next_q15 = valpha;
    voltage_beta_next_q15 = vbeta;

    PWM_Duties_t duty = PWM_MakeDuties(valpha, vbeta);
    if (running_if && ((duty.u < 16384 - IF_VOLTAGE_Q15) || (duty.u > 16384 + IF_VOLTAGE_Q15) ||
                       (duty.v < 16384 - IF_VOLTAGE_Q15) || (duty.v > 16384 + IF_VOLTAGE_Q15) ||
                       (duty.w < 16384 - IF_VOLTAGE_Q15) || (duty.w > 16384 + IF_VOLTAGE_Q15)))
        Trip_Stop(TRIP_CONTROL, current_u_raw, current_v_raw, current_w_raw);
    if (running_if && h37.armed && !trip) H37_Observe(duty);
    if (running_if && (run_kind == IF_DRY_KIND))
        {
        /* Calcolo eseguito, ma in DRY si carica solo il neutro. */
        duty = (PWM_Duties_t){16384, 16384, 16384};
        }
    else if (foc_mode == 2U) duty = M2_Select(frame, cos_index, duty);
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
#if L36C_TIMING
    const int16_t t36_end = T36_CNT;
#endif
    if (watching && (NVIC_GetPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn) != 0U)) Timing_Stop(3U, frame, current_u_raw, current_v_raw, current_w_raw);
    if (watching && (NVIC_GetPendingIRQ(ADC0_IRQn) != 0U)) Timing_Stop(10U, frame, current_u_raw, current_v_raw, current_w_raw);
#if L36C_TIMING
    if (watching) T36_Record(t36_pwm,&t36_pmask,t36_begin,t36_end);
#endif
    if (!trip) GPIO_PinWrite(GPIO2, 4U, 0U);

    SDK_ISR_EXIT_BARRIER;
    }

void ADC0_IRQHandler(void)
    {
#if L36C_TIMING
    const int16_t t36_begin = T36_CNT;
#endif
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

    const bool running_if = (run_stage == RUN_IF);
    const bool dry_if = (foc_mode == IF_DRY_MODE) || (foc_mode == NOISE_MODE);
    if (Current_OK(raw_u, raw_v, raw_w, adc_values))
        {
        if ((adc_frame == frame) && (valid_frames != 0U) && (live || enable_request || dry_if || (foc_mode == 3U))) Timing_Stop(4U, frame, raw_u, raw_v, raw_w);
        else if (observer_in_use) Timing_Stop(9U, frame, raw_u, raw_v, raw_w);
        else if (running_if || (live && ((run_kind == LISTEN_KIND) || (run_kind == 3U)))) Listen_Check(raw_u, raw_v, raw_w);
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
    int32_t ibeta = (int32_t)(((bl_adc_product_t)(raw_v - raw_w) * INV_SQRT3_Q15) >> 15);

    // Sensorless observer
    (void)Voltage_Estimation_Update(raw_u, raw_v, raw_w);
#if BL_EXTENDED_STATS
    voltage_module_squared = (int64_t)voltage_alpha_q15 * voltage_alpha_q15 + (int64_t)voltage_beta_q15 * voltage_beta_q15;
    if (voltage_module_squared < voltage_module_min) voltage_module_min = voltage_module_squared;
    if (voltage_module_squared > voltage_module_max) voltage_module_max = voltage_module_squared;
#endif

    const bool running_m3 = (foc_mode == 3U) && (m3_state != TEST_WAIT);
    uint32_t cos_index = running_if ? m2_ref_index :
                         (running_m3 ? M3_Angle(phase_at_sample) : (uint32_t)(((uint64_t)phase_at_sample * LUT_SIZE) >> 32));
    // LUT
    uint32_t sin_index = cos_index + 2700U;
    if (sin_index >= LUT_SIZE)
        sin_index -= LUT_SIZE;

    int32_t cos_theta = cos_lut_q15[cos_index];
    int32_t sin_theta = cos_lut_q15[sin_index];

    /* Con |i| < 6000 conteggi per fase, |ialpha| <= 8000 e |ibeta| <= 6930.
     * Park: (8000+6930)*32768 < 490 milioni, senza troncamenti intermedi. */
    int32_t id = (int32_t)(((bl_adc_product_t)ialpha * cos_theta + (bl_adc_product_t)ibeta * sin_theta) >> 15);
    int32_t iq = (int32_t)((-(bl_adc_product_t)ialpha * sin_theta + (bl_adc_product_t)ibeta * cos_theta) >> 15);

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

    if (run_stage == RUN_NOISE) Noise_Sample(raw_u, raw_v, raw_w);
    else if (running_if) IF_Sample(id, iq);
    else if (running_m3)
        {
        if (live && (run_stage == RUN_M3) && (m3_state == TEST_AVG)) Entry_Sample(&entry_avg, raw_u, raw_v, raw_w, live_frames);
        else if (!live && m3_sim && (m3_state == TEST_AVG)) Sim_Sample(m3_count);
        M3_Sample(id, iq);
        }
    /* In OL reale il PWM usa il vettore nominale. M3_PrepareVoltage
     * ricalcola il centro e M3_Sample precarica entrambi gli integratori
     * al primo campione PI. Nessun dato di tracking OL serve a M3. */
    else if (run_stage == RUN_PRIME && IF_Kind(run_kind) && !live)
        {
        /* Attesa I/f con uscite mascherate. Misure, protezioni,
         * pubblicazione ADC e osservatore restano attivi. Il PI OL
         * di servizio non alimenta IF_Sample, che ha i propri PI. */
#if L36C_TIMING
        const int16_t end = T36_CNT;
        if (!prime37_n)
            {
            prime37_first.enter = t36_begin;
            prime37_first.end = end;
            }
        prime37_last.enter = t36_begin;
        prime37_last.end = end;
        ++prime37_n;
#endif
        }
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
#if L36C_TIMING
    const int16_t t36_end = T36_CNT;
#endif
    if (!trip && (frame == m2_frame) && (NVIC_GetPendingIRQ(FLEXPWM0_SUBMODULE0_IRQn) == 0U))
        {
        if (valid_frames < 20000U) ++valid_frames;
        adc_frame = frame;
        observer_ready = 1U;
        }
    else
        {
        valid_frames = 0U;
        if (live || enable_request || dry_if || running_m3) Timing_Stop((frame != m2_frame) ? 5U : 6U, frame, raw_u, raw_v, raw_w);
        }
#if L36C_TIMING
    if (running_if)
        {
        T36_Record(t36_adc,&t36_amask,t36_begin,t36_end);
        /* SIM e ADC. CNT cresce fino a VAL1. Se il PWM e' gia' pendente
         * il campione e' stato scartato e Timing ne segnala la causa. */
        const uint32_t t36_n = live_frames;
        const uint32_t t37_state = h36.state;
        if (t37_state >= H36_IN && t37_state <= H36_BACK && !trip)
            {
            ++t36_count;
            if (t36_end > t36_latest)
                {
                t36_latest = t36_end;
                t36_worst_n = t36_n;
                }
            }
        }
#endif
    g_LpadcInterruptCounter++;
    g_LpadcConversionCompletedFlag = true;

    GPIO_PinWrite(GPIO2, 0U, 0U);

    SDK_ISR_EXIT_BARRIER;
    }

/* L31. Modello elettrico isolato, nessun accesso in scrittura alle
 * periferiche. Le soglie seguenti riguardano solo il test numerico.
 * Si parte dal regime a 40 Hz. La fase vera serve solo al generatore
 * di BEMF e alla verifica, mai ai PI rotorici o al rivelatore di fase. */
#define SIM31_WARM       4000U
#define SIM31_BLEND       400U
#define SIM31_RELEASE    2000U
#define SIM31_HOLD       3000U
#define SIM31_DROP       (SIM31_WARM + SIM31_BLEND / 2U)
#define SIM31_FULL       (SIM31_WARM + SIM31_BLEND)
#define SIM31_ZERO       (SIM31_FULL + SIM31_RELEASE)
#define SIM31_STEP       (SIM31_ZERO + SIM31_HOLD)
#define SIM31_BACK       (SIM31_STEP + SIM31_HOLD)
#define SIM31_END        (SIM31_BACK + SIM31_HOLD)
#define SIM31_MEAN        500U
#define SIM31_PULSE       120
#define SIM31_QUARTER    0x40000000U
#define SIM31_OFFSET     95443718U /* 8 gradi elettrici, indicazione L30 */

typedef struct
    {
    PI_Fixed_t d, q;
    } TransferPI_t;

typedef struct
    {
    int32_t i256, filtered_i, filtered_e;
    } TransferAxis_t;

typedef struct
    {
    uint32_t n, first, mismatch, slew, locked, blend;
    int32_t id0, iq0, d[3], q[3];
    } TransferReport_t;

enum { SIM31_OK, SIM31_UNLOCK, SIM31_STATE, SIM31_LIMIT, SIM31_CONTINUITY, SIM31_TRACK };

static bool Transfer_Idle(void)
    {
    return !live && !enable_request && !foc_mode && !trip && !reset_required &&
           !m2_armed && adc_cal_valid && !adc_cal_active && !logger_active &&
           !inductance_request && !inductance_active &&
           (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == OC_BITS);
    }

/* Rotazione positiva. Park = rotazione negativa. */
static BL_Vector_t Transfer_Rotate(BL_Vector_t v, uint32_t phase)
    {
    const uint32_t index = Obs_Lut(phase);
    const int32_t c = cos_lut_q15[index], s = Obs_Sin(index);
    return (BL_Vector_t){(v.alpha * c - v.beta * s) >> 15,
                         (v.alpha * s + v.beta * c) >> 15};
    }

/* R=1/4 Q15/raw, L/Ts=5/2 Q15/raw. Eulero implicito in alfa/beta.
 * La corrente ha 8 bit frazionari. Stima e = v - Ri - L di/dt dal
 * campione arrotondato, con i due filtri della L30. Nessun uso diretto
 * della BEMF vera nel PLL. drop toglie il segnale prima del filtro finale. */
static int32_t Transfer_Plant(TransferAxis_t *p, int32_t v, int32_t emf, bool drop)
    {
    p->i256 = (10 * p->i256 + 1024 * (v - emf)) / 11;
    const int32_t i = (p->i256 + ((p->i256 < 0) ? -128 : 128)) / 256;
    const int32_t di = (BEMF_CURRENT_FILTER_K_Q15 * (i - p->filtered_i)) / 32768;
    p->filtered_i += di;
    const int32_t e = drop ? 0 : v - i / 4 - 5 * di / 2;
    p->filtered_e += (BEMF_FILTER_K_Q15 * (e - p->filtered_e)) >> 15;
    return i;
    }

/* Precarico al primo campione. PI_Fixed_Update integra prima del calcolo. */
static int32_t Transfer_AxisPI(PI_Fixed_t *pi, int32_t error, bool init, int32_t target)
    {
    if (init)
        pi->integral = (int64_t)target * (1LL << PI_OUT_SHIFT)
                     - (int64_t)(pi->kp + pi->ki_ts) * error;
    return PI_Fixed_Update(pi, error);
    }

static bool Transfer_Control(TransferPI_t *pi, BL_Vector_t ref, BL_Vector_t sample,
                             uint32_t ahead, bool init, BL_Vector_t *out)
    {
    BL_Vector_t seed = {0, 0};
    if (init) seed = Transfer_Rotate(*out, 0U - ahead);
    const int32_t d = Transfer_AxisPI(&pi->d, ref.alpha - sample.alpha, init, seed.alpha);
    const int32_t q = Transfer_AxisPI(&pi->q, ref.beta - sample.beta, init, seed.beta);
    /* Un limite raggiunto interrompe il test, senza nascondere la saturazione. */
    if (d * d + q * q > IF_VOLTAGE_Q15 * IF_VOLTAGE_Q15) return false;
    *out = Transfer_Rotate((BL_Vector_t){d, q}, ahead);
    return true;
    }

static uint32_t Transfer_Diff(PWM_Duties_t a, PWM_Duties_t b)
    {
    return Peak3(a.u - b.u, a.v - b.v, a.w - b.w);
    }

/* Esecuzione accelerata in main, IRQ sempre attivi. Una sola coda di due
 * tensioni simulate per rispettare il ritardo n -> n+2 della SVPWM. */
static int Transfer_Run(TransferReport_t *r, uint32_t loss_at)
    {
    *r = (TransferReport_t){0};
    TransferAxis_t a = {0}, b = {0};
    TransferPI_t open = {{PI_KP_Q30, PI_KI_TS_Q30, 0}, {PI_KP_Q30, PI_KI_TS_Q30, 0}};
    TransferPI_t foc = open;
    uint32_t command = 0U, phase = SIM31_QUARTER;
    uint32_t rotor = 0U - SIM31_OFFSET;
    int64_t integral = (int64_t)M3_STEP_40HZ * 32768;
    /* Condizione iniziale approssimata per il modello a regime. */
    BL_Vector_t seed = {480, 795};
    BL_Vector_t pipe[2] = {seed, Transfer_Rotate(seed, M3_STEP_40HZ)};
    PWM_Duties_t last = {16384, 16384, 16384};
    int32_t sum_d = 0, sum_q = 0;
    for (uint32_t n = 0U; n < SIM31_END; ++n)
        {
        if (!Transfer_Idle()) return SIM31_STATE;
        const BL_Vector_t e = Transfer_Rotate((BL_Vector_t){0, 750}, rotor);
        const BL_Vector_t applied = pipe[n & 1U];
        const BL_Vector_t cur = {
            Transfer_Plant(&a, applied.alpha, e.alpha, n >= loss_at),
            Transfer_Plant(&b, applied.beta, e.beta, n >= loss_at)};
        if (Peak3(cur.alpha, cur.beta, 0) >= OC_PHASE_LIMIT_RAW) return SIM31_LIMIT;
        /* PLL locale, medesimi guadagni della PLL fisica. Fase prima
         * dell'integrazione, corretta come in Obs_Rotor. */
        const BL_Vector_t proj = Transfer_Rotate((BL_Vector_t){a.filtered_e, b.filtered_e}, 0U - phase);
        const int32_t err = proj.beta;
        integral += (int64_t)PLL_KI_Q15 * err;
        int64_t step = (int64_t)PLL_KP * err + (integral >> 15);
        if (step < PLL_PHASE_STEP_MIN || step > PLL_PHASE_STEP_MAX)
            {
            step = (step < PLL_PHASE_STEP_MIN) ? PLL_PHASE_STEP_MIN : PLL_PHASE_STEP_MAX;
            integral = (step - (int64_t)PLL_KP * err) * 32768LL;
            }
        const uint32_t estimated = phase - SIM31_QUARTER + OBS_LAG40_PHASE;
        phase += (uint32_t)step;
        /* Verifica sintetica di modulo proiettato, errore e frequenza.
         * Al primo campione non valido durante il passaggio si esce. */
        const bool good = (proj.alpha >= 500) && (proj.alpha <= 1000) &&
                          (err >= -80) && (err <= 80) &&
                          (step >= M3_STEP_40HZ * 9U / 10U) && (step <= M3_STEP_40HZ * 11U / 10U);
        if (n >= SIM31_WARM && (!good || r->locked < 1000U)) return SIM31_UNLOCK;
        if (good) ++r->locked;
        else r->locked = 0U;
        BL_Vector_t out = seed;
        if (n < SIM31_FULL)
            {
            const BL_Vector_t measure = Transfer_Rotate(cur, 0U - command);
            if (!Transfer_Control(&open, (BL_Vector_t){IF_CURRENT_RAW, 0}, measure,
                                  command + 2U * M3_STEP_40HZ, n == 0U, &out)) return SIM31_LIMIT;
            }
        if (n >= SIM31_WARM)
            {
            const BL_Vector_t measure = Transfer_Rotate(cur, 0U - estimated);
            if (n == SIM31_WARM)
                {
                /* Stesso vettore fisico di riferimento al cambio di assi. */
                const BL_Vector_t entry = Transfer_Rotate((BL_Vector_t){IF_CURRENT_RAW, 0},
                                                          command - estimated);
                r->id0 = entry.alpha;
                r->iq0 = entry.beta;
                }
            const int32_t id = (n < SIM31_FULL) ? r->id0 : ((n < SIM31_ZERO) ?
                (r->id0 * (int32_t)(SIM31_ZERO - n)) / (int32_t)SIM31_RELEASE : 0);
            const int32_t iq = r->iq0 + ((n >= SIM31_STEP && n < SIM31_BACK) ? SIM31_PULSE : 0);
            BL_Vector_t next = out;
            if (!Transfer_Control(&foc, (BL_Vector_t){id, iq}, measure,
                                  estimated + 2U * (uint32_t)step, n == SIM31_WARM, &next))
                return SIM31_LIMIT;
            if (n < SIM31_FULL)
                {
                const uint32_t diff = Transfer_Diff(PWM_MakeDuties(out.alpha, out.beta),
                                                    PWM_MakeDuties(next.alpha, next.beta));
                if (n == SIM31_WARM) r->first = diff;
                if (diff > r->mismatch) r->mismatch = diff;
                /* Miscela nello stesso riferimento statorico, mai tra d/q
                 * di sistemi diversi. Ultimo campione al 100% rotorico. */
                const int32_t k = (int32_t)++r->blend;
                out.alpha += ((next.alpha - out.alpha) * k) / (int32_t)SIM31_BLEND;
                out.beta += ((next.beta - out.beta) * k) / (int32_t)SIM31_BLEND;
                }
            else out = next;
            if (n >= SIM31_ZERO)
                {
                const uint32_t pos = (n - SIM31_ZERO) % SIM31_HOLD;
                if (pos >= SIM31_HOLD - SIM31_MEAN)
                    {
                    /* Valutazione indipendente con l'angolo vero del modello. */
                    const BL_Vector_t truth = Transfer_Rotate(cur, 0U - rotor);
                    sum_d += truth.alpha;
                    sum_q += truth.beta;
                    if (pos + 1U == SIM31_HOLD)
                        {
                        const uint32_t slot = (n - SIM31_ZERO) / SIM31_HOLD;
                        r->d[slot] = End_Mean(sum_d, SIM31_MEAN);
                        r->q[slot] = End_Mean(sum_q, SIM31_MEAN);
                        sum_d = sum_q = 0;
                        }
                    }
                }
            }
        const PWM_Duties_t duty = PWM_MakeDuties(out.alpha, out.beta);
        if (n >= SIM31_WARM && n <= SIM31_FULL)
            {
            const uint32_t change = Transfer_Diff(duty, last);
            if (change > r->slew) r->slew = change;
            if (r->first > 4U || r->mismatch > 32U || r->slew > 40U) return SIM31_CONTINUITY;
            }
        last = duty;
        pipe[n & 1U] = (BL_Vector_t){(2 * duty.u - duty.v - duty.w) / 3,
                                   ((duty.v - duty.w) * INV_SQRT3_Q15) >> 15};
        /* Una volta a Id zero, il rotore si discosta dal comando I/f.
         * Dopo 450 ms lo scarto aggiuntivo e' di 162 gradi elettrici.
         * La velocita' resta imposta dall'esterno, non dalla coppia. */
        const uint32_t extra = (n >= SIM31_ZERO) ? M3_STEP_40HZ / 40U : 0U;
        rotor += M3_STEP_40HZ + extra;
        command += M3_STEP_40HZ;
        r->n = n + 1U;
        }
    for (unsigned j = 0U; j < 3U; ++j)
        {
        const int32_t expect = r->iq0 + ((j == 1U) ? SIM31_PULSE : 0);
        if (Peak3(r->d[j], r->q[j] - expect, 0) > 15U) return SIM31_TRACK;
        }
    return SIM31_OK;
    }

static void Transfer_Test(void)
    {
    if (!Transfer_Idle())
        {
        PRINTF("\r\nm 8 refused. Idle with masked PWM required.\r\n");
        return;
        }
    run_permit = 0U;
    TransferReport_t r;
    const int code = Transfer_Run(&r, UINT32_MAX);
    PRINTF("\r\nL31 DRY IF->FOC SIM 40->41 Hz. Code=%d N=%d Blend=%d First_Q15=%d DiffMax_Q15=%d SlewMax_Q15=%d\r\n",
           code, (int)r.n, (int)r.blend, (int)r.first, (int)r.mismatch, (int)r.slew);
    if (code != SIM31_OK || !Transfer_Idle())
        {
        PRINTF("Transfer=FAIL\r\n");
        return;
        }
    PRINTF("Entry Id=%d Iq=%d StepIq=+%d raw\r\n", (int)r.id0, (int)r.iq0, SIM31_PULSE);
    for (unsigned j = 0U; j < 3U; ++j)
        PRINTF("SimWin=%d Id_avg=%d Iq_avg=%d\r\n", (int)j + 1, (int)r.d[j], (int)r.q[j]);
    const int loss = Transfer_Run(&r, SIM31_DROP);
    const bool ok = loss == SIM31_UNLOCK && r.n >= SIM31_DROP && r.n < SIM31_DROP + 40U &&
                    r.blend == r.n - SIM31_WARM && Transfer_Idle();
    PRINTF("LossSim=%s At=%d Stop=%d Transfer=%s\r\n", (loss == SIM31_UNLOCK) ? "ABORT" : "FAIL",
           (int)SIM31_DROP, (int)r.n, ok ? "PASS" : "FAIL");
    }

/* L32. Il comando reale rimane quello I/f anche durante i 100 campioni
 * finali. La miscela e i tre duty di confronto esistono solo qui.
 * Nessun accesso in scrittura a PWM, PI attivi, PLL, clock o ADC. */
#if (S32_N <= SIM31_BLEND) || (S32_N * 40U != APP_DEFAULT_PWM_FREQUENCY)
#error "Controllare la finestra Shadow32"
#endif
typedef struct
    {
    TransferPI_t pi;
    BL_Vector_t ref;
    uint32_t start, first, peak, sum, mix_peak, slew, sat, bad;
    int32_t sum_d, sum_q;
    PWM_Duties_t previous;
    } Shadow32Data_t;
static Shadow32Data_t shadow32;

static bool Shadow33_Busy(void)
    {
    const uint32_t state = shadow32_state;
    return !shadow32_cancel && (state == S32_RUN || state == S33_STORED);
    }

/* Nessun comando differito. x 9 e' accettato soltanto a regime.
 * Stato e PI azzerati da IF_Reset prima di avviare questa sessione. */
static void H36_Start(void)
    {
    const uint32_t key = DisableGlobalIRQ();
    const bool ok = h36_dry_ok && h36.state == H36_IDLE && !trip &&
        !reset_required && live && !foc_mode && !enable_request &&
        run_kind == IF_REAL_KIND && run_stage == RUN_IF && if_continuous &&
        !if_stop && !if_left && if_profile == IF_CRUISE && obs_generation &&
        if_step == M3_STEP_40HZ && if_ref == IF_CURRENT_RAW && Live_Settings() &&
        shadow32_state == S32_IDLE && !((BOARD_PWM_BASEADDR)->MASK & OC_BITS);
    if (ok)
        {
        /* Se l'ADC ha gia' pubblicato n, x 9 inizia da n+1 come in L36. */
        h36_skip_published = observer_ready;
#if L36C_TIMING
        /* Il primo campione utilizzabile dipende da quale lato
         * dell'IRQ ADC e' arrivato il comando seriale. */
        t37_base = live_frames + h36_skip_published + H36_CHECK_N - 2U;
#endif
        h36.state = H36_CHECK;
        }
    EnableGlobalIRQ(key);
    if (ok) PRINTF("\r\nx 9 REAL. Check 25 ms, blend 20 ms, FOC 5 ms, back 20 ms, stop 100 ms. x 0 after 0.5 s. x -1 trip.\r\n");
    else PRINTF("\r\nx 9 refused. Need m 10 PASS this boot and x 8 at cruise without m 9. Existing run unchanged. x 1 to stop.\r\n");
    }

#if L36C_TIMING
static int T36_Convert(int ticks, int hz)
    {
    if (!hz) return ticks;
    return (int)(((int64_t)ticks*1000000000LL)/hz);
    }
#endif

static void T36_Report(void)
    {
#if defined(__OPTIMIZE_SIZE__)
    const char *opt = "SIZE";
#elif defined(__OPTIMIZE__)
    const char *opt = "ON";
#else
    const char *opt = "OFF";
#endif
#if L36C_TIMING
    const int src = (int)PWM_SRC_CLK_FREQ;
    const int lo = (int16_t)(BOARD_PWM_BASEADDR)->SM[0].INIT;
    const int hi = (int16_t)(BOARD_PWM_BASEADDR)->SM[0].VAL1;
    const int period = hi-lo+1;
    if (src <= 0 || lo >= 0 || hi <= 0)
        {
        PRINTF("T37 Invalid SrcHz=%d INIT=%d VAL1=%d\r\n",src,lo,hi);
        return;
        }
    int div = 0;
#if defined(PWM_CTRL_PRSC_MASK) && defined(PWM_CTRL_PRSC_SHIFT)
    const uint32_t ctrl = (BOARD_PWM_BASEADDR)->SM[0].CTRL;
    const unsigned prsc = (ctrl & PWM_CTRL_PRSC_MASK) >> PWM_CTRL_PRSC_SHIFT;
    if (prsc <= 7U) div = (int)(1U << prsc);
#endif
    const int hz = div ? src/div : 0;
    const int calc_hz = hz/period;
    const int expected = (int)APP_DEFAULT_PWM_FREQUENCY;
    const bool scaled = hz > 0 && calc_hz == expected;
    PRINTF("T37 Opt=%s SrcHz=%d Div=%d CntHz=%d INIT=%d VAL1=%d\r\n",
           opt,src,div,hz,lo,hi);
    PRINTF("T37 PeriodTicks=%d CalcHz=%d TargetHz=%d Unit=%s\r\n",
           period,calc_hz,expected,scaled ? "ns" : "ticks");
    if (t36_count)
        PRINTF("T37 Active=%d WorstN=%u LeftMin=%d LeftTicks=%d\r\n",
               (int)t36_count,(unsigned)t36_worst_n,T36_Convert(hi-t36_latest,scaled ? hz : 0),
               (int)(hi-t36_latest));
    /* In caso di discordanza evitare di presentare tempi in ns.
     * Div=0 indica un prescaler sconosciuto. La frequenza calcolata
     * presuppone che il clock sorgente sia quello riportato dal BSP. */
    for (unsigned k=0U; k<T36_ROWS; ++k)
        {
        const unsigned bit = 1U << k;
        if (!(t36_pmask & bit)) continue;
        const int ps = t36_pwm[k].enter, pe = t36_pwm[k].end;
        int pwm = pe-ps;
        if (pwm < 0) pwm += period;
        const unsigned n = (unsigned)(t37_base+k);
        if (!(t36_amask & bit))
            {
            PRINTF("T37 N=%u PWM=%d EndCnt=%d ADC=NA\r\n",n,T36_Convert(pwm,scaled ? hz : 0),pe);
            continue;
            }
        const int as = t36_adc[k].enter, ae = t36_adc[k].end;
        int adc = ae-as, gap = as-pe;
        if (adc < 0) adc += period;
        if (gap < 0) gap += period;
        /* L'ingresso PWM segue VAL1. Ricostruire il tempo fino al VAL1
         * successivo anche quando CNT ha gia' ripreso da INIT. */
        const int left = (ps == hi ? period : hi-ps) - pwm-gap-adc;
        PRINTF("T37 N=%u PWM=%d Gap=%d ADC=%d Left=%d\r\n",n,
               T36_Convert(pwm,scaled ? hz : 0),T36_Convert(gap,scaled ? hz : 0),T36_Convert(adc,scaled ? hz : 0),T36_Convert(left,scaled ? hz : 0));
        }
#else
    PRINTF("T37 Opt=%s CNT=OFF\r\n",opt);
#endif
    }

static void H36_Report(void)
    {
    const uint32_t s = h36.state;
    if (s == H36_IDLE) return;
    if (H36_Active() || live || foc_mode == IF_DRY_MODE)
        {
        PRINTF("H37=BUSY State=%d Check=%d Weight=%d StopN=%d\r\n",
               (int)s,(int)h36.check,(int)h36.weight,(int)if_left);
        return;
        }
    T36_Report();
    const bool done = s == H36_DONE && h36.check == H36_CHECK_N &&
        h36.up == H36_RAMP && h36.full == H36_HOLD && h36.back == H36_RAMP &&
        !h36.weight && !trip && run_stage == RUN_DONE;
    const char *why = "Other";
    switch (h36.reason)
        {
        case H36_OK: why = "OK"; break;
        case H36_STATE: why = "State"; break;
        case H36_TIMING: why = "Timing"; break;
        case H36_FRAME: why = "Frame"; break;
        case H36_SPEED: why = "Speed"; break;
        case H36_EMF: why = "EMF"; break;
        case H36_PHASE: why = "Phase"; break;
        case H36_MEAN: why = "Mean"; break;
        case H36_VOLTAGE: why = "Voltage"; break;
        case H36_DIFF: why = "DeltaV"; break;
        default: break;
        }
    PRINTF("H37=%s Src=%s Reason=%s Check=%d Blend=%d Full=%d Back=%d DryOK=%d\r\n",
           done ? "DONE" : (s == H36_CANCEL ? "CANCEL" : "FAIL"),
           h36.dry ? "SIM" : "ADC",why,(int)h36.check,(int)h36.up,
           (int)h36.full,(int)h36.back,(int)h36_dry_ok);
    PRINTF("FOC37 Id_ref=%d Iq_ref=%d FullId=%d FullIq=%d Sat=%d FirstDQ_Q15=%d MaxDQ_Q15=%d\r\n",
           (int)h36.id,(int)h36.iq,End_Mean(h36.d_full,(int)h36.full),
           End_Mean(h36.q_full,(int)h36.full),(int)h36.sat,(int)h36.first,(int)h36.worst);
    if (h36.check)
        {
        const int n = (int)h36.check;
        PRINTF("Check37 N=%d IFd=%d IFq=%d EmfD=%d EmfQ=%d\r\n",n,
               End_Mean(h36.sum_d,n),End_Mean(h36.sum_q,n),
               End_Mean(h36.emf_sum,n),End_Mean(h36.err_sum,n));
        }
    if (h37.n)
        {
        PRINTF("Duty37 Src=%s N=%u First=%u ToFull=%u ToBack=%u Last=%u Max=%u At=%u Unit=Q15\r\n",
               h36.dry ? "SIM" : "ADC",(unsigned)h37.n,(unsigned)h37.first,
               (unsigned)h37.to_full,(unsigned)h37.to_back,(unsigned)h37.last,
               (unsigned)h37.peak,(unsigned)h37.peak_k);
        }
    if (h37.aligned && !h36.dry)
        {
        const int n = (int)h37.aligned;
        const int md = End_Mean(h37.d,n), mq = End_Mean(h37.q,n);
        PRINTF("Align37 Src=ADC Delay=2 N=%d Id=%d Iq=%d ErrD=%d ErrQ=%d Unit=raw\r\n",
               n,md,mq,(int)h36.id-md,(int)h36.iq-mq);
        }
    else PRINTF("Align37=NA %s\r\n",h36.dry ? "SIM" : "NoFullSamples");
    }

static void Shadow32_Start(void)
    {
    if (Shadow33_Busy() || h36.state != H36_IDLE)
        {
        PRINTF("\r\nShadow33/H37 busy. x 0 status.\r\n");
        return;
        }
    if (logger_active || (logger_ready && !logger_dumped))
        {
        PRINTF("\r\nLogger in use. Read p 0 before m 9.\r\n");
        return;
        }
    const uint32_t key = DisableGlobalIRQ();
    const bool dry = run_kind == IF_DRY_KIND && foc_mode == IF_DRY_MODE && !live &&
                     (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == OC_BITS);
    const bool real = run_kind == IF_REAL_KIND && live && !foc_mode &&
                      (((BOARD_PWM_BASEADDR)->MASK & OC_BITS) == 0U);
    const bool ok = (dry || real) && !enable_request && !trip && !if_stop &&
                    !if_left && if_continuous && run_stage == RUN_IF && if_profile == IF_CRUISE &&
                    if_step == M3_STEP_40HZ && obs_generation != 0U;
    if (ok)
        {
        shadow32_n = 0U;
        logger_ready = false;
        shadow32_sim = dry ? 1U : 0U;
        shadow32_cancel = 0U;
        __DMB();
        shadow32_state = S32_RUN;
        }
    EnableGlobalIRQ(key);
    if (ok) PRINTF("\r\nShadow33 %s 25 ms. x 0 replay with PWM masked. No PWM handover.\r\n", dry ? "SIM" : "ADC");
    else PRINTF("\r\nm 9 refused. Requires m 7 or x 8 already at cruise.\r\n");
    }

/* Limite e anti-windup come IF_Limit, senza scrivere negli integratori I/f. */
static BL_Vector_t Shadow32_Control(Shadow32Data_t *s, BL_Vector_t measured,
                                    uint32_t ahead, BL_Vector_t nominal, bool first)
    {
    BL_Vector_t seed = {0, 0};
    if (first) seed = Transfer_Rotate(nominal, 0U - ahead);
    int32_t d = Transfer_AxisPI(&s->pi.d, s->ref.alpha - measured.alpha, first, seed.alpha);
    int32_t q = Transfer_AxisPI(&s->pi.q, s->ref.beta - measured.beta, first, seed.beta);
    const uint32_t norm2 = (uint32_t)(d*d + q*q);
    if (norm2 > (uint32_t)IF_VOLTAGE_Q15 * IF_VOLTAGE_Q15)
        {
        ++s->sat;
        uint32_t norm = ISqrt32(norm2);
        if (norm * norm < norm2) ++norm;
        const int32_t scale = (int32_t)(((uint32_t)IF_VOLTAGE_Q15 << 15) / norm);
        const int32_t ds = (d * scale) / 32768, qs = (q * scale) / 32768;
        s->pi.d.integral += (int64_t)(ds - d) * (1LL << PI_OUT_SHIFT);
        s->pi.q.integral += (int64_t)(qs - q) * (1LL << PI_OUT_SHIFT);
        d = ds;
        q = qs;
        }
    return Transfer_Rotate((BL_Vector_t){d, q}, ahead);
    }

static inline Shadow32Point_t Replay34_Input(Shadow32Point_t p)
    {
    if (shadow32_sim)
        {
        /* Prova del percorso completo a PWM mascherati. L'ADC a riposo
         * non contiene la corrente del modello e non fornisce l'angolo. */
        p.step = (int32_t)M3_STEP_40HZ;
        p.phase = p.cmd - SIM31_OFFSET + SIM31_QUARTER - OBS_LAG40_PHASE + M3_STEP_40HZ;
        p.current = Transfer_Rotate((BL_Vector_t){IF_CURRENT_RAW, 0}, p.cmd);
        p.emf = Transfer_Rotate((BL_Vector_t){750, 0}, p.phase - M3_STEP_40HZ);
        }
    return p;
    }

/* Bit indipendenti. Outside conta l'unione, non la somma. */
static inline unsigned Replay34_Bands(BL_Vector_t detector, uint32_t step)
    {
    unsigned code = 0U;
    if (detector.alpha < 500 || detector.alpha > 1000) code |= 1U;
    if (detector.beta < -80 || detector.beta > 80) code |= 2U;
    if (step < M3_STEP_40HZ * 9U / 10U || step > M3_STEP_40HZ * 11U / 10U) code |= 4U;
    return code;
    }

static uint32_t Shadow32_Step(Shadow32Point_t p, uint32_t n)
    {
    Shadow32Data_t *s = &shadow32;
    if (n == 0U)
        {
        *s = (Shadow32Data_t){0};
        s->start = p.frame;
        s->pi.d = (PI_Fixed_t){PI_KP_Q30, PI_KI_TS_Q30, 0};
        s->pi.q = s->pi.d;
        }
    if ((uint32_t)(p.frame - s->start) != n) return S32_MISS;
    p = Replay34_Input(p);
    if (p.step <= 0 || p.step > PLL_PHASE_STEP_MAX ||
        Peak3(p.emf.alpha, p.emf.beta, 0) > 32767U ||
        Peak3(p.current.alpha, p.current.beta, 0) > 8000U) return S32_SIGNAL;
    const uint32_t before = p.phase - (uint32_t)p.step;
    const BL_Vector_t detector = Transfer_Rotate(p.emf, 0U - before);
    /* Indici di confronto, non protezioni. Segnale debole o invertito
     * invalida la finestra. Contare a parte le deviazioni dalla L31. */
    if (detector.alpha < 200) return S32_SIGNAL;
    if (Replay34_Bands(detector, (uint32_t)p.step)) ++s->bad;
    const uint32_t rotor = before - SIM31_QUARTER + OBS_LAG40_PHASE;
    const uint32_t ahead = rotor + 2U * (uint32_t)p.step;
    const BL_Vector_t measured = Transfer_Rotate(p.current, 0U - rotor);
    if (!n)
        s->ref = Transfer_Rotate((BL_Vector_t){IF_CURRENT_RAW, 0}, p.cmd - rotor);
    s->sum_d += measured.alpha;
    s->sum_q += measured.beta;
    /* Riferimenti congelati all'ingresso. Un gradino o il rilascio
     * di Id richiederebbe la risposta dell'impianto al comando FOC. */
    const BL_Vector_t v = Shadow32_Control(s, measured, ahead, p.voltage, n == 0U);
    const PWM_Duties_t base = PWM_MakeDuties(p.voltage.alpha, p.voltage.beta);
    const PWM_Duties_t candidate = PWM_MakeDuties(v.alpha, v.beta);
    const uint32_t delta = Transfer_Diff(base, candidate);
    if (!n) s->first = delta;
    if (delta > s->peak) s->peak = delta;
    s->sum += FOC_DutyDiff(base.u, candidate.u) + FOC_DutyDiff(base.v, candidate.v) +
              FOC_DutyDiff(base.w, candidate.w);
    PWM_Duties_t mix = candidate;
    if (n < SIM31_BLEND)
        {
        const int32_t k = (int32_t)n + 1;
        const int32_t a = p.voltage.alpha + (v.alpha - p.voltage.alpha) * k / (int32_t)SIM31_BLEND;
        const int32_t b = p.voltage.beta + (v.beta - p.voltage.beta) * k / (int32_t)SIM31_BLEND;
        mix = PWM_MakeDuties(a, b);
        }
    const uint32_t offset = Transfer_Diff(base, mix);
    if (offset > s->mix_peak) s->mix_peak = offset;
    const uint32_t change = Transfer_Diff(n ? s->previous : base, mix);
    if (change > s->slew) s->slew = change;
    s->previous = mix;
    return (n + 1U == S32_N) ? S32_DONE : S32_RUN;
    }

/* Unico lettore nel main con IRQ abilitati. Nessun uso di PendSV.
 * Non ritardare la gestione seriale con il replay a ponte attivo. */
static Shadow32Point_t Shadow33_Read(uint32_t n)
    {
    const volatile Shadow33Sample_t *p = &trace33.capture[n];
    return (Shadow32Point_t){p->frame, p->cmd, p->phase, p->step,
                             {p->ia, p->ib}, {p->ea, p->eb}, {p->va, p->vb}};
    }

/* L34. Solo replay. La cattura e' gia' completa ed e' stata validata
 * campione per campione da Shadow32_Step. Nessuna lettura della PLL live.
 * Derivare gli indici a 20 kHz e 40 Hz: 500/6 e 500/3 arrotondati.
 * Media di tre scarti I/f - rotore quasi equispaziati a 80 e 160 Hz.
 * Risposta ai bassi: ritardo (0+83+167)/3 tick sullo scarto, non
 * sull'angolo assoluto. Non e' un filtro per velocita' arbitrarie. */
#if S32_N != 500U || M3_STEP_40HZ != 8589934U
#error "L34: ricalcolare i ritardi del confronto di fase"
#endif
#define L34_FIRST 167U
typedef struct
    {
    int32_t sum;
    int64_t ss;
    } L34Moments;
typedef struct
    {
    uint16_t a, b, freq, overlap, longest;
    uint16_t harmonic2, harmonic4;
    int32_t mean, filtered_mean;
    uint32_t sd, filtered_sd, max_change;
    bool valid;
    } L34Summary;
static L34Summary l34; /* Solo main. Non rileggere il logger su x 0 ripetuti. */

static inline uint32_t Replay34_DeltaAt(uint32_t k)
    {
    if (shadow32_sim) return SIM31_OFFSET;
    const volatile Shadow33Sample_t *p = &trace33.capture[k];
    return p->cmd - (p->phase - (uint32_t)p->step - SIM31_QUARTER + OBS_LAG40_PHASE);
    }

static uint32_t Replay34_Filter(uint32_t now, uint32_t old83, uint32_t old167)
    {
    /* Differenze modulari col punto piu' recente anche a cavallo dello zero. */
    const int64_t offset = (int64_t)(int32_t)(old83 - now) + (int32_t)(old167 - now);
    return now + (uint32_t)(offset / 3);
    }

static void Replay34_Add(L34Moments *m, int value)
    {
    m->sum += value;
    m->ss += (int64_t)value * value;
    }

static uint32_t Replay34_SD(L34Moments m)
    {
    const int64_t n = S32_N - L34_FIRST;
    const int64_t var = (n*m.ss - (int64_t)m.sum*m.sum + n*n/2) / (n*n);
    const uint32_t base = ISqrt32((uint32_t)var);
    return base + ((var - (int64_t)base*base > base) ? 1U : 0U);
    }

static uint16_t Replay34_Harmonic(int64_t re, int64_t im)
    {
    /* Ampiezza di picco DFT. Una sola finestra rettangolare di 25 ms. */
    const int64_t div = (int64_t)S32_N*32768;
    const int64_t x = 20*re/div, y = 20*im/div;
    const uint64_t power = (uint64_t)(x*x+y*y);
    if (power <= UINT32_MAX) return (uint16_t)((ISqrt32((uint32_t)power)+5U)/10U);
    /* Per ampiezze grandi passare alle unita' intere. */
    const uint64_t scaled = power/100U;
    return (scaled > UINT32_MAX) ? UINT16_MAX : (uint16_t)ISqrt32((uint32_t)scaled);
    }

#if defined(__GNUC__)
__attribute__((noinline))
#endif
static void Replay34_Analyze(void)
    {
    l34 = (L34Summary){0};
    L34Moments raw = {0}, filt = {0};
    int64_t re[2] = {0}, im[2] = {0};
    uint32_t prev = 0U, cmd = 0U, seq = 0U;
    const uint32_t ref = Replay34_DeltaAt(0U);
    for (uint32_t k = 0; k < S32_N; ++k)
        {
        const Shadow32Point_t p = Replay34_Input(Shadow33_Read(k));
        const uint32_t start = p.phase - (uint32_t)p.step;
        if (k && ((start != prev) || (p.cmd - cmd != M3_STEP_40HZ))) return;
        prev = p.phase;
        cmd = p.cmd;
        const BL_Vector_t e = Transfer_Rotate(p.emf, 0U - start);
        const unsigned flags = Replay34_Bands(e, (uint32_t)p.step);
        if (flags & 1U) ++l34.a;
        if (flags & 2U) ++l34.b;
        if (flags & 4U) ++l34.freq;
        if (flags & (flags - 1U)) ++l34.overlap;
        seq = flags ? seq + 1U : 0U;
        if (seq > l34.longest) l34.longest = (uint16_t)seq;
        for (unsigned j = 0U; j < 2U; ++j)
            {
            const uint32_t idx = (k*LUT_SIZE*(2U << j) + S32_N/2U)/S32_N % LUT_SIZE;
            re[j] += (int64_t)e.beta*cos_lut_q15[idx];
            im[j] -= (int64_t)e.beta*Obs_Sin(idx);
            }
        const uint32_t now = Replay34_DeltaAt(k);
        const int angle = Obs_Frequency((int32_t)(now - ref), 360000);
        /* Finestra locale entro 60 gradi dal primo campione. Evita
         * ambiguita' di unwrap e mantiene la varianza entro uint32_t. */
        if (angle < -60000 || angle > 60000) return;
        if (k < L34_FIRST) continue;
        const uint32_t old83 = Replay34_DeltaAt(k - 83U);
        const uint32_t old167 = Replay34_DeltaAt(k - L34_FIRST);
        const uint32_t filtered = Replay34_Filter(now, old83, old167);
        const int smooth = Obs_Frequency((int32_t)(filtered - ref), 360000);
        const int diff = smooth - angle;
        const uint32_t mag = (uint32_t)((diff < 0) ? -diff : diff);
        if (mag > l34.max_change) l34.max_change = mag;
        Replay34_Add(&raw, angle);
        Replay34_Add(&filt, smooth);
        }
    l34.harmonic2 = Replay34_Harmonic(re[0], im[0]);
    l34.harmonic4 = Replay34_Harmonic(re[1], im[1]);
    const int base = Obs_Frequency((int32_t)ref, 360000);
    l34.mean = base + End_Mean(raw.sum, S32_N - L34_FIRST);
    l34.filtered_mean = base + End_Mean(filt.sum, S32_N - L34_FIRST);
    l34.sd = Replay34_SD(raw);
    l34.filtered_sd = Replay34_SD(filt);
    l34.valid = true;
    }

static void Replay34_Report(void)
    {
    if (!l34.valid)
        {
        PRINTF("Phase34=NA Check phase continuity and range.\r\n");
        return;
        }
    PRINTF("Bands34 N=500 OutA=%d OutB=%d OutF=%d Multi=%d MaxSeq=%d B80pk=%d B160pk=%d\r\n",
           (int)l34.a, (int)l34.b, (int)l34.freq, (int)l34.overlap, (int)l34.longest,
           (int)l34.harmonic2, (int)l34.harmonic4);
    PRINTF("Phase34 N=333 Unit=mdeg RawMean=%d RawSD=%d FirMean=%d FirSD=%d MaxDiff=%d Applied=0\r\n",
           (int)l34.mean, (int)l34.sd, (int)l34.filtered_mean, (int)l34.filtered_sd, (int)l34.max_change);
    }

/* L35. Elaborazione in main una volta sola a cattura convalidata.
 * Due passaggi separati, stesso precarico e stessi riferimenti. Nessuna
 * commutazione delle uscite. Le correnti registrate sono quelle prodotte
 * dal comando I/f e non reagiscono alle tensioni virtuali del replay. */
#define L35_RAMP 83U
#define L35_BEGIN (L34_FIRST + L35_RAMP - 1U)
#define L35_N (S32_N - L35_BEGIN)
#if (L35_BEGIN != 249U) || (L35_N != 251U)
#error "L35: controllare finestra di confronto"
#endif
typedef struct
    {
    uint16_t vrms10, dv10, duty10, peak, slew10, slew_peak, sat, sat_all;
    } Replay35Result_t;
static Replay35Result_t l35[2]; /* 32 byte. Un nuovo l 0 puo' riusare trace33. */

/* RMS in decimi di conteggio. Le grandezze normali sono limitate dalla
 * tensione I/f e dalla saturazione PI. Divisione in 64 bit solo nel main. */
static uint16_t Replay35_Rms10(uint64_t ss, uint32_t n)
    {
    const uint64_t q = (100ULL*ss + n/2U)/n;
    if (q >= 65535ULL*65535ULL) return UINT16_MAX;
    const uint32_t r = ISqrt32((uint32_t)q);
    return (uint16_t)(r + ((q - r*r > r) ? 1U : 0U));
    }

/* FIR sui delta circolari di L34. Stessi pesi per il passo usato nella
 * previsione a n+2. Nella transizione si interpolano le due previsioni,
 * senza derivare il peso della rampa. In SIM si conserva il passo sintetico. */
static BL_Vector_t Replay35_Control(Shadow32Data_t *ctrl, Shadow32Point_t p,
                                     uint32_t k, bool fir)
    {
    uint32_t delta = Replay34_DeltaAt(k);
    int32_t step = p.step;
    if (fir && k >= L34_FIRST && !shadow32_sim)
        {
        const uint32_t smooth = Replay34_Filter(delta, Replay34_DeltaAt(k-83U),
                                                Replay34_DeltaAt(k-L34_FIRST));
        const int32_t mean = (step + trace33.capture[k-83U].step +
                              trace33.capture[k-L34_FIRST].step)/3;
        const int32_t weight = (k < L35_BEGIN) ? (int32_t)(k-L34_FIRST+1U) : (int32_t)L35_RAMP;
        delta += (uint32_t)(((int64_t)(int32_t)(smooth-delta)*weight)/(int32_t)L35_RAMP);
        step += (int32_t)(((int64_t)(mean-step)*weight)/(int32_t)L35_RAMP);
        }
    const uint32_t rotor = p.cmd - delta;
    const BL_Vector_t m = Transfer_Rotate(p.current, 0U-rotor);
    return Shadow32_Control(ctrl, m, rotor + 2U*(uint32_t)step, p.voltage, k==0U);
    }

/* V tensione alfa/beta. DV differenza vettoriale rispetto al comando
 * I/f dello stesso periodo n+2. D confronto duty con I/f, aggregato U/V/W.
 * Slew differenza fra due duty FOC consecutivi della stessa fase, solo
 * per coppie interne alla finestra. Non includere la miscela di L33. */
#if defined(__GNUC__)
__attribute__((noinline))
#endif
static void Replay35_Run(bool fir, Replay35Result_t *out)
    {
    Shadow32Data_t ctrl = {0};
    ctrl.pi.d = (PI_Fixed_t){PI_KP_Q30,PI_KI_TS_Q30,0};
    ctrl.pi.q = ctrl.pi.d;
    ctrl.ref = shadow32.ref;
    uint64_t v2 = 0U, dv2 = 0U, slew2 = 0U;
    uint32_t sum = 0U, peak = 0U, slew_peak = 0U, prior = 0U;
    PWM_Duties_t prev = {0};
    for (uint32_t k = 0U; k < S32_N; ++k)
        {
        const Shadow32Point_t p = Replay34_Input(Shadow33_Read(k));
        if (k == L35_BEGIN) prior = ctrl.sat;
        const BL_Vector_t v = Replay35_Control(&ctrl, p, k, fir);
        if (k < L35_BEGIN) continue;
        const int32_t x = v.alpha - p.voltage.alpha, y = v.beta - p.voltage.beta;
        v2 += (uint32_t)(v.alpha*v.alpha + v.beta*v.beta);
        dv2 += (uint64_t)((int64_t)x*x + (int64_t)y*y);
        const PWM_Duties_t base = PWM_MakeDuties(p.voltage.alpha,p.voltage.beta);
        const PWM_Duties_t duty = PWM_MakeDuties(v.alpha,v.beta);
        const uint32_t d = Transfer_Diff(base,duty);
        if (d > peak) peak = d;
        sum += FOC_DutyDiff(base.u,duty.u) + FOC_DutyDiff(base.v,duty.v)
             + FOC_DutyDiff(base.w,duty.w);
        if (k > L35_BEGIN)
            {
            const uint32_t s = Transfer_Diff(prev,duty);
            if (s > slew_peak) slew_peak = s;
            const int32_t du = duty.u-prev.u, dv = duty.v-prev.v, dw = duty.w-prev.w;
            slew2 += (uint64_t)((int64_t)du*du + (int64_t)dv*dv + (int64_t)dw*dw);
            }
        prev = duty;
        }
    out->vrms10 = Replay35_Rms10(v2,L35_N);
    out->dv10 = Replay35_Rms10(dv2,L35_N);
    out->duty10 = (uint16_t)((sum*10U + (3U*L35_N)/2U)/(3U*L35_N));
    out->peak = (uint16_t)peak;
    out->slew10 = Replay35_Rms10(slew2,3U*(L35_N-1U));
    out->slew_peak = (uint16_t)slew_peak;
    out->sat = (uint16_t)(ctrl.sat-prior);
    out->sat_all = (uint16_t)ctrl.sat;
    }

static void Replay35_Report(void)
    {
    PRINTF("FOC35 N=251 K=249..499 SlewN=250 Unit=Q15 Applied=0\r\n");
    for (unsigned j = 0U; j < 2U; ++j)
        {
        const Replay35Result_t *r = &l35[j];
        PRINTF("FOC35 %s Vrms=%d.%d dV_rms=%d.%d DutyMAE=%d.%d DutyMax=%d ",
               j ? "FIR" : "PLL", r->vrms10/10, r->vrms10%10, r->dv10/10,
               r->dv10%10, r->duty10/10, r->duty10%10, (int)r->peak);
        PRINTF("SlewRMS=%d.%d SlewMax=%d Sat=%d Sat500=%d\r\n",
               r->slew10/10, r->slew10%10, (int)r->slew_peak, (int)r->sat, (int)r->sat_all);
        }
    }

static void Shadow32_Report(void)
    {
    uint32_t state = shadow32_state;
    if (shadow32_cancel) state = shadow32_cancel;
    if (state == S32_IDLE) return;
    if (state == S33_STORED)
        {
        __DMB();
        if (live || enable_request || ((BOARD_PWM_BASEADDR)->MASK & OC_BITS) != OC_BITS)
            {
            PRINTF("Shadow33=STORED Src=%s N=%d Applied=0. x 1 then x 0 after stop.\r\n",
                   shadow32_sim ? "SIM" : "ADC", (int)shadow32_n);
            return;
            }
        uint32_t n = 0U;
        while (n < S32_N)
            {
            state = Shadow32_Step(Shadow33_Read(n), n);
            if (state != S32_RUN && state != S32_DONE) break;
            ++n;
            }
        if (state == S32_DONE)
            {
            Replay34_Analyze();
            if (l34.valid)
                {
                Replay35_Run(false, &l35[0]);
                Replay35_Run(true, &l35[1]);
                }
            }
        shadow32_n = n;
        shadow32_state = state;
        }
    const Shadow32Data_t *s = &shadow32;
    const char *why = state == S32_DONE ? "DONE" : state == S32_RUN ? "RUN" :
                      state == S32_MISS ? "MISS" : state == S32_SIGNAL ? "SIGNAL" : "STOP";
    __DMB();
    PRINTF("Shadow33=%s Src=%s N=%d Applied=0\r\n", why, shadow32_sim ? "SIM" : "ADC", (int)shadow32_n);
    if (state != S32_DONE) return;
    PRINTF("RotorPI Id_ref=%d Iq_ref=%d Id_avg=%d Iq_avg=%d Sat=%d Outside=%d\r\n",
           (int)s->ref.alpha, (int)s->ref.beta, End_Mean(s->sum_d, S32_N),
           End_Mean(s->sum_q, S32_N), (int)s->sat, (int)s->bad);
    PRINTF("Compare_Q15 First=%d Max=%d MeanAbs=%d MixMax=%d SlewMax=%d Blend=%d Full=%d\r\n",
           (int)s->first, (int)s->peak, (int)((s->sum + S32_N * 3U / 2U) / (3U * S32_N)),
           (int)s->mix_peak, (int)s->slew, (int)SIM31_BLEND, (int)(S32_N - SIM31_BLEND));
    Replay34_Report();
    if (l34.valid) Replay35_Report();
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
    PRINTF("\r\nM3-L37a. I/f to FOC, T37 + Duty37 + Align37. m 10 DRY auto. x 9 REAL one-shot FOC on running x 8 after m 10 PASS. Auto-stop if accepted. m 9 captures 25 ms in m 7 or x 8. x 0 replay with PWM masked. m 8 DRY simulation. x 8 alone stays I/f. x 2/3/4 OL 0.08 to 0.075. x 3 gated real PI 20 ms blend + 980 ms full.\r\n");
#if BL_ALLOW_ISOLATED_PEAKS
    PRINTF("Entry < %d. Up to %d isolated peaks >= %d per window. Neighbors < %d.\r\n",
           (int)ENTRY_ISOLATED_EXCL, (int)ENTRY_ISOLATED_MAX, (int)ENTRY_PEAK_EXCL, (int)LIVE_ENTRY_MAX);
#else
    PRINTF("Entry L22 < %d.\r\n", (int)ENTRY_PEAK_EXCL);
#endif
    PRINTF("LoadPct<=100. SeqLimit=5. OL RMS<2000. PWM masked at boot. x 0 status/ack. m 3 DRY. m 4 DRY PeakTest. m 5 DRY PI 1 s. x 2, x 3, x 4, x 5, x 6, x 7, x 8 ENABLE OUTPUTS. x 6 = x 3 with Id step. x 7 = x 3 with Iq step. x 5 listen 10 s, x 1 stop listen or I/f. x 4 = virtual PI only on REAL open-loop PWM. x -1 software stop.\r\n");
    PRINTF("n 1 masked ADC noise 1 s, n 0 read. m 6 DRY I/f 1.6 s. m 7 DRY continuous. x 8 REAL continuous I/f from stationary rotor, no x 2. Starts automatically on 50 ms quiet within 1 s. x 1 cancels pending start. Serial loss does not stop PWM. x 0 ack up to 250 ms.\r\n");
    Output_Status(false);
    amplitude_q15 = (int32_t)roundf(amplitude_max * amplitude_normalized * 32768.0f);

    char command;
    float value;

    while (1U)
        {
        PRINTF("\r\nCommand: [f %d] [a %.2f] [i %d] [d %d] [l 0] [p 0] [r 0] [n 0/1] [m 0/1/2/3/4/5/6/7/8/9/10] [x 0/-1/1/2/3/4/5/6/7/8/9] [t 0/1]",  frequency, amplitude_normalized, inductance_amplitude_q15, deadtime_q15);

        if (SCANF(" %c %f", &command, &value) == 2)
            {
            if (command == 'x')
                {
                Output_Command(value);
                continue;
                }
            if ((command == 'm') && (value == 9.0f))
                {
                Shadow32_Start();
                continue;
                }
            if (command == 'n')
                {
                if (value == 1.0f) Noise_Start();
                else if ((value == 0.0f) && (run_kind == NOISE_KIND)) Output_Status(false);
                else PRINTF("\r\nn 1 masked ADC measurement, n 0 read last measurement.\r\n");
                continue;
                }
            if (foc_mode == NOISE_MODE)
                {
                PRINTF("\r\nNoise busy. Use n 0 to read or x 1 to stop.\r\n");
                continue;
                }
            if ((command == 'm') && (value == 0.0f) && (run_kind == IF_DRY_KIND) && !m3_report && !m2_report &&
                ((foc_mode == 0U) || (foc_mode == IF_DRY_MODE)))
                {
                Output_Status(false);
                continue;
                }
            if ((command == 'm') && (value == 0.0f) && m3_report)
                {
                M3_Read();
                continue;
                }
            if (trip || live || enable_request || (foc_mode == IF_DRY_MODE) || (foc_mode == 3U))
                {
                PRINTF("\r\nBusy or latched fault. Use x 0 or m 0.\r\n");
                continue;
                }
            if ((command == 'm') && (value == 0.0f) && !m3_report && (run_kind != 0U) && !foc_mode && !m2_report)
                {
                PRINTF("\r\nNo M3 data for this run. Use x 0.\r\n");
                continue;
                }
            if ((command == 'm') && (value == 8.0f))
                {
                Transfer_Test();
                continue;
                }
            if ((command == 'm') && ((value == 6.0f) || (value == 7.0f) || (value == 10.0f)))
                {
                Output_Dispatch(value, true);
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
                    if (IF_Kind(run_kind) && Shadow33_Busy())
                        PRINTF("\r\nLogger busy. Stop active test and read x 0 first.\r\n");
                    else Logger_Start();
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
