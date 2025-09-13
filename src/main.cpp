#include "Arduino.h"
#include "eGizmo_PBOT2018.h"

String cmd;
eGizmo_PBOT2018 frieren;

void setup(){

  Serial.begin(9600);
  frieren.BEGIN();
  frieren.ALLOFF();
  frieren.SPEED(MOTOR_BOTH, 150);
}

void loop(){

  while(Serial.available()){

    delay(10);
    char btval = Serial.read();
    cmd += btval;

  }

  if(cmd.length() > 0){

    Serial.println(cmd);

    if (cmd == "F") {

      frieren.DIRECTION(MOTOR_BOTH, MOTOR_FWD);

    }else if (cmd == "B"){


      frieren.DIRECTION(MOTOR_BOTH, MOTOR_REV);

    }else if (cmd == "L"){

      frieren.DIRECTION(MOTOR_A, MOTOR_REV);
      frieren.DIRECTION(MOTOR_B, MOTOR_FWD);

    }else if (cmd == "R"){

      frieren.DIRECTION(MOTOR_A, MOTOR_FWD);
      frieren.DIRECTION(MOTOR_B, MOTOR_REV);

    }else if (cmd == "X"){

      frieren.ALLON();


    }else if (cmd == "C"){

      frieren.ALLOFF();

    }else{


    }

    cmd = "";

  }

  
}
