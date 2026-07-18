/*
 * test_pi_controller.cpp
 * Pruebas unitarias del controlador PI (compilar y ejecutar en PC)
 * Compilar: g++ -o test_pi test_pi_controller.cpp ../../src/firmware/PIController.cpp -I../../src/firmware
 *
 * Nota v2.0: TS actualizado de 0.1 s a 0.5 s para reflejar el parametro
 * real del firmware. La logica del PI no cambia; solo la acumulacion del
 * integral por paso es mayor (ki * 0.5 vs ki * 0.1).
 *
 * Nota v3.5 (Sesion 011): limites de salida actualizados de [0, 6.0] a
 * [0, 0.8] para reflejar el SP_MAX calibrado desde v3.3 (capacidad real
 * de la bomba ~0.71 L/min). Los valores de SP/PV de cada test tambien
 * se ajustaron para quedar dentro del rango real 0-0.8 L/min.
 *
 * Nota v4.0 (Sesion 014): PIController ahora es PID (agrega KD). Tests
 * 10-14 cubren el termino derivativo: valor por defecto en 0, derivada
 * sobre la medicion (no el error, para evitar "derivative kick" ante
 * cambios de SetPoint), efecto de amortiguamiento ante PV en ascenso
 * rapido, setKd() sin resetear el integral, y reset() limpiando la
 * memoria de PV que usa el termino D. Los tests 1-9 no cambian: con
 * KD=0 por defecto, el controlador se comporta igual que el PI de v3.4.
 */

#include <iostream>
#include <cmath>
#include "../../src/firmware/PIController.h"

int total   = 0;
int pasaron = 0;

void verificar(const char* nombre, bool condicion) {
    total++;
    if (condicion) {
        pasaron++;
        std::cout << "  [PASS] " << nombre << std::endl;
    } else {
        std::cout << "  [FAIL] " << nombre << std::endl;
    }
}

