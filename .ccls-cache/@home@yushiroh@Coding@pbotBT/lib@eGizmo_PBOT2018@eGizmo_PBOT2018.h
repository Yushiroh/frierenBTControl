/*
	eGizmo_PBOT2018.h - eGizmo_PBOT2017 library for Wiring - description
	Copyright (c) 2018 e-Gizmo Mechatronix Central
	Codes by Sir Henry
	Rewritten for eGizmo_PBOT2018 library by Roma.  All right reserved.
*/
#ifndef eGizmo_PBOT2018_h
#define eGizmo_PBOT2018_h

#if ARDUINO >= 100
	#include "Arduino.h"
#else
	#include "WProgram.h"
#endif

#include <inttypes.h>
#include "Stream.h"
#include <string.h>
#include <stdbool.h>

#include <Wire.h>

/*
	#define int bool
	#define true 1
	#define false 0
*/

// partype
#define P_NONE 0
#define P_BYTE 1
#define P_INT 2

// Command defines
#define TWI_MSPEEDA  0x10
#define TWI_MSPEEDB 0x11
#define TWI_MFWDA 0x12
#define TWI_MREVA 0x13
#define TWI_MFWDB 0x14
#define TWI_MREVB 0x15
#define TWI_MOFF  0x16  // Motor OFF
#define TWI_MON   0x17

#define TWI_SERVO1  0x20
#define TWI_SERVO2  0x21
#define TWI_SERVO3  0x22
#define TWI_SERVO4  0x23

#define MIN_PULSE_WIDTH       544     // the shortest pulse sent to a servo
#define MAX_PULSE_WIDTH      2400     // the longest pulse sent to a servo

#define TWI_READLINE  0x50
#define TWI_READCOL   0x51

#define MOTOR_A  1
#define MOTOR_B  2
#define MOTOR_BOTH  3
#define MOTOR_FWD true
#define MOTOR_REV false

#define IDLEJSVALUE 128
#define MAXJSVALUE	255
#define MINJSVALUE	0

#define MINMOTORSPEEDPRECENT	10

#define MINMOTORSPEED	80
#define MAXMOTORSPEED	255

class eGizmo_PBOT2018
{
	public:
		eGizmo_PBOT2018();
		void BEGIN();

		void ALLON();
		void ALLOFF();
		void SPEED(uint8_t, uint8_t);
		void DIRECTION(uint8_t, bool);
		void SERVO(uint8_t,uint16_t);

		boolean COL1_RIGHT();
		boolean COL2_CENTER();
		boolean COL3_LEFT();

		boolean LS1_LEFT();
		boolean LS2_CENTER();
		boolean LS3_RIGHT();

		void twi_send(uint8_t,uint8_t,uint16_t,int8_t);
		void twi_send(int, int, int);

		byte twi_read(int, byte);


		//V2 added Functions Variables:
			//Variables
				int servo1Pos;
				int servo2Pos;
				int servo3Pos;
				int servo4Pos;

				int servo1Max;
				int servo1Min;
				int servo1Home;

				int servo2Max;
				int servo2Min;
				int servo2Home;

				int servo3Max;
				int servo3Min;
				int servo3Home;

				int servo4Max;
				int servo4Min;
				int servo4Home;

			//Functions
				void SETSERVO1(uint16_t minVal = 0, uint16_t maxVal = 180, uint16_t homeVal = 90);
				void SETSERVO2(uint16_t minVal = 0, uint16_t maxVal = 180, uint16_t homeval = 90);
				void SETSERVO3(uint16_t minVal = 0, uint16_t maxVal = 180, uint16_t homeval = 90);
				void SETSERVO4(uint16_t minVal = 0, uint16_t maxVal = 180, uint16_t homeval = 90);

				void SERVO1(uint16_t);
				void SERVO2(uint16_t);
				void SERVO3(uint16_t);
				void SERVO4(uint16_t);

				void PS2MOTORCONTROL(uint8_t, uint8_t);
				void STOP(void);
				void FORWARD(uint8_t fwdSpeed = 255);
				void FORWARD(uint8_t Lspeed, uint8_t Rspeed);
				void REVERSE(uint8_t revSpeed = 255);
				void REVERSE(uint8_t Lspeed, uint8_t Rspeed);
				void SPINLEFT(uint8_t spinSpeed = 255);
				void SPINRIGHT(uint8_t spinSpeed = 255);

			//To Do: PRESETS i.e. Blocks of code for sample applications
			//void DOPRESET(uint8_t presetNumber);


	private:
		byte device;
		int8_t min;		// minimum is this value times 4 added to MIN_PULSE_WIDTH
		int8_t max;		// maximum is this value times 4 added to MAX_PULSE_WIDTH

		bool MOTORA_ACTIVE;
		bool MOTORB_ACTIVE;

};
#endif
