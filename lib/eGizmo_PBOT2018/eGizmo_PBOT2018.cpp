/*
  eGizmo_PBOT2018.cpp - eGizmo_PBOT2018 library for Wiring - implementation
  Copyright (c) 2018 e-Gizmo Mechatronix Central
  Codes by Sir Henry
  Rewritten for eGizmo_PBOT2018 library by Roma.  All right reserved.
*/

#include "eGizmo_PBOT2018.h"
#include "Wire.h"

#define SERVO_MIN() (MIN_PULSE_WIDTH - this->min * 4)
#define SERVO_MAX() (MAX_PULSE_WIDTH - this->max * 4)


eGizmo_PBOT2018::eGizmo_PBOT2018(){
  MOTORA_ACTIVE = false;
  MOTORB_ACTIVE = false;

  this->SETSERVO1();
  this->SETSERVO2();
  this->SETSERVO3();
  this->SETSERVO4();
}

// Public Methods ////////s//////////////////////////////////////////////////////
// Functions available in Wiring sketches, this library, and other libraries
void eGizmo_PBOT2018::BEGIN()
{
  Wire.begin();
  eGizmo_PBOT2018::ALLON();
}

/* Motor Controls */

// Switch ON the motor driver
void  eGizmo_PBOT2018::ALLON() {
  twi_send(25, TWI_MON, 0, P_NONE);
}

// switch off the motor driver (all motors)
void  eGizmo_PBOT2018::ALLOFF() {
  twi_send(25, TWI_MOFF, 0, P_NONE);
}

// set motor speed
//  whichmotor = MOTOR_A, MOTOR_B, or MOTOR_BOTH
// speed = 0 to 255
// 0 = full stop
// Tip: To ensure motor run at low speed settings, start with a high speed for a fraction of a second
// and then set to the desired low speed

void eGizmo_PBOT2018::SPEED(uint8_t  whichmotor, uint8_t speed) {
  uint8_t convertedSpeed = ~speed;

  switch(whichmotor){
	case MOTOR_A:
	  if(speed == 0){
		    MOTORA_ACTIVE = false;
	  }else{
  		if(!MOTORA_ACTIVE){
  		  twi_send(25, TWI_MSPEEDA, ~(255), P_BYTE);
  		  delay(10);
  		}else if(speed < MINMOTORSPEED){
        twi_send(25, TWI_MSPEEDA, ~(255), P_BYTE);
        delay(10);
      }

		  MOTORA_ACTIVE = true;
	  }
	  twi_send(25, TWI_MSPEEDA, convertedSpeed, P_BYTE);

	break;

	case MOTOR_B:
	  if(speed == 0){
		    MOTORB_ACTIVE = false;
	  }else{
		  if(!MOTORB_ACTIVE){
  		  twi_send(25, TWI_MSPEEDB, ~(255), P_BYTE);
  		  delay(10);
		  }else if(speed < MINMOTORSPEED){
        twi_send(25, TWI_MSPEEDB, ~(255), P_BYTE);
        delay(10);
      }

		  MOTORB_ACTIVE = true;
	  }
	  twi_send(25, TWI_MSPEEDB, convertedSpeed, P_BYTE);
	break;

	case MOTOR_BOTH:

	  if(speed == 0){
  		MOTORA_ACTIVE = false;
  		MOTORB_ACTIVE = false;
	  }else{
  		int delayer = 0;
  		if(!MOTORA_ACTIVE){
  		  twi_send(25, TWI_MSPEEDA, ~(255), P_BYTE);
  		  delayer = 10;
  		}else if(speed < MINMOTORSPEED){
        twi_send(25, TWI_MSPEEDA, ~(255), P_BYTE);
        delay(10);
      }

  		if(!MOTORB_ACTIVE){
  		  twi_send(25, TWI_MSPEEDB, ~(255), P_BYTE);
  		  delayer = 10;
  		}else if(speed < MINMOTORSPEED){
        twi_send(25, TWI_MSPEEDB, ~(255), P_BYTE);
        delay(10);
      }

  		MOTORA_ACTIVE = true;
  		MOTORB_ACTIVE = true;
	  }

	  twi_send(25, TWI_MSPEEDA, convertedSpeed, P_BYTE);
	  twi_send(25, TWI_MSPEEDB, convertedSpeed, P_BYTE);
	break;
  }//switch

  /* PREV VER
  if (whichmotor == MOTOR_A) {
	twi_send(25, TWI_MSPEEDA, speed, P_BYTE);
  }
  if (whichmotor == MOTOR_B) {
	twi_send(25, TWI_MSPEEDB, speed, P_BYTE);
  }
  if (whichmotor == MOTOR_BOTH) {
	twi_send(25, TWI_MSPEEDB, speed, P_BYTE);
	twi_send(25, TWI_MSPEEDA, speed, P_BYTE);
  }
  */
}//void

