#include <WiFi.h>
#include <WebServer.h>
const char* ssid = "CESJT";
const char* password = "itisjtsmg";
WiFiServer server(80);
int pote= 34, led= 25, adc, pwm;  
bool led_est = false;
float tension = 0.0;
String pagina_html(float v, bool estadoLed) {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Monitor Tensión</title>
  <style>
    body {
      background-color: red;
      text-align: center;
      font-family: sans-serif;
    }
    .titulo {
      font-family: Courier, monospace;
      font-size: 32px;
      font-weight: bold;
      font-style: italic;
    }
    .borde {
      width: 170px;
      height: 100px;
      border: 5px solid black;
      border-radius: 18px;
      background-color: black;
      margin: 20px auto;
    }
    .pantalla {
      width: 160px;
      height: 90px;
      border: 1px solid black;
      border-radius: 10px;
      background-color: cyan;
      margin: 4px;
      display: flex;
      align-items: center;
      justify-content: center;
    }
    .boton {
      width: 80px;
      height: 45px;
      background-color: yellow;
      color: black;
      border: 2px solid black;
      border-radius: 80px;
      font-size: 16px;
      cursor: pointer;
    }
  </style>
</head>
<body>
  <h1 class="titulo">MONITOR TENSIÓN</h1>
  <div class="borde">
    <div class="pantalla">
        <div class='pantalla'>  Tensión: <span>_TENSION_</span>V</div>
  </div>
  <p><a href='/toggle'><button class='boton'>_BOTON_TEXTO_</button></a></p>
</body>
</html>
)rawliteral";
  return html;
}
void setup() {
  Serial.begin(115200);
  pinMode(led, OUTPUT);
  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  int timeout = 20;
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(500);
    Serial.print(".");
    timeout--;
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFallo la conexion. Reiniciando...");
    delay(1000);
    ESP.restart();
  }
  Serial.println("\nConexion Wi-Fi exitosa!");
  Serial.print("IP del servidor: http://");
  Serial.println(WiFi.localIP());
  server.begin();
}
void loop() {
  adc= analogRead(pote);
  tension = (adc / 4095.0) * 3.3;
  if (led_est) {
    pwm = map(adc, 0, 4095, 0, 255);
    ledcAttachPin(led, 0);
    ledcSetup(0, 5000, 8); 
    ledcWrite(0, pwm);
  } else {
    ledcWrite(0, 0); 
  }
  WiFiClient client = server.available();
  if (!client) return;
  Serial.println("\n[Nuevo Cliente Conectado]");
  String header = "";
  String currentLine = "";
  while (client.connected()) {
    if (client.available()) {
      char c = client.read();
      header += c;
      if (c == '\n') {
        if (currentLine.length() == 0) {
          if (header.indexOf("GET /toggle") >= 0) {
            led_est = !led_est;
          }
          client.println("HTTP/1.1 200 OK");
          client.println("Content-type:text/html");
          client.println("Connection: close");
          client.println();
          client.print(pagina_html(tension, led_est));
          break;
        } else {
          currentLine = "";
        }
      } else if (c != '\r') {
        currentLine += c;
      }
    }
  }
  client.stop();
  Serial.println("[Cliente Desconectado]");
}