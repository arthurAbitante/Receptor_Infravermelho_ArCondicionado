#include <IRremote.hpp>

#define IR_RECEIVE_PIN 11

void setup() {
    Serial.begin(9600);

      pinMode(7, OUTPUT);                              // LED verde
      pinMode(6, OUTPUT);                              // LED vermelho
             
    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

    Serial.println("Pronto");
}

void loop() {

    if (IrReceiver.decode()) {

        Serial.print("Protocolo: ");
        Serial.println(IrReceiver.decodedIRData.protocol);

        Serial.print("HEX: ");
        Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

        if(IrReceiver.decodedIRData.decodedRawData == 0x57){
              digitalWrite(6, HIGH);                         // acende ou apaga LED vermelho (D07)
              delay(1000);
              digitalWrite(7, LOW);                         // acende ou apaga LED vermelho (D07)
              delay(1000);
        }

        if(IrReceiver.decodedIRData.decodedRawData == 0x77){
              digitalWrite(7, HIGH);                         // acende ou apaga LED vermelho (D07)
              delay(1000);
              digitalWrite(6, LOW);                         // acende ou apaga LED vermelho (D07)
              delay(1000);
        }

        IrReceiver.resume();
    }
}