// set motor direction
//  whichmotor = MOTOR_A, MOTOR_B, or MOTOR_BOTH
// dir = MOTOR_FWD or MOTOR_REV

void eGizmo_PBOT2018::DIRECTION(uint8_t whichmotor, bool dir) {

  switch(whichmotor){
	case MOTOR_A:
	  if(dir){
		twi_send(25, TWI_MFWDA, 0, P_NONE);
	  }else{
		twi_send(25, TWI_MREVA, 0, P_NONE);
	  }
	break;

	case MOTOR_B:
	  if(dir){
		twi_send(25, TWI_MFWDB, 0, P_NONE);
	  }else{
		twi_send(25, TWI_MREVB, 0, P_NONE);
	  }
	break;

	case MOTOR_BOTH:
	  if (dir){
		twi_send(25, TWI_MFWDA, 0, P_NONE);
		twi_send(25, TWI_MFWDB, 0, P_NONE);
	  }else{
		twi_send(25, TWI_MREVA, 0, P_NONE);
		twi_send(25, TWI_MREVB, 0, P_NONE);
	  }
	break;

  }//switch

  /* PREV
  if (whichmotor == MOTOR_A) {
	if (dir) twi_send(25, TWI_MFWDA, 0, P_NONE);
	else twi_send(25, TWI_MREVA, 0, P_NONE);
  }
  if (whichmotor == MOTOR_B) {
	if (dir) twi_send(25, TWI_MFWDB, 0, P_NONE);
	else twi_send(25, TWI_MREVB, 0, P_NONE);
  }
  if (whichmotor == MOTOR_BOTH) {
	if (dir) {
	  twi_send(25, TWI_MFWDA, 0, P_NONE);
	  twi_send(25, TWI_MFWDB, 0, P_NONE);
	}
	else {
	  twi_send(25, TWI_MREVA, 0, P_NONE);
	  twi_send(25, TWI_MREVB, 0, P_NONE);
	}
  }
  */
}//void

