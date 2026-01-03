#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>

#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 4

#define LORA_FREQ 433E6
#define LORA_SF 7
#define LORA_SYNC 0xA5

#define SLAVE_ADDR 8   // Teensy will request data from this ESP32


int8_t rx_data[8];


void sendData() 
{
    Wire.write((uint8_t*)rx_data, 8);
}

void setup() 
{
    Serial.begin(115200);
    Wire.begin(SLAVE_ADDR);
    Wire.onRequest(sendData); // Teensy will call this
    LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

    if (!LoRa.begin(LORA_FREQ)) 
    {
        Serial.println("Starting LoRa failed!");
        while (1);
    }

    LoRa.setSpreadingFactor(LORA_SF);
    // LoRa.setTxPower(20);
    LoRa.setSyncWord(LORA_SYNC);

    Serial.println("Rover ESP Ready - LoRa Receiver");
}

void loop() 
{
    int packetSize = LoRa.parsePacket();
    
    if (packetSize >= 8)  
    {
        // for (int i = 0; i < 13; i++)
        // {
        //     rx_data[i] = LoRa.read();
        // }
        int i = 0;
        while(LoRa.available() && i>=0){
            rx_data[i] = LoRa.read();
            i++;
        
        }
        Serial.println(
            (String)"NAV || BTN:" + (int8_t)rx_data[0] +
            "  X:" + (int8_t)rx_data[1] +
            "  Y:" + (int8_t)rx_data[2]+
            "  || ARM  ||  BTN:" + rx_data[3] +
            "  LX:" + rx_data[4] +
            "  LY:" + rx_data[5] +
            "  RY:" + rx_data[6] +
            "  Omega :" + rx_data[7]
        );
    }

    delay(5);
}


