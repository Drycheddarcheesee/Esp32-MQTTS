#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// -----------------------------
//  CONFIGURACIÓN DE RED Wi-Fi
// -----------------------------
const char* ssid = "tussid";  
const char* password = "tupassword";  

// -----------------------------
//  DATOS DEL BROKER HIVEMQ CLOUD
// -----------------------------
//  Estos datos los obtienes en tu cuenta HiveMQ Cloud (Cluster Overview)
const char* mqtt_server   = "7142753e5c234bc1a928eaf96196ba34.s1.eu.hivemq.cloud";  // URL de cluster
const int   mqtt_port     = 8883;                                                   // Puerto seguro (TLS)
const char* mqtt_user     = "Manolo";                                              // Usuario MQTT del cluster
const char* mqtt_pass     = "Manolo1$$$";                                          //  Contraseña MQTT del cluster

// -----------------------------
//  CONFIGURACIÓN DE MQTT
// -----------------------------
WiFiClientSecure espClient;     // Cliente seguro TLS
PubSubClient client(espClient); // Cliente MQTT
unsigned long lastMsg = 0;

// -----------------------------
//  TÓPICOS MQTT
// -----------------------------
const char* topic_temp = "planta/temperatura";  // Tópico del sensor 1
const char* topic_hum  = "planta/humedad";      // Tópico del sensor 2

// -----------------------------
//  CERTIFICADO RAÍZ (TLS)
// -----------------------------
static const char *root_ca PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)EOF";

// -----------------------------
//  FUNCIÓN DE CALLBACK: se ejecuta al recibir mensajes
// -----------------------------
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("\n Mensaje recibido en [");
  Serial.print(topic);
  Serial.print("]: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

// -----------------------------
// RECONEXIÓN AUTOMÁTICA AL BROKER
// -----------------------------
void reconnect() {
  while (!client.connected()) {
    Serial.print("Intentando conectar a HiveMQ...");
    String clientId = "ESP32Client-" + String(random(0xffff), HEX);

    // Intenta conexión segura con usuario y contraseña
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println(" Conectado al broker HiveMQ Cloud");
      client.subscribe("planta/comandos"); // Ejemplo de subscripción (opcional)
    } else {
      Serial.print(" Error rc=");
      Serial.print(client.state());
      Serial.println(" — Reintentando en 5s...");
      delay(5000);
    }
  }
}

// -----------------------------
// PUBLICAR MENSAJES MQTT
// -----------------------------
void publishMessage(const char* topic, String payload, boolean retained) {
  if (client.publish(topic, payload.c_str(), retained)) {
    Serial.print("Publicado [");
    Serial.print(topic);
    Serial.print("] => ");
    Serial.println(payload);
  } else {
    Serial.println(" Error al publicar mensaje");
  }
}

// -----------------------------
// CONFIGURACIÓN INICIAL
// -----------------------------
void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.print("Conectando a WiFi: ");
  Serial.println(ssid);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n WiFi conectado");
  Serial.print("📡 IP: ");
  Serial.println(WiFi.localIP());

  // Configurar certificado y broker seguro
  espClient.setCACert(root_ca);
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

// -----------------------------
// BUCLE PRINCIPAL
// -----------------------------
void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  // Simular sensores cada 3 segundos
  unsigned long now = millis();
  if (now - lastMsg > 3000) {
    lastMsg = now;

    // Temperatura simulada (20–30 °C)
    float temperatura = random(200, 300) / 10.0;
    publishMessage(topic_temp, String(temperatura), true);

    // Humedad simulada (40–80 %)
    float humedad = random(400, 800) / 10.0;
    publishMessage(topic_hum, String(humedad), true);
  }
}