/*
  Servo Control
	whichservo  - 1 to 4 ,ignore other values
	pulsewidth  - 500 to 2499 (us)
		  - value less than 500 stops the servo PWM generator
		  - the pulsewidth converted to degrees from 0 to 180.
*/
void  eGizmo_PBOT2018::SERVO(uint8_t  whichservo, uint16_t pulsewidth) {

  if((whichservo >= 1) && (whichservo <= 4)){
	if(pulsewidth < MIN_PULSE_WIDTH){
		pulsewidth = constrain(pulsewidth, 0, 180);

		pulsewidth = map(pulsewidth,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	twi_send(25, whichservo + 0x1F, pulsewidth, P_INT);
  }//if

  /* PREV
  if ((whichservo > 0) & (whichservo < 5)) {

	if(pulsewidth < MIN_PULSE_WIDTH){
	  if(pulsewidth < 0) pulsewidth = 0;
	  if(pulsewidth > 180) pulsewidth =180;
	  pulsewidth = map(pulsewidth,0,180,SERVO_MIN(), SERVO_MAX());
	}
	  twi_send(25, whichservo + 0x1F, pulsewidth, P_INT);
  }
  */
}//void

/*
  Sensors
*/

// Read collision sensors
// input and output: sensor varaiable name (type struct csense)
//

boolean eGizmo_PBOT2018::COL1_RIGHT() {
  return (twi_read(25, TWI_READCOL) & 0x01);

  /* PREV
  if(twi_read(25, TWI_READCOL) & 0x01)
	return true;
  else
	return false;
  */
}//bool

boolean eGizmo_PBOT2018::COL2_CENTER() {
  return (twi_read(25, TWI_READCOL) & 0x02);

  /* PREV
  if(twi_read(25, TWI_READCOL) & 0x02)
	return true;
  else
	return false;
  */
}//bool

boolean eGizmo_PBOT2018::COL3_LEFT() {
  return (twi_read(25, TWI_READCOL) & 0x04);

  /* PREV
  if(twi_read(25, TWI_READCOL) & 0x04)
	return true;
  else
	return false;
  */
}//bool


// Read line sensors
// input and output: sensor varaiable name (type struct lsense)

boolean eGizmo_PBOT2018::LS1_LEFT() {
  return (twi_read(25, TWI_READLINE) & 0x01);

  /* PREV
  if(twi_read(25, TWI_READLINE) & 0x01)
	return true;
  else
	return false;
  */
}//bool

boolean eGizmo_PBOT2018::LS2_CENTER() {
  return (twi_read(25, TWI_READLINE) & 0x02);

  /* PREV
  if(twi_read(25, TWI_READLINE) & 0x02)
	return true;
  else
	return false;
  */
}//bool

boolean eGizmo_PBOT2018::LS3_RIGHT() {
  return (twi_read(25, TWI_READLINE) & 0x04);

  /* PREV
  if(twi_read(25, TWI_READLINE) & 0x04)
	return true;
  else
	return false;
  */
}//bool



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//VER2 FUNCTIONS

void eGizmo_PBOT2018::PS2MOTORCONTROL(uint8_t dataX, uint8_t dataY){
	//TODO: INVERT Y AXIS

	if(dataY > IDLEJSVALUE){
		//REVERSE
			this->DIRECTION(MOTOR_BOTH, MOTOR_REV);

			if(dataX > IDLEJSVALUE){
				//RIGHT
					//this->SPEED(MOTOR_B, ( (map(dataX, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) - (map(dataY, MAXJSVALUE, IDLEJSVALUE+1, MINMOTORSPEED, MAXMOTORSPEED) ) ));
					this->SPEED(MOTOR_B, ( (map(dataX, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) * (map(dataY, MAXJSVALUE, IDLEJSVALUE+1, MINMOTORSPEEDPRECENT, 100)/100 ) ));
					this->SPEED(MOTOR_A, map(dataY, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));

			}else if(dataX < IDLEJSVALUE){
				//LEFT
					this->SPEED(MOTOR_B, map(dataY, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));
          this->SPEED(MOTOR_A, ((map(dataX, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) * (map(dataY, MAXJSVALUE, IDLEJSVALUE+1, MINMOTORSPEEDPRECENT, 100)/100 ) ));
					//this->SPEED(MOTOR_A, ((map(dataX, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) - (map(dataY, MAXJSVALUE, IDLEJSVALUE+1, MINMOTORSPEED, MAXMOTORSPEED))));

			}else{
				//X == IDLEJSVALUE
					this->SPEED(MOTOR_BOTH, map(dataY, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));
			}

	}else if(dataY < IDLEJSVALUE){
		//FORWARD
			this->DIRECTION(MOTOR_BOTH, MOTOR_FWD);
			if(dataX > IDLEJSVALUE){
				//RIGHT
          this->SPEED(MOTOR_A, map(dataY, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));
          this->SPEED(MOTOR_B, ( (map(dataX, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) * (map(dataY, MINJSVALUE, IDLEJSVALUE-1, MINMOTORSPEEDPRECENT, 100)/100 ) ));
          //this->SPEED(MOTOR_B, ((map(dataX, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) - (map(dataY, MINJSVALUE, IDLEJSVALUE-1, MINMOTORSPEED, MAXMOTORSPEED))));

			}else if(dataX < IDLEJSVALUE){
				//LEFT
          //this->SPEED(MOTOR_A, ((map(dataX, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) - (map(dataY, MINJSVALUE, IDLEJSVALUE-1, MINMOTORSPEED, MAXMOTORSPEED))));
          this->SPEED(MOTOR_A, ((map(dataX, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED)) * (map(dataY, MINJSVALUE, IDLEJSVALUE-1, MINMOTORSPEEDPRECENT, 100)/100 ) ));
  				this->SPEED(MOTOR_B, map(dataY, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));

			}else{
				//X == IDLEJSVALUE
					this->SPEED(MOTOR_BOTH, map(dataY, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));
			}

	}else{
		//IDLE Y== IDLEJSVALUE
			if(dataX > IDLEJSVALUE){
				//RIGHT
					this->DIRECTION(MOTOR_A, MOTOR_FWD);
					this->DIRECTION(MOTOR_B, MOTOR_REV);

					this->SPEED(MOTOR_BOTH, map(dataX, IDLEJSVALUE+1, MAXJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));

				}else if(dataX < IDLEJSVALUE){
				//LEFT
					this->DIRECTION(MOTOR_A, MOTOR_REV);
					this->DIRECTION(MOTOR_B, MOTOR_FWD);

					this->SPEED(MOTOR_BOTH, map(dataX, IDLEJSVALUE-1, MINJSVALUE, MINMOTORSPEED, MAXMOTORSPEED));

			}else{
				//X == IDLEJSVALUE
					this->SPEED(MOTOR_BOTH, 0); //STOP
			}

	}

}//void

void eGizmo_PBOT2018::FORWARD(uint8_t fwdSpeed){
	this->DIRECTION(MOTOR_BOTH, MOTOR_FWD);
	this->SPEED(MOTOR_BOTH, fwdSpeed);
}//void

void eGizmo_PBOT2018::FORWARD(uint8_t Lspeed, uint8_t Rspeed){
	this->DIRECTION(MOTOR_BOTH, MOTOR_FWD);
	this->SPEED(MOTOR_A, Lspeed);
	this->SPEED(MOTOR_B, Rspeed);
}//void

void eGizmo_PBOT2018::REVERSE(uint8_t revSpeed){
	this->DIRECTION(MOTOR_BOTH, MOTOR_REV);
	this->SPEED(MOTOR_BOTH, revSpeed);
}//void

void eGizmo_PBOT2018::REVERSE(uint8_t Lspeed, uint8_t Rspeed){
	this->DIRECTION(MOTOR_BOTH, MOTOR_REV);
	this->SPEED(MOTOR_A, Lspeed);
	this->SPEED(MOTOR_B, Rspeed);
}//void

void eGizmo_PBOT2018::STOP(void){
	this->SPEED(MOTOR_BOTH, 0);
}//void

void eGizmo_PBOT2018::SPINRIGHT(uint8_t spinSpeed){
	this->DIRECTION(MOTOR_A, MOTOR_FWD);
	this->DIRECTION(MOTOR_B, MOTOR_REV);
	this->SPEED(MOTOR_BOTH, spinSpeed);
}//void

void eGizmo_PBOT2018::SPINLEFT(uint8_t spinSpeed){
	this->DIRECTION(MOTOR_A, MOTOR_REV);
	this->DIRECTION(MOTOR_B, MOTOR_FWD);
	this->SPEED(MOTOR_BOTH, spinSpeed);
}//void

void eGizmo_PBOT2018::SETSERVO1(uint16_t minVal, uint16_t maxVal, uint16_t homeVal){
	if(minVal < MIN_PULSE_WIDTH){
		minVal = constrain(minVal, 0, 180);
		minVal = map(minVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(maxVal < MIN_PULSE_WIDTH){
		maxVal = constrain(maxVal, 0, 180);
		maxVal = map(maxVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(homeVal < MIN_PULSE_WIDTH){
		homeVal = constrain(homeVal, 0, 180);
		homeVal = map(homeVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	this->servo1Max = maxVal;
	this->servo1Min = minVal;
	this->servo1Home = homeVal;
}

void eGizmo_PBOT2018::SETSERVO2(uint16_t minVal, uint16_t maxVal, uint16_t homeVal){
	if(minVal < MIN_PULSE_WIDTH){
		minVal = constrain(minVal, 0, 180);
		minVal = map(minVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(maxVal < MIN_PULSE_WIDTH){
		maxVal = constrain(maxVal, 0, 180);
		maxVal = map(maxVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(homeVal < MIN_PULSE_WIDTH){
		homeVal = constrain(homeVal, 0, 180);
		homeVal = map(homeVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	this->servo2Max = maxVal;
	this->servo2Min = minVal;
	this->servo2Home = homeVal;
}

void eGizmo_PBOT2018::SETSERVO3(uint16_t minVal, uint16_t maxVal, uint16_t homeVal){
	if(minVal < MIN_PULSE_WIDTH){
		minVal = constrain(minVal, 0, 180);
		minVal = map(minVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(maxVal < MIN_PULSE_WIDTH){
		maxVal = constrain(maxVal, 0, 180);
		maxVal = map(maxVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(homeVal < MIN_PULSE_WIDTH){
		homeVal = constrain(homeVal, 0, 180);
		homeVal = map(homeVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	this->servo3Max = maxVal;
	this->servo3Min = minVal;
	this->servo3Home = homeVal;
}

void eGizmo_PBOT2018::SETSERVO4(uint16_t minVal, uint16_t maxVal, uint16_t homeVal){
	if(minVal < MIN_PULSE_WIDTH){
		minVal = constrain(minVal, 0, 180);
		minVal = map(minVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(maxVal < MIN_PULSE_WIDTH){
		maxVal = constrain(maxVal, 0, 180);
		maxVal = map(maxVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	if(homeVal < MIN_PULSE_WIDTH){
		homeVal = constrain(homeVal, 0, 180);
		homeVal = map(homeVal,0,180,SERVO_MIN(), SERVO_MAX());
	}//if

	this->servo4Max = maxVal;
	this->servo4Min = minVal;
	this->servo4Home = homeVal;
}

void eGizmo_PBOT2018::SERVO1(uint16_t position){
	if(position < MIN_PULSE_WIDTH){
		position = constrain(position, 0, 180);
		position = map(position,0,180,SERVO_MIN(), SERVO_MAX());
	}//if
	twi_send(25, 1 + 0x1F, position, P_INT);
}


void eGizmo_PBOT2018::SERVO2(uint16_t position){
	if(position < MIN_PULSE_WIDTH){
		position = constrain(position, 0, 180);
		position = map(position,0,180,SERVO_MIN(), SERVO_MAX());
	}//if
	twi_send(25, 2 + 0x1F, position, P_INT);
}


void eGizmo_PBOT2018::SERVO3(uint16_t position){
	if(position < MIN_PULSE_WIDTH){
		position = constrain(position, 0, 180);
		position = map(position,0,180,SERVO_MIN(), SERVO_MAX());
	}//if
	twi_send(25, 3 + 0x1F, position, P_INT);
}


void eGizmo_PBOT2018::SERVO4(uint16_t position){
	if(position < MIN_PULSE_WIDTH){
		position = constrain(position, 0, 180);
		position = map(position,0,180,SERVO_MIN(), SERVO_MAX());
	}//if
	twi_send(25, 4 + 0x1F, position, P_INT);
}



///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////



/* TWI driver for the MBOT Controller
	MBOT device id device = 25
	command : Command type (see command defines)
	parameter : command parameter as may be required
	parameter type  partype : P_NONE - no parameter
							  P_BYTE - byte type parameter
							  P_INT  - integer type parameter
*/

// Send command and parameter to MBOT controller
void eGizmo_PBOT2018::twi_send(uint8_t device, uint8_t command, uint16_t parameter, int8_t partype) {
  Wire.beginTransmission(device);
  Wire.write(uint8_t(command));
  // 16 bit (integer) transfer, send data in two byte wide parts
  if (partype == P_INT) {
	Wire.write(highByte(parameter));  // high byte
	Wire.write(lowByte(parameter));   // low byte
  }
  if (partype == P_BYTE) {
	Wire.write((parameter));
  }
  Wire.endTransmission();             // close transfer
}

// Read command
byte eGizmo_PBOT2018::twi_read(int device, byte command) {
  // send command
  Wire.beginTransmission(device);
  Wire.write(uint8_t(command));
  Wire.endTransmission();
  delayMicroseconds(1);
  // read MBOT response
  Wire.requestFrom(device, 1);
  Wire.read();
}
