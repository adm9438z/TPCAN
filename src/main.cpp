#include <Arduino.h>
#include <CAN.h>
#define TX_GPIO_NUM 18
#define RX_GPIO_NUM 4

void onReceive(int packetSize);

void setup()
{
  Serial.begin(115200);
  Serial.println("Emission CAN");
  // Set the pins
  CAN.setPins(RX_GPIO_NUM, TX_GPIO_NUM);
  // start the CAN bus at 250 kbps
  if (!CAN.begin(250E3))
  {
    Serial.println("Starting CAN failed!");
    while (1)
      ;
  }
  CAN.onReceive(onReceive);
}
void loop()
{
  // send packet: id is 11 bits, packet can contain up to 8 bytes of data
  Serial.print("Sending packet ... ");
  CAN.beginPacket(0x123);
  CAN.write(255);
  CAN.write(255);
  CAN.endPacket();
  Serial.println("done");
  delay(1000);
}
void onReceive(int packetSize)
{
  // received a packet
  Serial.print("Received ");
  if (CAN.packetExtended()) {
    Serial.print("extended ");
  }
  if (CAN.packetRtr()) {
    // Remote transmission request, packet contains no data
    Serial.print("RTR ");

  }
  Serial.print("packet with id 0x");
  Serial.print(CAN.packetId(), HEX);
  if (CAN.packetRtr()) {
    Serial.print(" and requested length ");
    Serial.println(CAN.packetDlc());
  } else {
    Serial.print(" and length ");
    Serial.println(packetSize);
    // only print packet data for non-RTR packets
    while (CAN.available()) {
      Serial.print((char)CAN.read());
    }
    Serial.println();
  }
  Serial.println();
}