# Práctica 1 - Control de NeoPixel con Monitorización Web (ESP32)

## Descripción

Esta práctica consiste en el control de un LED RGB NeoPixel conectado a un ESP32. El programa realiza una secuencia automática de colores (rojo, verde, azul y blanco) alternándolos con estados apagados cada 500 ms.

Además, se implementa un servidor web integrado en el ESP32 que permite visualizar en tiempo real el estado actual del LED desde cualquier dispositivo conectado a la misma red WiFi.

El objetivo principal es aprender el funcionamiento básico de:

- Control de LEDs RGB NeoPixel.
- Uso de la comunicación serie para depuración.
- Conexión WiFi en ESP32.
- Creación de un servidor web embebido.
- Visualización de datos en tiempo real mediante una interfaz web.

---

# Hardware utilizado

- ESP32
- 1 LED NeoPixel RGB
- Cable USB para programación y alimentación

## Conexiones

| Componente   | Pin ESP32 |
|------------  |-----------|
| NeoPixel DIN | GPIO 48   |
| Alimentación | 5V        |
| GND          | GND       |

---

# Librerías utilizadas

```cpp
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <WebServer.h>
```

## Función de cada librería

- **Arduino.h**: Funciones básicas de Arduino.
- **Adafruit_NeoPixel.h**: Control del LED RGB NeoPixel.
- **WiFi.h**: Gestión de la conexión WiFi.
- **WebServer.h**: Implementación del servidor web.

---

# Configuración WiFi

Antes de cargar el programa es necesario configurar las credenciales de la red:

```cpp
const char* ssid = "TU_WIFI";
const char* password = "TU_PASS";
```

Estas variables deben modificarse con el nombre y contraseña de la red WiFi disponible.

---

# Funcionamiento general

Al arrancar el sistema:

1. Se inicializa el puerto serie.
2. Se inicializa el NeoPixel.
3. Se conecta el ESP32 a la red WiFi.
4. Se inicia el servidor web.
5. Comienza la secuencia cíclica de colores.

La secuencia ejecutada es:

```text
ROJO    -> 500 ms
APAGADO -> 500 ms

VERDE   -> 500 ms
APAGADO -> 500 ms

AZUL    -> 500 ms
APAGADO -> 500 ms

BLANCO  -> 500 ms
APAGADO -> 500 ms
```

Posteriormente la secuencia vuelve a comenzar indefinidamente.

---

# Variables de monitorización

El programa almacena información de depuración para mostrarla en la página web:

```cpp
String ultimoColor;
int ultimoR;
int ultimoG;
int ultimoB;
unsigned long tiempoInicio;
int contadorCiclos;
```

Estas variables permiten conocer:

- Último color mostrado.
- Valores RGB actuales.
- Tiempo de funcionamiento.
- Número de ciclos ejecutados.

---

# Servidor Web

El ESP32 crea un servidor HTTP en el puerto 80.

## Ruta principal

```text
/
```

Muestra una página web con:

- Estado del sistema.
- Vista previa del color actual.
- Valores RGB.
- Tiempo de actividad.
- Contador de ciclos.
- Dirección IP del ESP32.

## Ruta de estado

```text
/status
```

Devuelve la información en formato JSON.

Ejemplo:

```json
{
  "r":255,
  "g":0,
  "b":0,
  "colorName":"ROJO",
  "uptime":"0h 0m 12s",
  "cycle":5,
  "lastSerial":"ROJO",
  "ip":"192.168.1.100"
}
```

Esta información es utilizada por JavaScript para actualizar la interfaz en tiempo real.

---

# Interfaz Web

La página web incorpora:

### Vista del LED

Representación visual del color actual.

### Estado en vivo

Indicador que confirma que la comunicación con el ESP32 sigue activa.

### Información mostrada

- Color actual.
- Valor rojo.
- Valor verde.
- Valor azul.
- Tiempo activo.
- Número de ciclos.
- Último mensaje enviado por serie.
- Dirección IP.

### Barra de progreso

Representa visualmente el avance dentro de la secuencia de colores.

---

# Comunicación Serie

Durante la ejecución se envían mensajes al monitor serie:

```text
ROJO
APAGADO
VERDE
APAGADO
AZUL
APAGADO
BLANCO
APAGADO
```

Esto permite verificar fácilmente el comportamiento del programa.

---

# Estructura principal del código

## setup()

Se ejecuta una única vez al arrancar el sistema.

Funciones principales:

- Inicialización del puerto serie.
- Configuración del NeoPixel.
- Conexión WiFi.
- Inicio del servidor web.
- Registro de rutas HTTP.

## loop()

Se ejecuta continuamente.

Funciones principales:

- Atender peticiones web mediante:

```cpp
server.handleClient();
```

- Ejecutar la secuencia de colores.
- Actualizar variables de monitorización.
- Enviar mensajes al monitor serie.

---

# Acceso a la interfaz web

Una vez conectado a la red WiFi, el ESP32 mostrará por el monitor serie una dirección IP similar a:

```text
192.168.1.100
```

Para acceder a la interfaz:

1. Conectar un ordenador o móvil a la misma red WiFi.
2. Abrir un navegador web.
3. Introducir la dirección IP mostrada.
4. Visualizar la monitorización en tiempo real.

---

# Objetivos alcanzados

- Control básico de un LED RGB NeoPixel.
- Uso de retardos temporales mediante `delay()`.
- Comunicación serie para depuración.
- Conexión WiFi con ESP32.
- Creación de un servidor web embebido.
- Intercambio de información en formato JSON.
- Actualización dinámica de una página web mediante JavaScript.

