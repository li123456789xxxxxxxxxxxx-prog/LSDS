#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "Robo_LSDS";
const char* password = "12345678";

ESP8266WebServer server(80);

// Definição dos pinos expandidos para relés e lâmpadas
const int pinLedAzul = 2;   // LED Interno (GPIO2 / D4)
const int pinPino4 = 4;     // GPIO 4 (D2) - Relé / Lâmpada 1
const int pinPino5 = 5;     // GPIO 5 (D1) - Relé / Lâmpada 2
const int pinPino12 = 12;   // GPIO 12 (D6) - Relé / Lâmpada 3
const int pinPino14 = 14;   // GPIO 14 (D5) - Relé / Lâmpada 4
const int pinPino13 = 13;   // GPIO 13 (D7) - Relé / Lâmpada 5

void handleRoot() {
  String pagina = "<html lang='pt-br'><head><meta charset='UTF-8'><title>Robo LSDS - Painel Expandido</title>";
  pagina += "<style>";
  pagina += "body{background:#0d0d0d; color:#fff; font-family:sans-serif; text-align:center; margin:0; padding:15px;}";
  pagina += "h1{color:#ff4081; font-size:22px;}";
  
  // Estilo do rostinho com animação de mudança de 10 cores em ciclo fluido
  pagina += "#face{display:flex; justify-content:center; gap:40px; margin:20px 0;}";
  pagina += ".eye{width:60px; height:80px; border-radius:30px; animation: piscar 3.5s infinite, mudarCor 15s infinite;box-shadow: 0 0 15px currentColor;}";
  pagina += "@keyframes piscar { 0%, 90%, 100% { transform: scaleY(1); } 95% { transform: scaleY(0.08); } }";
  pagina += "@keyframes mudarCor {";
  pagina += "  0% { background-color: #ff4081; color: #ff4081; }";
  pagina += "  10% { background-color: #ff5252; color: #ff5252; }";
  pagina += "  20% { background-color: #ff7043; color: #ff7043; }";
  pagina += "  30% { background-color: #ffa726; color: #ffa726; }";
  pagina += "  40% { background-color: #ffee58; color: #ffee58; }";
  pagina += "  50% { background-color: #66bb6a; color: #66bb6a; }";
  pagina += "  60% { background-color: #26a69a; color: #26a69a; }";
  pagina += "  70% { background-color: #29b6f6; color: #29b6f6; }";
  pagina += "  80% { background-color: #ab47bc; color: #ab47bc; }";
  pagina += "  90% { background-color: #ec407a; color: #ec407a; }";
  pagina += "  100% { background-color: #ff4081; color: #ff4081; }";
  pagina += "}";

  pagina += ".grid{display:flex; flex-wrap:wrap; justify-content:center; gap:10px; max-width:600px; margin:0 auto;}";
  pagina += ".container{flex: 1 1 45%; min-width: 250px; background: #1a1a1a; padding: 12px; border-radius: 10px; border: 1px solid #333;}";
  pagina += "h3{margin: 2px 0 10px 0; color: #ff4081; font-size: 15px;}";
  pagina += ".btn{padding:10px 16px; font-size:14px; margin:4px; cursor:pointer; border:none; border-radius:6px; font-weight:bold; display:inline-block; transition: 0.1s;}";
  pagina += ".btn:active{transform: scale(0.95);}";
  pagina += ".btn-on{background-color:#00e676; color:#000;}";
  pagina += ".btn-off{background-color:#ff5252; color:#fff;}";
  pagina += "</style>";
  
  // Script AJAX para resposta instantânea sem reload
  pagina += "<script>";
  pagina += "function controlar(acao) {";
  pagina += "  var xhttp = new XMLHttpRequest();";
  pagina += "  xhttp.open('GET', acao, true);";
  pagina += "  xhttp.send();";
  pagina += "}";
  pagina += "</script>";
  
  pagina += "</head><body>";
  pagina += "<h1>Painel de Controle Expandido - LSDS</h1>";
  pagina += "<div id='face'><div class='eye'></div><div class='eye'></div></div>";

  pagina += "<div class='grid'>";

  // Bloco LED Azul (GPIO 2)
  pagina += "<div class='container'><h3>LED Azul (Interno)</h3>";
  pagina += "<button class='btn btn-on' onclick=\"controlar('/azul_on')\">LIGAR</button>";
  pagina += "<button class='btn btn-off' onclick=\"controlar('/azul_off')\">DESLIGAR</button></div>";

  // Bloco Pino 4 (D2) - Relé 1
  pagina += "<div class='container'><h3>L&acirc;mpada / Rel&eacute; 1 (D2)</h3>";
  pagina += "<button class='btn btn-on' onclick=\"controlar('/pino4_on')\">LIGAR</button>";
  pagina += "<button class='btn btn-off' onclick=\"controlar('/pino4_off')\">DESLIGAR</button></div>";

  // Bloco Pino 5 (D1) - Relé 2
  pagina += "<div class='container'><h3>L&acirc;mpada / Rel&eacute; 2 (D1)</h3>";
  pagina += "<button class='btn btn-on' onclick=\"controlar('/pino5_on')\">LIGAR</button>";
  pagina += "<button class='btn btn-off' onclick=\"controlar('/pino5_off')\">DESLIGAR</button></div>";

  // Bloco Pino 12 (D6) - Relé 3
  pagina += "<div class='container'><h3>L&acirc;mpada / Rel&eacute; 3 (D6)</h3>";
  pagina += "<button class='btn btn-on' onclick=\"controlar('/pino12_on')\">LIGAR</button>";
  pagina += "<button class='btn btn-off' onclick=\"controlar('/pino12_off')\">DESLIGAR</button></div>";

  // Bloco Pino 14 (D5) - Relé 4
  pagina += "<div class='container'><h3>L&acirc;mpada / Rel&eacute; 4 (D5)</h3>";
  pagina += "<button class='btn btn-on' onclick=\"controlar('/pino14_on')\">LIGAR</button>";
  pagina += "<button class='btn btn-off' onclick=\"controlar('/pino14_off')\">DESLIGAR</button></div>";

  // Bloco Pino 13 (D7) - Relé 5
  pagina += "<div class='container'><h3>L&acirc;mpada / Rel&eacute; 5 (D7)</h3>";
  pagina += "<button class='btn btn-on' onclick=\"controlar('/pino13_on')\">LIGAR</button>";
  pagina += "<button class='btn btn-off' onclick=\"controlar('/pino13_off')\">DESLIGAR</button></div>";

  pagina += "</div>";
  pagina += "</body></html>";

  server.send(200, "text/html", pagina);
}

