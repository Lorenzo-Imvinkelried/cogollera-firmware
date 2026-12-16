#include <Arduino.h>

/*
 * ==============================================================================
 * EJEMPLO 10: Prueba de MOSFET N-Channel 2N7000 (ON/OFF desde GPIO 13)
 * ==============================================================================
 * Placa: ESP32-S V1.1 (38 pines)
 * Referencia: circuitos/pinout_esp32s_usb_abajo.txt (panza abajo, USB-C abajo)
 *
 * Orientación del 2N7000 (cara plana con letras de frente, patas hacia abajo):
 *   Izquierda: S (Source) | Medio: G (Gate) | Derecha: D (Drain)
 *
 * Conexión física:
 * - 3V3 (Pin 01 izq, o 5V Pin 19 izq) -> Resistencia 220Ω -> Ánodo (+) LED -> Cátodo (-) LED -> D (Drain)
 * - GPIO 13 (Pin 15 izq)              -> G (Gate) + Resistencia pull-down (10kΩ-100kΩ) de G a GND
 * - GND (Pin 14 izq)                  -> S (Source)
 *
 * Diagnóstico visual:
 * - Alterna el Gate (GPIO 13) cada 1 segundo junto con el LED azul interno (GPIO 2).
 *   Si el LED azul parpadea pero el LED del MOSFET no, revisá la polaridad del LED
 *   y el orden S-G-D del 2N7000.
 */

const int PIN_MOSFET_GATE = 13; // GPIO 13 (Pin 15 lado izquierdo, USB-C abajo)
const int PIN_LED_AZUL    = 2;  // LED azul integrado en la placa ESP32

const unsigned long INTERVALO_MS = 1000;

void setup() {
    Serial.begin(115200);
    delay(1000);

    pinMode(PIN_MOSFET_GATE, OUTPUT);
    pinMode(PIN_LED_AZUL, OUTPUT);

    digitalWrite(PIN_MOSFET_GATE, LOW);
    digitalWrite(PIN_LED_AZUL, LOW);

    Serial.println();
    Serial.println("==================================================");
    Serial.println("   ESP32: PRUEBA MOSFET N-CHANNEL 2N7000 (GPIO13) ");
    Serial.println("==================================================");
    Serial.println("-> Gate MOSFET: GPIO 13 (Pin 15 izq - USB abajo)");
    Serial.println("-> LED testigo: GPIO 2  (LED azul integrado)");
    Serial.println("-> Alternando señal cada 1 segundo...");
    Serial.println("--------------------------------------------------");
}

void loop() {
    // 1. Mandamos 3.3V al Gate -> el MOSFET conduce (conecta D con S/GND)
    digitalWrite(PIN_MOSFET_GATE, HIGH);
    digitalWrite(PIN_LED_AZUL, HIGH);
    Serial.println("[GATE] HIGH (3.3V) -> MOSFET CONDUCE (LED ENCENDIDO)");
    delay(INTERVALO_MS);

    // 2. Mandamos 0V al Gate -> el MOSFET corta (abre el circuito)
    digitalWrite(PIN_MOSFET_GATE, LOW);
    digitalWrite(PIN_LED_AZUL, LOW);
    Serial.println("[GATE] LOW  (0.0V) -> MOSFET CORTA   (LED APAGADO)");
    delay(INTERVALO_MS);
}
