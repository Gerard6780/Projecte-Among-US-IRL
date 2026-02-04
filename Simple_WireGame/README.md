# Minijuego Simple: Cables (Wires)

Juego independiente ("Standalone") para Arduino IDE.

## Objetivo
Simular la tarea de "Arreglar Cableado" (Fix Wiring).
El jugador debe **conectar los 4 cables** (simulando cerrar el circuito a GND).
Cuando todos los cables están conectados, el LED OK se enciende.

## Hardware Necesario
*   **4 Cables/Interruptores:** Conectados a `GPIO 32, 33, 25, 26`. El otro extremo a `GND`.
*   **2 LEDs de Estado:**
    *   ERROR (Rojo): `GPIO 27`
    *   OK (Verde): `GPIO 14`

## Cómo Cargar
1.  Abrir `Simple_WireGame.ino` con Arduino IDE.
2.  Conectar ESP32.
3.  Subir código.

No requiere WiFi.
