#include "LedControlModule.h"
#include "MeshService.h"
#include "NodeDB.h"
#include "Router.h"
#include "configuration.h"
#include "main.h"
#include <Arduino.h>

// Definizione dei pin (GPIO3 e GPIO10)
#define PIN_LED1 3
#define PIN_LED2 10

// Nome del canale di controllo (case-insensitive, senza spazi)
#ifndef LED_CONTROL_CHANNEL_NAME
#define LED_CONTROL_CHANNEL_NAME "ledctrl"
#endif

// Puntatore globale per essere richiamato dal loop()
LedControlModule *ledControlModule = NULL;

// Costruttore: inizializza i pin e li porta a stato spento (LOW)
LedControlModule::LedControlModule()
    : SinglePortModule("ledcontrol", meshtastic_PortNum_TEXT_MESSAGE_APP) {
  pinMode(PIN_LED1, OUTPUT);
  pinMode(PIN_LED2, OUTPUT);
  turnOffLed(1);
  turnOffLed(2);

  ledControlModule = this;
}

// Funzione helper per inviare una risposta testuale al mittente originale
void LedControlModule::sendResponse(const meshtastic_MeshPacket &request, const String &message) {
  meshtastic_MeshPacket *reply = allocDataPacket();
  if (!reply) {
    LOG_ERROR("LedControlModule: impossibile allocare pacchetto di risposta\n");
    return;
  }

  reply->to = NODENUM_BROADCAST;     // Invia a tutti sul canale (incluso il mittente)
  reply->channel = request.channel;  // Stesso canale criptato
  size_t len = message.length();
  if (len > sizeof(reply->decoded.payload.bytes))
    len = sizeof(reply->decoded.payload.bytes);
  memcpy(reply->decoded.payload.bytes, message.c_str(), len);
  reply->decoded.payload.size = len;
  reply->decoded.portnum = meshtastic_PortNum_TEXT_MESSAGE_APP;

  service->sendToMesh(reply);
  LOG_DEBUG("LedControlModule: risposta broadcast inviata sul canale %d: '%s'\n", request.channel,
            message.c_str());
}

// Gestione dei messaggi in arrivo
ProcessMessage LedControlModule::handleReceived(const meshtastic_MeshPacket &mp) {
  // Accetta solo messaggi di testo
  if (mp.decoded.portnum != meshtastic_PortNum_TEXT_MESSAGE_APP) {
    return ProcessMessage::CONTINUE;
  }

  // Estrae il contenuto testuale
  char *message = (char *)mp.decoded.payload.bytes;
  size_t messageLen = mp.decoded.payload.size;

  // Verifica che il messaggio arrivi sul canale dedicato "ledctrl"
  auto &ch = channels.getByIndex(mp.channel);
  if (strcasecmp(ch.settings.name, LED_CONTROL_CHANNEL_NAME) != 0) {
    LOG_DEBUG("LedControlModule: messaggio ignorato (canale: %s, atteso: %s)\n", ch.settings.name,
              LED_CONTROL_CHANNEL_NAME);
    return ProcessMessage::CONTINUE;
  }

  // Normalizza il comando: rimuove spazi, converte in maiuscolo
  String command = String(message).substring(0, messageLen);
  command.trim();
  command.replace(" ", "");
  command.toUpperCase();

  LOG_DEBUG("LedControlModule: comando ricevuto: '%s'\n", command.c_str());

  // Esecuzione dei comandi
  if (command == "LED1") {
    turnOnLed(1);
    return ProcessMessage::STOP;
  } else if (command == "LED2") {
    turnOnLed(2);
    return ProcessMessage::STOP;
  } else if (command == "HELP") {
    String helpMsg = "Comandi disponibili: LED1, LED2, HELP";
    sendResponse(mp, helpMsg);
    return ProcessMessage::STOP;
  }

  // Comando non riconosciuto: lascia che altri moduli lo processino
  return ProcessMessage::CONTINUE;
}

// Funzione chiamata periodicamente dal loop() per gestire lo spegnimento automatico
void LedControlModule::update() {
  uint32_t now = millis();
  if (led1OffTime != 0 && now >= led1OffTime) {
    turnOffLed(1);
    led1OffTime = 0;
  }
  if (led2OffTime != 0 && now >= led2OffTime) {
    turnOffLed(2);
    led2OffTime = 0;
  }
}

// Accensione LED (logica attiva alta: HIGH = acceso)
void LedControlModule::turnOnLed(int ledNumber) {
  if (ledNumber == 1) {
    digitalWrite(PIN_LED1, HIGH);
    led1OffTime = millis() + LED_ON_TIME_MS;
    LOG_DEBUG("LED1 acceso\n");
  } else if (ledNumber == 2) {
    digitalWrite(PIN_LED2, HIGH);
    led2OffTime = millis() + LED_ON_TIME_MS;
    LOG_DEBUG("LED2 acceso\n");
  }
}

// Spegnimento LED (LOW = spento)
void LedControlModule::turnOffLed(int ledNumber) {
  if (ledNumber == 1) {
    digitalWrite(PIN_LED1, LOW);
    LOG_DEBUG("LED1 spento\n");
  } else if (ledNumber == 2) {
    digitalWrite(PIN_LED2, LOW);
    LOG_DEBUG("LED2 spento\n");
  }
}

