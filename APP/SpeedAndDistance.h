/*
 * SpeedAndDistance.h
 *
 * Created: 7/18/2024 7:31:28 PM
 *  Author: Mo'men
 */ 

#ifndef SPEEDANDDISTANCE_H_
#define SPEEDANDDISTANCE_H_

#define NUMBER_BYTES_SEND   5
#define PERIODIC_TIME		1000    // milli sec
#define CIRCUMFERENCE		188     // in cm

typedef enum{
	METER = 0X44,
	KM = 0X55
	
	}DISTANCE_Unit_t;
	
typedef union
{
	struct{
		u32 distance;
		u8  speed;

	};
	u8 ArrayOfData[NUMBER_BYTES_SEND];
	
}COMMUNICATION_Data_t;

void SpeedAndDistance_Init(void);
void SpeedAndDistance_Calculations(void);
void ISR_CyclesCalculations(void);
void ISR_SPI_SendDataArray(void);

void VEHICLE_SPEED(void);
void DISTANCE_TRAVELLED(void);
void COMMUNICATION_StartSendDataToNano(void);

#endif /* SPEEDANDDISTANCE_H_ */