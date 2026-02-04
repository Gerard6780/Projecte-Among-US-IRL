# Among Us IRL - Device Firmware (ESP32)

Este repositorio contiene el firmware para los módulos de juego "Among Us IRL" basados en ESP32.

## 1. Arquitectura del Sistema (FSM)

El sistema opera mediante una Máquina de Estados Finitos (FSM) que gestiona el flujo del juego:

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> AUTHORIZING : Card Detected
    AUTHORIZING --> GAME_RUNNING : MQTT "ALLOW" / "SABOTAGE"
    AUTHORIZING --> IDLE : MQTT "DENY" / Timeout
    GAME_RUNNING --> RESULT : Win / Lose / Timeout
    RESULT --> IDLE : After Delay
```

## 2. Descripción de Hardware

**Base:** ESP32 Dev Module
**RFID:** MFRC522 (VSPI)

| Componente | Pin ESP32 | Función |
| :--- | :--- | :--- |
| **RFID SDA (SS)** | GPIO 21 | Chip Select |
| **RFID SCK** | GPIO 18 | Clock |
| **RFID MOSI** | GPIO 23 | Data In |
| **RFID MISO** | GPIO 19 | Data Out |
| **RFID RST** | GPIO 22 | Reset |
| **LED Estado** | GPIO 2 | Indicador de Estado |

### Minijuego 1: Conexión de Energía (Wires)
Seleccionar `#define GAME_TYPE_WIRES` en `Config.h`.

| Componente | Pines | Notas |
| :--- | :--- | :--- |
| **Cables (Inputs)** | 32, 33, 25, 26 | Conectar a GND para activar |
| **LED OK** | 14 | Indica éxito |
| **LED ERROR** | 27 | Indica fallo/sabotaje |

### Minijuego 2: Simón Dice (Simon)
Seleccionar `#define GAME_TYPE_SIMON` en `Config.h`.

| Componente | Pines | Notas |
| :--- | :--- | :--- |
| **Botones** | 34, 35, 32, 33 | Pulsadores a GND |
| **LEDs Juego** | 25, 26, 27, 14 | Feedback visual |

## 3. Integración con Backend (MQTT)

El dispositivo se comunica mediante MQTT.

**Broker Config:** Editar en `src/Config.h` (`MQTT_SERVER`, `MQTT_PORT`, etc.)

### Flujo de Mensajes:

1. **Solicitud de Autorización (Publicado por ESP32):**
   Topic: `amongus/device/{DEVICE_ID}/auth`
   ```json
   {
     "device_id": "wires_01",
     "player_id": "A1B2C3D4",
     "task_type": "WIRES"
   }
   ```

2. **Respuesta del Servidor (Suscrito por ESP32):**
   Topic: `amongus/device/{DEVICE_ID}/response`
   
   *   **Autorizar:**
       ```json
       { "access": "ALLOW" }
       ```
   *   **Sabotaje:**
       ```json
       { "access": "SABOTAGE" }
       ```
       *Efecto:* En Wires, la combinación cambia. En Simon, los LEDs muestran la secuencia invertida.
   *   **Denegar:**
       ```json
       { "access": "DENY" }
       ```

3. **Resultado del Juego (Publicado por ESP32):**
   Topic: `amongus/device/{DEVICE_ID}/result`
   ```json
   {
     "device_id": "wires_01",
     "player_id": "A1B2C3D4",
     "result": "SUCCESS", // o "FAIL"
     "duration": 12500
   }
   ```

## 4. Instrucciones de Uso

1.  **Configurar:** Editar `src/Config.h` con las credenciales WiFi y el tipo de juego deseado.
2.  **Compilar:** Usar PlatformIO (`pio run -t upload`) o Arduino IDE.
3.  **Backend:** Asegurarse de que el broker MQTT esté activo y el backend escuche los topics.