void setup() {
  Serial.begin(115200);
  
  // Configuração dos pinos como saída
  pinMode(pinLedAzul, OUTPUT);
  digitalWrite(pinLedAzul, HIGH);

  pinMode(pinPino4, OUTPUT);
  digitalWrite(pinPino4, LOW);

  pinMode(pinPino5, OUTPUT);
  digitalWrite(pinPino5, LOW);

  pinMode(pinPino12, OUTPUT);
  digitalWrite(pinPino12, LOW);

  pinMode(pinPino14, OUTPUT);
  digitalWrite(pinPino14, LOW);

  pinMode(pinPino13, OUTPUT);
  digitalWrite(pinPino13, LOW);

  // Inicia o Access Point Wi-Fi
  WiFi.softAP(ssid, password);
  
  // Rotas do Servidor Web
  server.on("/", handleRoot);
  
  // Rotas independentes para cada botão expandido
  server.on("/azul_on", []() { digitalWrite(pinLedAzul, LOW); server.send(200, "text/plain", "OK"); });
  server.on("/azul_off", []() { digitalWrite(pinLedAzul, HIGH); server.send(200, "text/plain", "OK"); });

  server.on("/pino4_on", []() { digitalWrite(pinPino4, HIGH); server.send(200, "text/plain", "OK"); });
  server.on("/pino4_off", []() { digitalWrite(pinPino4, LOW); server.send(200, "text/plain", "OK"); });

  server.on("/pino5_on", []() { digitalWrite(pinPino5, HIGH); server.send(200, "text/plain", "OK"); });
  server.on("/pino5_off", []() { digitalWrite(pinPino5, LOW); server.send(200, "text/plain", "OK"); });

  server.on("/pino12_on", []() { digitalWrite(pinPino12, HIGH); server.send(200, "text/plain", "OK"); });
  server.on("/pino12_off", []() { digitalWrite(pinPino12, LOW); server.send(200, "text/plain", "OK"); });

  server.on("/pino14_on", []() { digitalWrite(pinPino14, HIGH); server.send(200, "text/plain", "OK"); });
  server.on("/pino14_off", []() { digitalWrite(pinPino14, LOW); server.send(200, "text/plain", "OK"); });

  server.on("/pino13_on", []() { digitalWrite(pinPino13, HIGH); server.send(200, "text/plain", "OK"); });
  server.on("/pino13_off", []() { digitalWrite(pinPino13, LOW); server.send(200, "text/plain", "OK"); });

  server.begin();
}

void loop() {
  server.handleClient();
}
