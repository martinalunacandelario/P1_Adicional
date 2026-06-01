// PRÁCTICA 1 - ADDICIONAL (IA)
//-------------------------------------------------------------------------

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <WebServer.h>

// ============================================
// 🔧 CONFIGURACIÓN WIFI (CAMBIAR)
// ============================================
const char* ssid = "TU_WIFI";
const char* password = "TU_PASS";


#define LED_PIN 48
#define NUM_LEDS 1
Adafruit_NeoPixel pixels(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// ============================================
// 🌐 SERVidor WEB PARA DEPURACIÓN
// ============================================
WebServer server(80);

// Variables para depuración (solo lectura, no afectan tu práctica)
String ultimoColor = "NINGUNO";
int ultimoR = 0, ultimoG = 0, ultimoB = 0;
unsigned long tiempoInicio = 0;
int contadorCiclos = 0;

// ============================================
// 📱 PÁGINA WEB DE DEPURACIÓN
// ============================================
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Depuración Práctica 1</title>
    <style>
        body {
            font-family: 'Arial', sans-serif;
            background: #1a1a1a;
            margin: 0;
            padding: 20px;
            color: #fff;
        }
        .container {
            max-width: 500px;
            margin: 0 auto;
            background: #2d2d2d;
            border-radius: 15px;
            padding: 20px;
            box-shadow: 0 10px 20px rgba(0,0,0,0.3);
        }
        h1 {
            text-align: center;
            color: #4CAF50;
            margin-top: 0;
            font-size: 24px;
        }
        h2 {
            text-align: center;
            color: #888;
            font-size: 18px;
            margin-bottom: 30px;
        }
        .led-preview {
            width: 150px;
            height: 150px;
            margin: 20px auto;
            border-radius: 50%;
            background-color: #000;
            border: 4px solid #444;
            transition: background-color 0.3s;
            box-shadow: 0 0 20px rgba(0,0,0,0.5);
        }
        .info-panel {
            background: #1e1e1e;
            border-radius: 10px;
            padding: 20px;
            margin: 20px 0;
        }
        .info-row {
            display: flex;
            justify-content: space-between;
            padding: 12px 0;
            border-bottom: 1px solid #333;
            font-size: 16px;
        }
        .info-row:last-child {
            border-bottom: none;
        }
        .info-label {
            color: #888;
            font-weight: bold;
        }
        .info-value {
            color: #4CAF50;
            font-family: monospace;
            font-size: 18px;
        }
        .color-box {
            display: inline-block;
            width: 25px;
            height: 25px;
            border-radius: 5px;
            margin-left: 10px;
            vertical-align: middle;
            border: 2px solid #fff;
        }
        .status-badge {
            background: #333;
            padding: 5px 10px;
            border-radius: 5px;
            font-size: 14px;
        }
        .footer {
            text-align: center;
            margin-top: 20px;
            color: #666;
            font-size: 12px;
        }
        .progress-bar {
            width: 100%;
            height: 4px;
            background: #333;
            border-radius: 2px;
            margin: 20px 0;
            overflow: hidden;
        }
        .progress-fill {
            height: 100%;
            background: #4CAF50;
            width: 0%;
            transition: width 0.3s;
        }
        @keyframes pulse {
            0% { opacity: 1; }
            50% { opacity: 0.5; }
            100% { opacity: 1; }
        }
        .live-indicator {
            display: inline-block;
            width: 10px;
            height: 10px;
            background: #4CAF50;
            border-radius: 50%;
            margin-right: 5px;
            animation: pulse 1s infinite;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🔍 DEPURACIÓN PRÁCTICA 1</h1>
        <h2>Monitorización en tiempo real</h2>
        
        <div class="led-preview" id="ledPreview"></div>
        
        <div class="info-panel">
            <div class="info-row">
                <span class="info-label">📊 Estado:</span>
                <span class="info-value">
                    <span class="live-indicator"></span>
                    EN VIVO
                </span>
            </div>
            <div class="info-row">
                <span class="info-label">🎨 Color actual:</span>
                <span class="info-value" id="colorName">NINGUNO</span>
            </div>
            <div class="info-row">
                <span class="info-label">🔴 Rojo:</span>
                <span class="info-value" id="redValue">0</span>
            </div>
            <div class="info-row">
                <span class="info-label">🟢 Verde:</span>
                <span class="info-value" id="greenValue">0</span>
            </div>
            <div class="info-row">
                <span class="info-label">🔵 Azul:</span>
                <span class="info-value" id="blueValue">0</span>
            </div>
            <div class="info-row">
                <span class="info-label">⏱️ Tiempo activo:</span>
                <span class="info-value" id="uptime">0s</span>
            </div>
            <div class="info-row">
                <span class="info-label">🔄 Ciclo #:</span>
                <span class="info-value" id="cycleCount">0</span>
            </div>
            <div class="info-row">
                <span class="info-label">📝 Último mensaje:</span>
                <span class="info-value" id="lastSerial">-</span>
            </div>
            <div class="info-row">
                <span class="info-label">🌐 IP ESP32:</span>
                <span class="info-value" id="ipAddress">192.168.1.xxx</span>
            </div>
        </div>
        
        <div class="progress-bar">
            <div class="progress-fill" id="progressBar"></div>
        </div>
        
        <div class="info-row" style="justify-content: center;">
            <span class="status-badge" id="sequenceStatus">🟢 Secuencia: ROJO</span>
        </div>
        
        <div class="footer">
            Actualización cada 100ms • Práctica 1 • ESP32
        </div>
    </div>

    <script>
        function updateData() {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    // Actualizar preview del LED
                    document.getElementById('ledPreview').style.backgroundColor = 
                        `rgb(${data.r}, ${data.g}, ${data.b})`;
                    
                    // Actualizar valores
                    document.getElementById('colorName').innerText = data.colorName;
                    document.getElementById('redValue').innerText = data.r;
                    document.getElementById('greenValue').innerText = data.g;
                    document.getElementById('blueValue').innerText = data.b;
                    document.getElementById('uptime').innerText = data.uptime;
                    document.getElementById('cycleCount').innerText = data.cycle;
                    document.getElementById('lastSerial').innerText = data.lastSerial;
                    document.getElementById('ipAddress').innerText = data.ip;
                    
                    // Actualizar barra de progreso (simulada)
                    let progress = (data.cycle % 8) * 12.5; // 8 estados, 12.5% cada uno
                    document.getElementById('progressBar').style.width = progress + '%';
                    
                    // Actualizar estado de la secuencia
                    document.getElementById('sequenceStatus').innerHTML = 
                        `🟢 Secuencia: ${data.colorName}`;
                });
        }
        
        // Actualizar cada 100ms para ver los cambios en tiempo real
        setInterval(updateData, 100);
        
        // Carga inicial
        updateData();
    </script>
