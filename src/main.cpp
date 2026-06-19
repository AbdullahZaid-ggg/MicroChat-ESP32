#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include "webpage.h"

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
    if (type == WS_EVT_DATA) {
        AwsFrameInfo *info = (AwsFrameInfo*)arg;
        
        if (info->opcode == WS_TEXT) {
            data[len] = 0;
            String rawMessage = (char*)data;

            // استخراج اسم المستخدم والرسالة بناءً على الفاصل "|||"
            int separatorIndex = rawMessage.indexOf("|||");
            if (separatorIndex != -1) {
                String username = rawMessage.substring(0, separatorIndex);
                String messageText = rawMessage.substring(separatorIndex + 3);

                // الحصول على الـ IP الخاص بالجهاز الذي أرسل الرسالة الآن
                String clientIP = client->remoteIP().toString();

                // تركيب الرسالة النهائية لتوزيعها: [Name (192.168.1.X)]: Hello
                String formattedMessage = "[" + username + " (" + clientIP + ")]: " + messageText;

                // إرسال الرسالة المنسقة للجميع ما عدا المرسل نفسه
                for (auto const& c : server->getClients()) {
                    if (c->id() != client->id() && c->status() == WS_CONNECTED) {
                        c->text(formattedMessage);
                    }
                }
            }
        }
    }
}

void setup() {
    Serial.begin(115200);
    
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected.");
    Serial.print("Chat link: http://");
    Serial.println(WiFi.localIP());

    ws.onEvent(onWsEvent);
    server.addHandler(&ws);

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send_P(200, "text/html", index_html);
    });

    server.begin();
}

void loop() {
    ws.cleanupClients();
}