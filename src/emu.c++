// emu.c++
// written by rezoid.

// emu16K is dedicated to the public domain.
// attribution appreciated; not required.


/*
   this C++ file checks known-good inputs and compares them
   to what the emulator outputs, acting as a validator for
   the rzd16K architecture and emu16K emulator.
*/


// definitions & includes =================================
#include <stdio.h>
#include "emu16K/emu16K.h++"

u08 mem [MAX_u16] = {0x00};

u08 emu16K::rdb (u32 adr)
{
   return mem[adr];
}

nll emu16K::wrb (u32 adr, u08 val)
{
   mem[adr] = val;
}


// main function ==========================================
i32 main ()
{
   puts ("## emu16K demo program");
   puts ("======================\n");

   u08 status = 0x00; // bit-width checker variable.

   emu16K rzd16K (status);
   status = (status >> 4) & 0x0F;

   // assume a relatively modern x86_64 processor:
   if (bitpos_u08 (status, 0))
   {
      puts ("!! \"bit\": type does not equal 8 bits.");
   }
   if (bitpos_u08 (status, 1))
   {
      puts ("!! \"u08\": type does not equal 8 bits.");
   }
   if (bitpos_u08 (status, 2))
   {
      puts ("!! \"u16\": type does not equal 16 bits.");
   }
   if (bitpos_u08 (status, 3))
   {
      puts ("!! \"u32\": type does not equal 32 bits.");
   }
   if (status != 0)
   {
      puts ("!! types are not the correct bit widths.");
      puts ("++ exiting...\n");
      return status;
   }
   else
   {
      status = 0;
   }

   rzd16K.rst ();


   return 0;
}
