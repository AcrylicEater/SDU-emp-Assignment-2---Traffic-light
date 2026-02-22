/*****************************************************************************
* University of Southern Denmark
* Embedded Programming (EMP)
*
* MODULENAME.: systick.h
*
* PROJECT....: EMP
*
* DESCRIPTION: Initialize the systick interrupt.
*
* Change Log:
******************************************************************************
* Date    Id    Change
* YYMMDD
* --------------------
* 150215  MoH    Module created.
*
*****************************************************************************/


/***************************** Include files *******************************/
#ifndef SYSTICK_H
#define SYSTICK_H
#include <stdint.h>
#include "tm4c123gh6pm.h"
/*****************************    Defines    *******************************/

/*****************************   Constants   *******************************/

/*****************************   Functions   *******************************/
void enable_global_int();
/*****************************************************************************
*   Input    : -
*   Output   : -
*   Function : Enable global interrupt.
******************************************************************************/


void disable_global_int();
/*****************************************************************************
*   Input    : -
*   Output   : -
*   Function : Disable global interrupt.
******************************************************************************/


void init_systick(uint32_t reload);
/*****************************************************************************
*   Input    : - interval for increasing ticks
*   Output   : -
*   Function : Initialize the systick interrupt.
******************************************************************************/



uint64_t get_ticks();
/*****************************************************************************
*   Input    : -
*   Output   : - systick
*   Function : get the amount of ticks passed
******************************************************************************/

#endif




