# Minijuego Simple: Descarga de Datos

Este es un juego independiente ("Standalone") diseñado para ser cargado y probado rápidamente.

## Objetivo
Simular la tarea de "Descargar Datos" (Download Data) de Among Us.
El jugador debe **mantener presionado** un botón hasta que la barra de LEDs se llene. Si suelta antes, se reinicia.

## Hardware Necesario
*   **1 Botón:** Conectado entre `GPIO 34` y `GND`.
*   **4 LEDs:** Conectados a `GPIO 25, 26, 27, 14` (con resistencias).

## Cómo Cargar

### Opción A: PlatformIO (VS Code)
1.  Abrir esta carpeta en VS Code con PlatformIO.
2.  Conectar ESP32.
3.  Darle a **Upload**.

### Opción B: Arduino IDE
1.  Abrir el archivo `Simple_DownloadData.ino` con Arduino IDE.
2.  Seleccionar tu placa ESP32 y el puerto COM.
3.  Darle a **Subir**.

No requiere WiFi, ni MQTT, ni RFID. Solo encender y jugar.
