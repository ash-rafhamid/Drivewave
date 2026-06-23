#include <WiFi.h>
#include <WebServer.h>

#define IN1 19
#define IN2 18
#define IN3 5
#define IN4 17

const char* ssid = "RoboCar";
const char* password = "12345678";

WebServer server(80);

void forward()   { digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); }
void backward()  { digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); }
void turnLeft()  { digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); }
void turnRight() { digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); }
void stopCar()   { digitalWrite(IN1, LOW);  digitalWrite(IN2, LOW);  digitalWrite(IN3, LOW);  digitalWrite(IN4, LOW); }

void handleRoot() {
  String html = "";
  html += "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>RoboCar</title>";
  html += "<style>";
  html += "body{background:#111;display:flex;flex-direction:column;align-items:center;justify-content:center;height:100vh;margin:0;font-family:sans-serif;}";
  html += "h2{color:white;margin-bottom:30px;}";
  html += ".grid{display:grid;grid-template-columns:repeat(3,100px);grid-template-rows:repeat(3,100px);gap:10px;}";
  html += "button{width:100px;height:100px;font-size:20px;font-weight:bold;border:none;border-radius:16px;background:#333;color:white;cursor:pointer;}";
  html += "button:active{background:#555;}";
  html += ".empty{background:transparent;}";
  html += "</style></head><body>";
  html += "<h2>RoboCar</h2>";
  html += "<div class='grid'>";
  html += "<div class='empty'></div>";
  html += "<button ontouchstart='send(\"F\")' ontouchend='send(\"S\")' onmousedown='send(\"F\")' onmouseup='send(\"S\")'>FWD</button>";
  html += "<div class='empty'></div>";
  html += "<button ontouchstart='send(\"L\")' ontouchend='send(\"S\")' onmousedown='send(\"L\")' onmouseup='send(\"S\")'>LEFT</button>";
  html += "<button ontouchstart='send(\"S\")' onmousedown='send(\"S\")'>STOP</button>";
  html += "<button ontouchstart='send(\"R\")' ontouchend='send(\"S\")' onmousedown='send(\"R\")' onmouseup='send(\"S\")'>RIGHT</button>";
  html += "<div class='empty'></div>";
  html += "<button ontouchstart='send(\"B\")' ontouchend='send(\"S\")' onmousedown='send(\"B\")' onmouseup='send(\"S\")'>BACK</button>";
  html += "<div class='empty'></div>";
  html += "</div>";
  html += "<script>function send(cmd){fetch('/cmd?val='+cmd);}</script>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleCmd() {
  String cmd = server.arg("val");
  Serial.println("Command: " + cmd);
  if (cmd == "F") forward();
  else if (cmd == "B") backward();
  else if (cmd == "L") turnLeft();
  else if (cmd == "R") turnRight();
  else if (cmd == "S") stopCar();
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopCar();

  WiFi.softAP(ssid, password);
  Serial.println("Hotspot started!");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/cmd", handleCmd);
  server.begin();
  Serial.println("Server started!");
}

void loop() {
  server.handleClient();
}