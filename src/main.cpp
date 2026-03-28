#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "motor.h"
#include "web_ui.h"
#include "wifi_config.h"

ESP8266WebServer server(80);
String inputBuffer;

int parseSpeed(const String& s) {
    int pct = s.toInt();
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    return map(pct, 0, 100, 0, 1023);
}

int getSpeedParam() {
    return parseSpeed(server.arg("speed"));
}

int getSpeedPct() {
    int pct = server.arg("speed").toInt();
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    return pct;
}

void sendJson(const String& msg) {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", "{\"ok\":true,\"msg\":\"" + msg + "\"}");
}

void setupWiFi() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.printf("Connecting to %s", WIFI_SSID);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.printf("Connected! IP: %s\n", WiFi.localIP().toString().c_str());
}

void setupRoutes() {
    server.on("/", []() {
        server.send(200, "text/html", WEB_UI_HTML);
    });

    server.on("/api/forward", []() {
        int speed = getSpeedParam();
        motorForward(speed);
        Serial.printf("HTTP forward %d%%\n", getSpeedPct());
        sendJson("forward " + String(getSpeedPct()) + "%");
    });

    server.on("/api/backward", []() {
        int speed = getSpeedParam();
        motorBackward(speed);
        Serial.printf("HTTP backward %d%%\n", getSpeedPct());
        sendJson("backward " + String(getSpeedPct()) + "%");
    });

    server.on("/api/left", []() {
        int speed = getSpeedParam();
        motorLeft(speed);
        Serial.printf("HTTP left %d%%\n", getSpeedPct());
        sendJson("left " + String(getSpeedPct()) + "%");
    });

    server.on("/api/right", []() {
        int speed = getSpeedParam();
        motorRight(speed);
        Serial.printf("HTTP right %d%%\n", getSpeedPct());
        sendJson("right " + String(getSpeedPct()) + "%");
    });

    server.on("/api/stop", []() {
        motorStop();
        Serial.println("HTTP stop");
        sendJson("stop");
    });

    server.on("/api/status", []() {
        String json = "{\"ok\":true,\"clients\":";
        json += WiFi.RSSI();
        json += ",\"uptime\":";
        json += millis() / 1000;
        json += "}";
        server.sendHeader("Access-Control-Allow-Origin", "*");
        server.send(200, "application/json", json);
    });

    server.begin();
    Serial.println("HTTP server started on port 80");
}

void handleCommand(const String& line) {
    String cmd = line;
    cmd.trim();
    cmd.toLowerCase();

    if (cmd.startsWith("forward")) {
        int speed = parseSpeed(cmd.substring(8));
        motorForward(speed);
        Serial.printf("OK forward %ld%%\n", cmd.substring(8).toInt());
    }
    else if (cmd.startsWith("backward")) {
        int speed = parseSpeed(cmd.substring(9));
        motorBackward(speed);
        Serial.printf("OK backward %ld%%\n", cmd.substring(9).toInt());
    }
    else if (cmd.startsWith("left")) {
        int speed = parseSpeed(cmd.substring(5));
        motorLeft(speed);
        Serial.printf("OK left %ld%%\n", cmd.substring(5).toInt());
    }
    else if (cmd.startsWith("right")) {
        int speed = parseSpeed(cmd.substring(6));
        motorRight(speed);
        Serial.printf("OK right %ld%%\n", cmd.substring(6).toInt());
    }
    else if (cmd == "stop") {
        motorStop();
        Serial.println("OK stop");
    }
    else if (cmd.startsWith("motor ")) {
        String rest = cmd.substring(6);
        int sp1 = rest.indexOf(' ');
        if (sp1 < 0) { Serial.println("ERR usage: motor <a|b> <forward|backward> <speed>"); return; }

        bool isB = (rest.charAt(0) == 'b');
        String rest2 = rest.substring(sp1 + 1);
        int sp2 = rest2.indexOf(' ');

        bool forward = true;
        int speed = 0;
        if (sp2 < 0) {
            forward = (rest2 == "forward");
            if (rest2 == "stop") { speed = 0; }
        } else {
            forward = (rest2.substring(0, sp2) == "forward");
            speed = parseSpeed(rest2.substring(sp2 + 1));
        }

        if (isB) motorSetB(forward, speed);
        else     motorSetA(forward, speed);
        Serial.printf("OK motor %c %s %d\n", isB ? 'B' : 'A', forward ? "fwd" : "bwd", speed);
    }
    else {
        Serial.println("ERR unknown command. Commands: forward|backward|left|right|stop|motor");
    }
}

void setup() {
    Serial.begin(115200);
    motorInit();

    Serial.println();
    Serial.println("=== RoboTank ===");

    setupWiFi();
    setupRoutes();

    Serial.println("Serial + WiFi control ready.");
}

void loop() {
    server.handleClient();

    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n' || c == '\r') {
            if (inputBuffer.length() > 0) {
                handleCommand(inputBuffer);
                inputBuffer = "";
            }
        } else {
            inputBuffer += c;
        }
    }
}
