#include <WiFi.h>
#include <WebServer.h>
const char* ssid = "CESJT";
const char* password = "itisjtsmg";
WiFiServer server(80); 
int ledRojo = 25;
int ledAmarillo = 26;
int ledVerde = 27;
String modo = "Ninguno";
String pagina_html(String modo) {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Semáforo</title>
  <style>
    body {
      background-color: white;
      text-align: center;
      font-family: sans-serif;
    }
    .titulo {
      font-family: Impact, sans-serif;
      font-size: 45px;
      font-weight: bold;
      text-decoration: underline;
    }
    .boton {
      display: block;
      width: 200px;
      height: 200px;
      margin: 10px auto;
      border: 3px solid black;
      border-radius: 100px;
      font-size: 23px;
      color: black;
      cursor: pointer;
    }
    .lento { background-color: red; }
    .normal { background-color: yellow; }
    .rapido { background-color: green; }
    .emergencia { background-color: orange; }
    span {
      font-size: 20px;
    }
  </style>
</head>
<body>
  <h1 class="titulo">SEMAFORO</h1>
  <p>Seleccione el modo de su semáforo:</p>

  <a href="/lento"><button class="boton lento">Lento</button></a>
  <a href="/normal"><button class="boton normal">Normal</button></a>
  <a href="/rapido"><button class="boton rapido">Rápido</button></a>
  <a href="/emergencia"><button class="boton emergencia">Emergencia</button></a>

  <p><span>Modo: <b>)rawliteral";

  html += modo;
  html += R"rawliteral(</b></span></p>
</body>
</html>
)rawliteral";
  return html;
}
void setup() {
  Serial.begin(115200);
  pinMode(ledRojo, OUTPUT);
  pinMode(ledAmarillo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  digitalWrite(ledRojo, LOW);
  digitalWrite(ledAmarillo, LOW);
  digitalWrite(ledVerde, LOW);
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

void loop(){
  WiFiClient client = server.available();
  if (!client) {
    return;
  }
  Serial.println("\n[Nuevo Cliente Conectado]");
  String header = "";
  String currentLine = "";
  while (client.connected()) {
    if (client.available()) {
      char c = client.read();
      header += c;
      if (c == '\n') {
        if(currentLine.length() == 0) {
          if (header.indexOf("GET /lento") >= 0) {
              modo = "Lento";
              digitalWrite(ledVerde, LOW);
              digitalWrite(ledRojo, HIGH); 
              delay(70000);
              digitalWrite(ledRojo, LOW);
              digitalWrite(ledAmarillo, HIGH); 
              delay(3000);
              digitalWrite(ledAmarillo, LOW);
              digitalWrite(ledVerde, HIGH); 
              delay(50000);
          } else if (header.indexOf("GET /normal") >= 0) {
              modo = "Normal";
              digitalWrite(ledVerde, LOW);
              digitalWrite(ledRojo, HIGH); 
              delay(45000);
              digitalWrite(ledRojo, LOW);
              digitalWrite(ledAmarillo, HIGH); 
              delay(2000);
              digitalWrite(ledAmarillo, LOW);
              digitalWrite(ledVerde, HIGH); delay(65000);
          } else if (header.indexOf("GET /rapido") >= 0) {
              modo = "Rápido";
              digitalWrite(ledVerde, LOW);
              digitalWrite(ledRojo, HIGH); 
              delay(20000);
              digitalWrite(ledRojo, LOW);
              digitalWrite(ledAmarillo, HIGH); 
              delay(1000);
              digitalWrite(ledAmarillo, LOW);
              digitalWrite(ledVerde, HIGH); 
              delay(40000);
          } else if (header.indexOf("GET /emergencia") >= 0) {
              modo = "Emergencia";
              digitalWrite(ledVerde, LOW);
              digitalWrite(ledRojo, HIGH);
              digitalWrite(ledAmarillo, HIGH);
              delay(1500);
              digitalWrite(ledRojo, LOW);
              digitalWrite(ledAmarillo, LOW);
              delay(1500);
          }
          client.println("HTTP/1.1 200 OK");
          client.println("Content-type:text/html");
          client.println("Connection: close");
          client.println();
          client.print(pagina_html(modo));
          break;
        }else{
          currentLine = "";
        }
      }else if(c != '\r') {
        currentLine += c;
      }
    }
  }
  client.stop();
  Serial.println("[Cliente Desconectado]");
}