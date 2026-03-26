#include <WiFi.h>
#include <HTTPClient.h>
#include <WifiClientSecure.h>

// credenciais da rede industriais

const char* ssid = "iPhone de Pedro";
const char* password = "24092007@";
const int PIN_LED_VERDE = 19;
const int PIN_LED_VERMELHO = 18;


//url teste
const char* serverName = "";

void setup(){
    Serial.begin(115200);
    WiFi.begin(ssid, password);
    Serial.print("Conectando WiFi");
    pinMode(PIN_LED_VERDE, OUTPUT);
    pinMode(PIN_LED_VERMELHO, OUTPUT);


    while (WiFi.status() != WL_CONNECTED){
      delay(500);
      Serial.print(".");
    }
    Serial.println("\nConectado com sucesso!");
}

void loop(){
  if(WiFi.status() == WL_CONNECTED){
    WiFiClientSecure *client = new WiFiClientSecure;
    if(client){
      client -> setInsecure();
      HTTPClient https;
      Serial.print("[HTTPS] Iniciando requisição... \n");

      if (https.begin(*client, serverName)){
        int httpCode = https.GET();

        if(httpCode > 0){
          Serial.printf("[HTTPS] Código de Resposta: %d\n", httpCode);
          if(httpCode == HTTP_CODE_OK){
            digitalWrite(PIN_LED_VERDE, HIGH);
            digitalWrite(PIN_LED_VERMELHO, LOW);
            String payload = https.getString();
            Serial.println("Conteúdo recebido: ");
            Serial.println(payload);
            delay(1000);
          }
        }else{
          Serial.printf("[HTTPS] Falha na requisição, erro: %s\n", https.errorToString(httpCode).c_str());
          digitalWrite(PIN_LED_VERMELHO, HIGH);
          digitalWrite(PIN_LED_VERDE, LOW);
          delay(1000);
        }
        https.end();
      }else {
          Serial.printf("[HTTPS] Não foi possível concectar ao servidor \n");
          digitalWrite(PIN_LED_VERMELHO, HIGH);
          digitalWrite(PIN_LED_VERDE, LOW); 
        }
        delete client;
    }
    delay(10000);
  }
}