#include <Arduino.h>
#include <rpcWiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <SensirionI2cSht4x.h>
#include <TFT_eSPI.h>

// -----------------------------------------------------------------------------
// CONFIGURATION DU WIFI ET DU SERVEUR MQTT
// Remplacez les valeurs ci-dessous avant le téléversement sur votre Wio Terminal.
// -----------------------------------------------------------------------------
const char* ssid = "VOTRE_SSID_WIFI";
const char* password = "VOTRE_MOT_DE_PASSE_WIFI";
const char* mqtt_server = "ADRESSE_IP_DU_SERVEUR_MQTT";
const int mqtt_port = 1883; // Port MQTT par défaut : 1883

// -----------------------------------------------------------------------------
// OBJETS UTILISES PAR LE PROGRAMME
// -----------------------------------------------------------------------------
SensirionI2cSht4x sht4x;
WiFiClient wioClient;
PubSubClient client(wioClient);
TFT_eSPI tft;

unsigned long lastMsg = 0;
const unsigned long MSG_INTERVAL = 5000;

// Se connecte au réseau Wi-Fi.
void setup_wifi() {
    tft.fillScreen(TFT_BLACK);
    tft.setCursor(0, 0);
    tft.setTextSize(2);
    tft.println("Connexion WiFi...");

    WiFi.begin(ssid, password);

    // Attend la connexion au réseau.
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    tft.println("WiFi OK!");
    tft.println(WiFi.localIP());
    delay(1000);
}

// Se reconnecte au serveur MQTT si la connexion est perdue.
void reconnect() {
    while (!client.connected()) {
        Serial.print("Connexion MQTT...");

        if (client.connect("WioTerminalClient")) {
            Serial.println("Connecte");
        } else {
            Serial.print("Echec, code=");
            Serial.print(client.state());
            delay(5000);
        }
    }
}

void setup() {
    Serial.begin(115200);

    // Initialise l'écran.
    tft.begin();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);

    // Initialise le bus I2C et le capteur SHT40.
    Wire.begin();
    sht4x.begin(Wire, 0x44);

    // Vérifie que le capteur répond.
    uint32_t serialNumber;
    if (sht4x.serialNumber(serialNumber)) {
        Serial.println("Erreur: capteur SHT40 introuvable!");
        tft.drawString("Erreur Capteur!", 10, 100);

        // Garde l'appareil sur cet écran si le capteur est absent.
        while (true) {
            delay(1000);
        }
    }

    // Initialise le Wi-Fi et MQTT.
    setup_wifi();
    client.setServer(mqtt_server, mqtt_port);

    tft.fillScreen(TFT_BLACK);
}

void loop() {
    if (!client.connected()) {
        reconnect();
    }

    client.loop();

    unsigned long now = millis();
    if (now - lastMsg > MSG_INTERVAL) {
        lastMsg = now;

        float temperature = 0.0;
        float humidity = 0.0;

        // Demande une nouvelle mesure au capteur SHT40.
        uint16_t error = sht4x.measureHighPrecision(temperature, humidity);

        if (error == 0) {
            // Convertit les mesures en texte pour les publier sur MQTT.
            char tempStr[8];
            char humStr[8];
            dtostrf(temperature, 1, 2, tempStr);
            dtostrf(humidity, 1, 2, humStr);

            client.publish("temperature", tempStr);
            client.publish("humidite", humStr);

            // Affiche les valeurs sur l'écran du Wio Terminal.
            tft.fillScreen(TFT_BLACK);

            tft.setTextSize(2);
            tft.setTextColor(TFT_WHITE);
            tft.drawString("Monitoring", 10, 10);

            tft.setTextSize(3);
            tft.setTextColor(TFT_RED);
            tft.drawString("Temp: " + String(temperature, 1) + " C", 10, 60);

            tft.setTextColor(TFT_BLUE);
            tft.drawString("Hum: " + String(humidity, 1) + " %", 10, 100);

            Serial.println("Donnees mises a jour.");
        } else {
            Serial.println("Erreur pendant la mesure du capteur.");
        }
    }
}