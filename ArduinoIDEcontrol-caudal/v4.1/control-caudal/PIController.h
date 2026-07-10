#ifndef PI_CONTROLLER_H
#define PI_CONTROLLER_H

// ============================================================
// Controlador PID (Proporcional + Integral + Derivativo)
// ============================================================
// Este controlador se encarga de que la bomba entregue
// exactamente el caudal que pedimos con el potenciómetro.
//
// ¿Cómo lo hace?
// 1. Recibe el caudal deseado (SetPoint) y el caudal real medido
// 2. Calcula la diferencia: error = SetPoint - medición
// 3. La parte proporcional (KP) reacciona al error actual
// 4. La parte integral (KI) corrige errores que se acumulan
// 5. La parte derivativa (KD) frena la aproximación al SetPoint
//    reaccionando a qué tan rápido cambia la medición
// 6. Devuelve un valor en L/min entre out_min y out_max, que
//    control-caudal.ino escala a PWM
//
// Fórmula:  Salida = KP×error + KI×Ts×suma_de_errores − KD×(PV[k]−PV[k-1])/Ts
//
// KP: respuesta inmediata (qué tan rápido acelera la bomba)
// KI: corrige errores que persisten en el tiempo
// KD: amortigua la respuesta (menos sobreimpulso), por defecto en 0
// Ts: cada cuánto tiempo se hace el cálculo
//
// Nota de diseño: KD se calcula sobre measurement (PV), no sobre
// error, para no generar un pico artificial cuando cambia el
// SetPoint ("derivative kick"). measurement ya llega filtrado con un
// EMA (ver ALPHA_FILTRO en config.h) antes de entrar acá, así que no
// hace falta un segundo filtro para el término derivativo.
// ============================================================

class PIController {
public:
    // Constructor: guarda los valores con los que vamos a trabajar
    // kp       → qué tan fuerte reacciona al error actual
    // ki       → qué tanto corrige errores acumulados
    // ts       → cada cuántos segundos se ejecuta el cálculo
    // out_min  → valor mínimo de salida (casi siempre 0)
    // out_max  → valor máximo de salida (SP_MAX)
    // kd inicia en 0 (ver setKd) — el controlador arranca como PI puro
    PIController(float kp, float ki, float ts,
                 float out_min, float out_max);

    // Calcula el nuevo valor de salida (L/min, antes de escalar a PWM)
    // setpoint:    el caudal que queremos lograr (viene del potenciómetro)
    // measurement: el caudal real que está midiendo el sensor (filtrado)
    // Devuelve:    un número entre out_min y out_max
    float compute(float setpoint, float measurement);

    // Reinicia el controlador: vuelve a cero el error acumulado y la
    // memoria de la derivada. Útil cuando hacemos un cambio grande en
    // el SetPoint o al entrar de nuevo a control.
    void reset();

    // Permite cambiar KP y KI mientras el sistema está funcionando
    // sin tener que apagar y reprogramar el Arduino. No resetea nada:
    // se llama cada ciclo mientras el usuario gira los potenciometros
    // (ajuste en vivo), y resetear en cada lectura rompería la
    // observacion del comportamiento en regimen.
    void setGains(float kp, float ki);

    // Permite cambiar KD mientras el sistema está funcionando, igual
    // criterio que setGains(): no resetea nada, pensado para llamarse
    // cada ciclo mientras se ajusta en vivo.
    void setKd(float kd);

    // Muestra cuánto error se ha ido acumulando (para diagnóstico)
    float getIntegral() const;

private:
    float _kp, _ki, _kd;  // Ganancias del controlador
    float _ts;            // Tiempo entre cada cálculo (segundos)
    float _out_min;       // Límite inferior de salida
    float _out_max;       // Límite superior de salida
    float _integral;      // Error acumulado a lo largo del tiempo
    float _out_prev;      // Último valor de salida calculado
    float _pv_prev;       // Última medición, para el término derivativo

    // Evita que un número se salga de los límites permitidos
    // Por ejemplo: clamp(300, 0, 255) devolvería 255
    float clamp(float value, float min, float max) const;
};

#endif
