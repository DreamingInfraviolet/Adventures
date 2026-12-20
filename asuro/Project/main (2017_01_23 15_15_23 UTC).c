#include "asuro.h"
#include <string.h>

volatile unsigned char switchPressed;

SIGNAL (SIG_INTERRUPT1)
{
    // unsigned int i;

    // DDRD |= SWITCHES;               // Switches as Output
    // SWITCH_ON;                      // Output HIGH for measurement
    // ADMUX = (1 << REFS0) | SWITCH;  // AVCC reference with external capacitor
    // for (i = 0; i < 0xFE; i++);

    // ADCSRA |= (1 << ADSC);          // Start conversion
    // while (!(ADCSRA & (1 << ADIF)));    // wait for conversion complete
    // ADCSRA |= (1 << ADIF);          // clear ADCIF
    // i = ADCL + (ADCH << 8);

    // // und ab gehts --- fahr zurück
    // MotorDir(RWD,RWD);
    // MotorSpeed(200,200);
    // FrontLED(ON);
    // BackLED(ON,ON);
    // for (i = 0; i < 0xFFFD; i++);   // Sleep does not work here

    // switchPressed = TRUE;
    // SWITCH_OFF;
    // DDRD &= ~SWITCHES;                  // Switches as Input => ext. Int 1 
}

#define OFFSET  0x3F

// Each command necessarily consists of 3 characters, as a command might need arguments
// but it might cause issues to wait to fetch them. If the command does not need an argument,
// then the second two bytes will be 0.

//#define <command> <hex mask> //8 bits indicating the fomat.
//When an input is received, it is checked like: "(input & CMD_MASK)==CMD_SPEED", etc.)
//A command's first 3 bits represent the command type, followed by command-specific data.

//000xxxxx commands are invalid!

//The speed command, setting the speed of each motor. Must be followed by two bytes: left speed and right speed.
//The command determines the direction and the wheels to affect.
//If a wheel is not to be affected, then its speed argument is ignored.
#define CMD_SPEED 0x80 //<1><0><0><0><dirLeft 0=-, 1=+><dirRight 0=-, 1=+><0><0>

//Sets the status of the LED lights.
//The status LED has two bits:
//  00=OFF
//  01=GREEN
//  10=RED
//  11=YELLOW
#define CMD_LED 0xA0  //<1><0><1><left><right><front><status><status>.

//helper definitions
#define HCMD_SPEED_DIR_LEFT(cmd)      ((cmd & 8) ? FWD:RWD) //FWD or RWD
#define HCMD_SPEED_DIR_RIGHT(cmd)     ((cmd & 4) ? FWD:RWD) //FWD or RWD
#define HCMD_LED_LEFT(cmd)            ((cmd & 16)>>4)       //ON/OFF
#define HCMD_LED_RIGHT(cmd)           ((cmd & 8 )>>3)       //ON/OFF
#define HCMD_LED_FRONT(cmd)           ((cmd & 4 )>>2)       //ON/OFF
#define HCMD_LED_STATUS(cmd)          (cmd & 3)             //OFF/GREEN/RED/YELLOW

#define COMMAND_MASK 0xE0 //1110,0000

int main(void)
{
    unsigned char cmd[3];
    unsigned char dirLeft = FREE,dirRight = FREE;
    unsigned char speedLeft = 0, speedRight = 0;

    Init();
    StartSwitch();
    sei();

    for(;;)
    {
        char msg[] = "Hello Smexy ;)\n";
        SerWrite(msg, 15);
    }


    for(;;)
    {
        cmd[0]=cmd[1]=cmd[2]=0;
        SerRead(cmd,3,0xFFFE);

        switch(cmd[0] & COMMAND_MASK)
        {
            case CMD_LED:
                FrontLED(HCMD_LED_FRONT(cmd[0]));
                BackLED(HCMD_LED_LEFT(cmd[0]), HCMD_LED_RIGHT(cmd[0]));
                StatusLED(HCMD_LED_STATUS(cmd[0]));
            break;
            case CMD_SPEED:
                speedLeft  = cmd[1];
                dirLeft    = HCMD_SPEED_DIR_LEFT(cmd[0]);
                speedRight = cmd[2];
                dirRight   = HCMD_SPEED_DIR_RIGHT(cmd[0]);
            break;
        }

        //I've a suspicion that this prevents the robot from backtracking if switches are touched.
        MotorDir(dirLeft,dirRight);
        MotorSpeed(speedLeft,speedRight);
    }   

    while(1);
    return 0;
}
