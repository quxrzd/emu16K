// emu16K.c++
// written by rezoid.

// emu16K is dedicated to the public domain.
// attribution appreciated; not required.


/*
   this C++ file implements the emu16K class and functions
   as specified in the emu16K.h++ file and implements the
   instruction set architecture of the rzd16K here as well.
*/


// definitions & includes =================================
#include "emu16K.h++"
#include <stdio.h>
// function implementations ===============================
// ------ private functions -------------------------------
u08 emu16K::chkint ()
{
   u08 status = 0x0000;

   if (sizeof (bit) * 8 != 8)
   {
      status = status | (1 << 4);
   }
   if ((sizeof (u08) * 8 != 8) || (sizeof (i08) * 8 != 8))
   {
      status = status | (1 << 5);
   }
   if ((sizeof (u16) * 8 != 16) || (sizeof (i16) * 8 != 16))
   {
      status = status | (1 << 6);
   }
   if ((sizeof (u32) * 8 != 32) || (sizeof (i32) * 8 != 32))
   {
      status = status | (1 << 7);
   }

   return status;
}

// ------ public functions --------------------------------
nll emu16K::rst ()
{
   /*
      the rzd16K has nine registers in total.
      -	four sixteen-bit general purpose registers:
         A, B, C, and D.
      -	two twenty-four-bit address registers: Y and Z.
      -	a twenty-four-bit instruction pointer: I.
      -	a twenty-four-bit stack pointer: S.
      -	an eight-bit flags register: F.
   */

   I = (MAX_u24 + 1) & MAX_u24;
   S = (MAX_u24) & MAX_u24;
   F = (MAX_u08 + 1) & MAX_u08;
}
u08 cyc (nll); // what the fuck?
