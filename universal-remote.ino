/*
Eric Smith and www.elegoo.com
2016.12.9, 2025.10.8

Watches for an IR power signal from one remote and transmits 
the power signal of a different remote. This way, an A/V reciever's 
remote can be configured in Apple TV settings to control the Apple TV and, 
with this device, turn off both the TV and reciever with one button.
*/

const int IR_RECEIVE_PIN = 11;
const int IR_SEND_PIN = 3;

#include "IRremote.h"

void translateIR() {
// takes action based on IR code received
// describing Remote IR codes 
  switch(IrReceiver.decodedIRData.decodedRawData) {
    case 0xD52A817E: Serial.println("YAMAHA Power"); IrSender.sendNECMSB(0x20DF10EF, 32); break;
    case 0x20DF10EF: Serial.println("LG Power"); break;
    case 0xFFFFFFFF: Serial.println(" REPEAT"); break;  
    default: Serial.println(" other button   ");
  }// End Case

  Serial.println(IrReceiver.decodedIRData.decodedRawData);
  delay(500); // Do not get immediate repeat
} //END translateIR

void setup() {
  Serial.begin(9600);
  Serial.println("IR Receiver Button Decode"); 
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  IrSender.begin(IR_SEND_PIN);
}

void loop() {
   if (IrReceiver.decode()) // have we received an IR signal?
  {
    translateIR(); 
    IrReceiver.resume(); // receive the next value
  }  

}