</body>
</html>
)rawliteral";

// ============================================
// 🌐 MANEJADORES WEB
// ============================================
void handleRoot() {
  server.send(200, "text/html", index_html);
}

void handleStatus() {
  unsigned long segundos = (millis() - tiempoInicio) / 1000;
  unsigned long horas = segundos / 3600;
  unsigned long minutos = (segundos % 3600) / 60;
  segundos = segundos % 60;
  
  String tiempoStr = String(horas) + "h " + String(minutos) + "m " + String(segundos) + "s";
  
  String json = "{";
  json += "\"r\":" + String(ultimoR) + ",";
  json += "\"g\":" + String(ultimoG) + ",";
  json += "\"b\":" + String(ultimoB) + ",";
  json += "\"colorName\":\"" + String(ultimoColor) + "\",";
  json += "\"uptime\":\"" + tiempoStr + "\",";
  json += "\"cycle\":" + String(contadorCiclos) + ",";
  json += "\"lastSerial\":\"" + String(ultimoColor) + "\",";
  json += "\"ip\":\"" + WiFi.localIP().toString() + "\"";
  json += "}";
  
  server.send(200, "application/json", json);
}

void handleNotFound() {
  server.send(404, "text/plain", "404: Not Found");
}

// ============================================
// 🚀 SETUP
// ============================================
void setup() {
  Serial.begin(115200);
  
  pixels.begin();
  pixels.setBrightness(50);
  Serial.println("NeoPixel listo!");

  
  // Conectar a WiFi
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  
  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 30) {
    delay(500);
    Serial.print(".");
    intentos++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi conectado!");
    Serial.print("📡 IP: ");
    Serial.println(WiFi.localIP());
    Serial.println("📱 Abre esta IP en tu móvil para depurar");
  } else {
    Serial.println("\n❌ Error conectando a WiFi");
  }
  
  // Configurar servidor web
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);
  server.begin();
  
  tiempoInicio = millis();
}


void loop() {
  // Atender peticiones web (esto no afecta tu código)
  server.handleClient();
  
  // Encender LED en color ROJO
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));
  pixels.show();
  Serial.println("ROJO");
  // Registrar para depuración
  ultimoColor = "ROJO";
  ultimoR = 255; ultimoG = 0; ultimoB = 0;
  contadorCiclos++;
  delay(500);

  // Apagar LED
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  ultimoColor = "APAGADO";
  ultimoR = 0; ultimoG = 0; ultimoB = 0;
  delay(500);
  
  // Verde
  pixels.setPixelColor(0, pixels.Color(0, 255, 0));
  pixels.show();
  Serial.println("VERDE");
  ultimoColor = "VERDE";
  ultimoR = 0; ultimoG = 255; ultimoB = 0;
  delay(500);

  // Apagar LED
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  ultimoColor = "APAGADO";
  ultimoR = 0; ultimoG = 0; ultimoB = 0;
  delay(500);
  
  // Azul
  pixels.setPixelColor(0, pixels.Color(0, 0, 255));
  pixels.show();
  Serial.println("AZUL");
  ultimoColor = "AZUL";
  ultimoR = 0; ultimoG = 0; ultimoB = 255;
  delay(500);

  // Apagar LED
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  ultimoColor = "APAGADO";
  ultimoR = 0; ultimoG = 0; ultimoB = 0;
  delay(500);
  
  // Blanco
  pixels.setPixelColor(0, pixels.Color(255, 255, 255));
  pixels.show();
  Serial.println("BLANCO");
  ultimoColor = "BLANCO";
  ultimoR = 255; ultimoG = 255; ultimoB = 255;
  delay(500);

  // Apagar LED
  pixels.clear();
  pixels.show();
  Serial.println("APAGADO");
  ultimoColor = "APAGADO";
  ultimoR = 0; ultimoG = 0; ultimoB = 0;
  delay(500);

}

