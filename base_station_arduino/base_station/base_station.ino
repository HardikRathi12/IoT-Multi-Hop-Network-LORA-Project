/*Created by Siddharth Ganesh and Hardik Rathi*/

#include <SPI.h>              // include libraries
#include <LoRa.h>
#include <DHT.h>

#define DHTPIN 7  // Pin connected to the DHT11 data pin

#define DHTTYPE DHT11  

DHT dht(DHTPIN, DHTTYPE);

#define SCK_PIN 13   // D18 -> GPIO18 
#define MISO_PIN 12  // D19 -> GPIO19
#define MOSI_PIN 11  // D23 -> GPIO23
#define SS_PIN 4    // D27 -> GPIO27 (NSS)
#define RST_PIN 10   // D25 -> GPIO25 (RESET)
#define DIO0_PIN 2  // D26 -> GPIO26 (DIO0)

String outgoing;              // outgoing message

byte msgCount = 0;            // count of outgoing messages
byte localAddress = 0x00;     // address of this device
byte destination = 0x03;      // destination to send to
long lastSendTime = 0;        // last send time
int interval = 1000;          // interval between sends

void setup() {
  Serial.begin(9600);                   // initialize serial
  while (!Serial);

  Serial.println("LoRa Duplex");

  // override the default CS, reset, and IRQ pins (optional)
  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
  SPI.begin();
  dht.begin();

  if (!LoRa.begin(433E6)) {             // initialize ratio at 433 MHz
    Serial.println("LoRa init failed. Check your connections.");
    while (true);                       // if failed, do nothing
  }

  Serial.println("LoRa init succeeded.");
}

void loop() {
  if (millis() - lastSendTime > interval) {
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();
    
    if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

    String message = "Temperature: " + String(temperature) + " °C, Humidity: " + String(humidity) + " %";
    sendMessage(message);
    Serial.println("Sending " + message);
    lastSendTime = millis();            // timestamp the message
    interval = random(1000) + 1000;    // 2-3 seconds
  }
}

void sendMessage(String outgoing) {
  LoRa.beginPacket();                   // start packet
  LoRa.write(destination);              // add destination address
  LoRa.write(localAddress);             // add sender address
  LoRa.write(msgCount);                 // add message ID
  LoRa.print(outgoing);                 // add payload
  LoRa.endPacket();                     // finish packet and send it
  msgCount++;                           // increment message ID
}
