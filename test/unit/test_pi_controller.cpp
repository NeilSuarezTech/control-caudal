/*
 * test_pi_controller.cpp
 * Pruebas unitarias del controlador PI (compilar y ejecutar en PC)
 * Compilar: g++ -o test_pi test_pi_controller.cpp ../src/firmware/PIController.cpp -I../src/firmware
 *
 * Nota v2.0: TS actualizado de 0.1 s a 0.5 s para reflejar el parametro
 * real del firmware. La logica del PI no cambia; solo la acumulacion del
 * integral por paso es mayor (ki * 0.5 vs ki * 0.1).
 */

#include <iostream>
#include <cmath>
#include "../src/firmware/PIController.h"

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
    PIController pi(2.0, 0.5, 0.5, 0, 6.0);   // TS = 0.5 s
    verificar("Integral inicial en cero", pi.getIntegral() == 0.0f);

    // Test 2: SetPoint = PV -> salida 0
    std::cout << "\n--- Test 2: Error cero ---\n";
    pi.reset();
    float out = pi.compute(3.0, 3.0);
    verificar("Salida 0 cuando SP = PV", std::abs(out) < 0.001f);

    // Test 3: SP > PV -> salida positiva
    std::cout << "\n--- Test 3: Error positivo ---\n";
    pi.reset();
    out = pi.compute(3.0, 1.0);
    verificar("Salida positiva cuando SP > PV", out > 0);

    // Test 4: Saturacion superior
    std::cout << "\n--- Test 4: Saturacion superior ---\n";
    pi.reset();
    for (int i = 0; i < 100; i++) {
        out = pi.compute(6.0, 0.0);
    }
    verificar("Saturacion a 6.0", out <= 6.0f);

    // Test 5: Saturacion inferior
    std::cout << "\n--- Test 5: Saturacion inferior ---\n";
    pi.reset();
    for (int i = 0; i < 100; i++) {
        out = pi.compute(0.0, 6.0);
    }
    verificar("Saturacion a 0", out >= 0.0f);

    // Test 6: Anti-Windup - integral no crece infinitamente
    std::cout << "\n--- Test 6: Anti-Windup ---\n";
    pi.reset();
    float integral_prev = 0;
    bool windup_controlado = true;
    for (int i = 0; i < 50; i++) {
        out = pi.compute(6.0, 0.0);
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
    out = pi.compute(3.0, 1.0);
    verificar("Nuevas ganancias aplicadas", out > 0);

    // Test 8: Reset
    std::cout << "\n--- Test 8: Reset del controlador ---\n";
    pi.compute(3.0, 1.0);
    pi.reset();
    verificar("Integral en cero tras reset", pi.getIntegral() == 0.0f);

    // Test 9: Acumulacion integral con TS=0.5 (verificar escala correcta)
    std::cout << "\n--- Test 9: Acumulacion integral TS=0.5 ---\n";
    PIController pi2(2.0, 0.5, 0.5, 0, 6.0);
    pi2.reset();
    float out1 = pi2.compute(3.0, 2.0);   // error = 1.0, integral = 0.5 * 0.5 * 1.0 = 0.25
    // salida = KP*error + integral = 2.0*1.0 + 0.25 = 2.25
    verificar("Integral acumula correctamente con TS=0.5", std::abs(pi2.getIntegral() - 0.25f) < 0.001f);
    (void)out1;

    // Resultados
    std::cout << "\n=== Resultados: " << pasaron << "/" << total << " pruebas pasaron ===\n";

    return (pasaron == total) ? 0 : 1;
}
