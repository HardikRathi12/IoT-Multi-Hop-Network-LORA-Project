/*
  LoRa Duplex communication

  Sends a message every half second, and polls continually
  for new incoming messages. Implements a one-byte addressing scheme,
  with 0xFF as the broadcast address.

  Uses readString() from Stream class to read payload. The Stream class'
  timeout may affect other functuons, like the radio's callback. For an

  created 28 April 2017
  by Tom Igoe
*/
#include <SPI.h>              // include libraries
#include <LoRa.h>


#define SCK_PIN 18   // D18 -> GPIO18 
#define MISO_PIN 19  // D19 -> GPIO19
#define MOSI_PIN 23  // D23 -> GPIO23
#define SS_PIN 27    // D27 -> GPIO27 (NSS)
#define RST_PIN 25   // D25 -> GPIO25 (RESET)
#define DIO0_PIN 26  // D26 -> GPIO26 (DIO0)

byte localAddress = 0x02;     // address of this device
byte prev_node_address = 0x01;
byte next_node_address = 0x03;
long lastSendTime = 0;        // last send time

void setup() {
  Serial.begin(9600);                   // initialize serial
  while (!Serial);

  Serial.println("LoRa Duplex");

  // override the default CS, reset, and IRQ pins (optional)
  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
  SPI.begin();

  if (!LoRa.begin(433E6)) {             // initialize ratio at 433 MHz
    Serial.println("LoRa init failed. Check your connections.");
    while (true);                       // if failed, do nothing
  }

  Serial.println("LoRa init succeeded.");
}

void loop() {
  onReceive(LoRa.parsePacket());
}

void onReceive(int packetSize) {
  if (packetSize == 0) return;          // if there's no packet, return

  // read packet header bytes:
  byte for_whom = LoRa.read();          // recipient address
  byte from_whom = LoRa.read();            // sender address
  byte incomingMsgId = LoRa.read();     // incoming msg ID

  String incoming = "";
  if(from_whom == prev_node_address){
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }

    Serial.println("Forwarding message..");
    Serial.println("Received from: 0x" + String(from_whom, HEX));
    Serial.println("Sent to: 0x" + String(for_whom, HEX));
    Serial.println("Message ID: " + String(incomingMsgId));
    Serial.println("Message: " + incoming);
    Serial.println("RSSI: " + String(LoRa.packetRssi()));
    Serial.println("Snr: " + String(LoRa.packetSnr()));
    Serial.println();

    // Forwarding to next node
    LoRa.beginPacket();                   // start packet
    LoRa.write(for_whom);              // add destination address
    LoRa.write(localAddress);             // add sender address
    LoRa.write(incomingMsgId);                 // add message ID
    LoRa.print(incoming);                 // add payload
    LoRa.endPacket();                     // finish packet and send it
  }
}