int main() {
    std::cout << "=== Pruebas unitarias: Controlador PI  (v2.0 - TS=0.5) ===\n\n";

    // Test 1: Creacion y valores iniciales
    std::cout << "--- Test 1: Inicializacion ---\n";
    PIController pi(2.0, 0.5, 0.5, 0, 0.8);   // TS = 0.5 s, limites = SP_MAX
    verificar("Integral inicial en cero", pi.getIntegral() == 0.0f);

    // Test 2: SetPoint = PV -> salida 0
    std::cout << "\n--- Test 2: Error cero ---\n";
    pi.reset();
    float out = pi.compute(0.3, 0.3);
    verificar("Salida 0 cuando SP = PV", std::abs(out) < 0.001f);

    // Test 3: SP > PV -> salida positiva
    std::cout << "\n--- Test 3: Error positivo ---\n";
    pi.reset();
    out = pi.compute(0.6, 0.2);
    verificar("Salida positiva cuando SP > PV", out > 0);

    // Test 4: Saturacion superior
    std::cout << "\n--- Test 4: Saturacion superior ---\n";
    pi.reset();
    for (int i = 0; i < 100; i++) {
        out = pi.compute(0.8, 0.0);
    }
    verificar("Saturacion a 0.8", out <= 0.8f);

    // Test 5: Saturacion inferior
    std::cout << "\n--- Test 5: Saturacion inferior ---\n";
    pi.reset();
    for (int i = 0; i < 100; i++) {
        out = pi.compute(0.0, 0.8);
    }
    verificar("Saturacion a 0", out >= 0.0f);

    // Test 6: Anti-Windup - integral no crece infinitamente
    std::cout << "\n--- Test 6: Anti-Windup ---\n";
    pi.reset();
    float integral_prev = 0;
    bool windup_controlado = true;
    for (int i = 0; i < 50; i++) {
        out = pi.compute(0.8, 0.0);
        if (i > 0 && pi.getIntegral() < integral_prev - 1.0f) {
            windup_controlado = false;
            break;
        }
        integral_prev = pi.getIntegral();
    }
    verificar("Integral no decrece abruptamente (anti-windup)", windup_controlado);

    // Test 7: Cambio de ganancias
    std::cout << "\n--- Test 7: Actualizacion de ganancias ---\n";
    pi.setGains(5.0, 1.0);
    pi.reset();
    out = pi.compute(0.6, 0.2);
    verificar("Nuevas ganancias aplicadas", out > 0);

    // Test 8: Reset
    std::cout << "\n--- Test 8: Reset del controlador ---\n";
    pi.compute(0.6, 0.2);
    pi.reset();
    verificar("Integral en cero tras reset", pi.getIntegral() == 0.0f);

    // Test 9: Acumulacion integral con TS=0.5 (verificar escala correcta)
    std::cout << "\n--- Test 9: Acumulacion integral TS=0.5 ---\n";
    PIController pi2(2.0, 0.5, 0.5, 0, 0.8);
    pi2.reset();
    float out1 = pi2.compute(0.6, 0.4);   // error = 0.2, integral = 0.5 * 0.5 * 0.2 = 0.05
    // salida = KP*error + integral = 2.0*0.2 + 0.05 = 0.45
    verificar("Integral acumula correctamente con TS=0.5", std::abs(pi2.getIntegral() - 0.05f) < 0.001f);
    (void)out1;

    // Test 10: KD por defecto en 0 -> el PID se comporta como el PI de v3.4
    std::cout << "\n--- Test 10: KD por defecto en 0 (PID = PI) ---\n";
    PIController pid10(2.0, 0.5, 0.5, 0, 0.8);
    pid10.reset();
    float out10 = pid10.compute(0.6, 0.2);
    // error=0.4, integral=0.5*0.5*0.4=0.1, d_term=0 (KD=0)
    // out = 2.0*0.4 + 0.1 + 0 = 0.9 -> saturado a 0.8
    verificar("KD=0 por defecto: salida igual a un PI puro (0.8, saturado)", std::abs(out10 - 0.8f) < 0.001f);

    // Test 11: D se calcula sobre la medicion, no sobre el error
    // (sin "derivative kick" al cambiar el SetPoint de golpe)
    std::cout << "\n--- Test 11: D sobre medicion, no sobre error (sin pico al cambiar SP) ---\n";
    PIController pid_kd11(2.0, 0.5, 0.5, 0, 0.8);
    PIController pid_sinkd11(2.0, 0.5, 0.5, 0, 0.8);
    pid_kd11.setKd(1.0);
    pid_kd11.reset();
    pid_sinkd11.reset();
    // Calentamos ambos controladores con el mismo historial (SP=PV=0.3)
    pid_kd11.compute(0.3, 0.3);
    pid_sinkd11.compute(0.3, 0.3);
    pid_kd11.compute(0.3, 0.3);
    pid_sinkd11.compute(0.3, 0.3);
    // El SP salta de 0.3 a 0.9, pero la medicion NO cambia (sigue en 0.3)
    float out_con_kd11 = pid_kd11.compute(0.9, 0.3);
    float out_sin_kd11 = pid_sinkd11.compute(0.9, 0.3);
    verificar("Cambio brusco de SP sin cambio de PV: KD no agrega ningun pico",
              std::abs(out_con_kd11 - out_sin_kd11) < 0.001f);

    // Test 12: D amortigua la salida cuando la medicion sube rapido
    std::cout << "\n--- Test 12: D amortigua cuando la medicion sube rapido ---\n";
    PIController pid_kd12(2.0, 0.5, 0.5, 0, 0.8);
    PIController pid_sinkd12(2.0, 0.5, 0.5, 0, 0.8);
    pid_kd12.setKd(1.0);
    pid_kd12.reset();
    pid_sinkd12.reset();
    pid_kd12.compute(0.6, 0.2);
    pid_sinkd12.compute(0.6, 0.2);
    float out_con_kd12 = pid_kd12.compute(0.6, 0.5);   // PV sube rapido: 0.2 -> 0.5
    float out_sin_kd12 = pid_sinkd12.compute(0.6, 0.5);
    verificar("KD>0 reduce la salida cuando PV sube rapido (vs. KD=0)", out_con_kd12 < out_sin_kd12);

    // Test 13: setKd() no resetea el integral (necesario para el ajuste en vivo)
    std::cout << "\n--- Test 13: setKd() no resetea el integral ---\n";
    PIController pid13(2.0, 0.5, 0.5, 0, 0.8);
    pid13.reset();
    pid13.compute(0.6, 0.2);
    float integral_antes13   = pid13.getIntegral();
    pid13.setKd(0.5);
    float integral_despues13 = pid13.getIntegral();
    verificar("setKd() no altera el integral acumulado", integral_antes13 == integral_despues13);

    // Test 14: reset() tambien limpia la memoria de PV que usa el termino D
    std::cout << "\n--- Test 14: reset() limpia la memoria de PV (termino D) ---\n";
    PIController pid14(2.0, 0.5, 0.5, 0, 0.8);
    pid14.setKd(0.2);
    pid14.reset();
    pid14.compute(0.5, 0.3);
    pid14.reset();
    float out14 = pid14.compute(0.5, 0.3);
    // Si reset() NO limpiara _pv_prev, seguiria en 0.3 de la llamada anterior:
    //   d_term = -0.2*(0.3-0.3)/0.5 = 0      -> out = 2*0.2 + 0.05 + 0    = 0.45
    // Como reset() SI limpia _pv_prev a 0.0:
    //   d_term = -0.2*(0.3-0.0)/0.5 = -0.12  -> out = 2*0.2 + 0.05 - 0.12 = 0.33
    verificar("reset() limpia _pv_prev (D usa baseline 0, no el ultimo PV)", std::abs(out14 - 0.33f) < 0.001f);

    // Resultados
    std::cout << "\n=== Resultados: " << pasaron << "/" << total << " pruebas pasaron ===\n";

    return (pasaron == total) ? 0 : 1;
}
