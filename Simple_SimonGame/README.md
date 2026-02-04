# Minijuego Simple: Simon (Memoria)

Juego independiente ("Standalone") para Arduino IDE.

## Objetivo
El clásico "Simon Dice". Repite la secuencia de luces que se muestra.
La secuencia se hace más larga en cada nivel (hasta 5 niveles).

## Hardware Necesario
*   **4 Botones:** `GPIO 34, 35, 32, 33` (Conectar a GND).
*   **4 LEDs:** `GPIO 25, 26, 27, 14` (Con resistencias).

*Nota: Asegúrate de que los botones coincidan con los LEDs visualmente (e.g. Botón 1 enciende LED 1).*

## Cómo Cargar
1.  Abrir `Simple_SimonGame.ino` con Arduino IDE.
2.  Conectar ESP32.
3.  Subir código.

No requiere WiFi.
