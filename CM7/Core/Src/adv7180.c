/*
 * adv7180.c
 *
 *  Created on: Nov 30, 2026
 *      Author: lastk
 */

/*
 *
 *
 * 1. Software Reset (wait ~5 ms after):
	• 0x0F -> 0x80
   2. Normal Power-Up:
	• 0x0F -> 0x00
   3. Select Composite Input (AIN1) & Autodetect (or 0x50 to force NTSC-M):
	• 0x00 -> 0x00
   4. Enable 8-Bit Output Bus:
	• 0x03 -> 0x0C
   5. Enable Timing Pin Outputs (TIM_OE = 1):
	• 0x04 -> 0x57 (Setting bit 3 (TIM_OE) forces HS and VS/FIELD/SFL to actively drive out instead of staying three-stated)
   6. Set HS and VS Polarity to Active High (PHS = 1, PVS = 1):
	• 0x37 -> 0xA0 (Sets both HS and VS to Active High, and ensures Pin 25 outputs VS rather than FIELD or SFL)
   7. ADI Recommended ADC/AFE Initialization:
	• 0x0E -> 0x80
	• 0x55 -> 0x81
	• 0x0E -> 0x00

	i2c PD12 I2C4_SCL
	    PD13 I2C4_SDA

	dcmi D0      PC6
	     D1      PC7
	     D2      PG10
	     D3      PC9
	     D4      PC11
	     D5      PD3
	     D6      PB8
	     D7      PB9
	    !HSYNC   PA4
	    !VSYNC   PB7
	     PIXCLK  PA6
	     PWR     PJ14

	SDRAM  A0    PF0
	       A1    PF1
	       A2    PF2
	       A3    PF3
	       A4    PF4
	       A5    PF5
	       A6    PF12
	       A7    PF13
	       A8    PF14
	       A9    PF15
	       A10   PG0
	       A11   PG1
	       A12   PG2

	       D0    PD14
	       D1    PD15
	       D2    PD0
	       D3    PD1
	       D4    PE7
	       D5    PE8
	       D6    PE9
	       D7    PE10
	       D8    PE11
	       D9    PE12
	       D10   PE13
	       D11   PE14
	       D12   PE15
	       D13   PD8
	       D14   PD9
	       D15   PD10
	       D16   PH8
	       D17   PH9
	       D18   PH10
	       D19   PH11
	       D20   PH12
	       D21   PH13
	       D22   PH14
	       D23   PH15
	       D24   PI0
	       D25   PI1
	       D26   PI2
	       D27   PI3
	       D28   PI6
	       D29   PI7
	       D30   PI9
	       D31   PI10

	       BA0    PG4
	       BA1    PG5

	       WE#     PH5
	       CAS#    PG15
	       RAS#    PF11
	       CS#     PH6
	       CKE     PH7
	       CLK     PG8
	       BQM3    PI5
	       DQM2    PI4
	       DQM1    PE1
	       DQM0    PE0



 *
 *
 */
