// LENTERA end-to-end radio test. Same LoRa setup as LENTERA_Transmitter.ino.
// Sends real-format SOS_REPORT test packets (message_id LNT-TEST-...) at several
// TX powers and counts the SOS_ACKs the Pi sends back. Temporary; reflash after.
#include <SPI.h>
#include <LoRa.h>

#define LORA_SS 5
#define LORA_RST 14
#define LORA_DIO0 26

const int POWERS[] = {2, 5, 8, 11, 14, 17};
const int PER_STEP = 4;
const uint32_t ACK_WAIT_MS = 6000;
uint32_t counter = 0;

bool waitForAck(const String& mid, int& rssi, float& snr) {
  LoRa.receive();
  uint32_t until = millis() + ACK_WAIT_MS;
  while (millis() < until) {
    int sz = LoRa.parsePacket();
    if (sz) {
      String in; while (LoRa.available()) in += (char)LoRa.read();
      rssi = LoRa.packetRssi(); snr = LoRa.packetSnr();
      if (in.indexOf("SOS_ACK") >= 0 && in.indexOf(mid) >= 0) return true;
      Serial.printf("   (other packet %d B RSSI=%d: %.60s)\n", sz, rssi, in.c_str());
    }
    delay(2);
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("\n=== LENTERA end-to-end radio test ===");
  SPI.begin(18, 19, 23, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(433E6)) { Serial.println("INIT FAILED"); while (true) delay(1000); }
  LoRa.setSyncWord(0x34);
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.setPreambleLength(8);
  LoRa.disableCrc();
  Serial.println("INIT OK");
}

void loop() {
  for (int p : POWERS) {
    LoRa.setTxPower(p);
    int acks = 0;
    for (int i = 0; i < PER_STEP; i++) {
      char mid[32];
      snprintf(mid, sizeof(mid), "LNT-TEST-P%02d-%03lu", p, (unsigned long)counter++);
      // Same shape and size (~220 B) as a real report from the field node.
      String payload = String("{\"type\":\"SOS_REPORT\",\"message_id\":\"") + mid +
        "\",\"status\":\"Baru\",\"node_pengirim\":\"NODE-E49019470968\"," +
        "\"latitude\":-6.360211,\"longitude\":106.820218,\"victim_count\":1," +
        "\"location_accuracy\":9.9,\"location_source\":\"PHONE_GPS\"}";
      LoRa.beginPacket();
      LoRa.print(payload);
      LoRa.endPacket();
      int rssi = 0; float snr = 0;
      bool ok = waitForAck(mid, rssi, snr);
      if (ok) acks++;
      Serial.printf("TX p=%2d dBm %s (%u B) -> %s", p, mid, payload.length(), ok ? "ACK" : "no ack");
      if (ok) Serial.printf(" (ACK RSSI=%d SNR=%.1f)", rssi, snr);
      Serial.println();
    }
    Serial.printf("RESULT power=%2d dBm: %d/%d acknowledged\n", p, acks, PER_STEP);
  }
  Serial.println("SWEEP DONE");
  delay(5000);
}
