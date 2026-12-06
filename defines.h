/* defines.h                                          // Specifies the header file name
 * Description : Bit manipulation macro definitions   // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : Register and GPIO operations          // Specifies the operations supported by these macros
 */
/*
#ifndef DEFINES_H                                    // Checks whether DEFINES_H is not defined
#define DEFINES_H                                    // Defines DEFINES_H to prevent multiple inclusion

#define WRITEBYTE(WORD,STARTBIT,BYTE) \               // Writes an 8-bit value at the specified bit position
        WORD = ((WORD & ~(0xFF << STARTBIT)) | \      // Clears the selected 8-bit field while preserving other bits
              (BYTE << STARTBIT))                     // Places the new byte value at the specified position

#define READBIT(WORD,BIT) ((WORD >> BIT) & 1)         // Reads the specified bit and returns either 0 or 1

#define SETBIT(WORD,BIT) (WORD |= (1U << BIT))        // Sets the specified bit to 1 without changing other bits

#define WRITENIBBLE(WORD,STARTBIT,NIBBLE) \           // Writes a 4-bit value at the specified bit position
        WORD = ((WORD & ~(0xF << STARTBIT)) | \       // Clears the selected 4-bit field while preserving other bits
              ((NIBBLE & 0xF) << STARTBIT))           // Masks and places the new nibble at the specified position

#define READNIBBLE(WORD,STARTBIT) \                  // Reads a 4-bit value from the specified bit position
        ((WORD >> STARTBIT) & 0xF)                    // Extracts the selected 4-bit field

#endif                                               // Ends the DEFINES_H header guard
*/
#define WRITEBYTE(WORD,STARTBIT,BYTE)\
        WORD=((WORD&~(0xFF<<STARTBIT))|\
              (BYTE<<STARTBIT))
#define READBIT(WORD,BIT)((WORD>>BIT)&1)
#define SETBIT(WORD,BIT) WORD|=1<<BIT
#define WRITENIBBLE(WORD,STARTBIT,NIBBLE)\
        WORD=((WORD&~(0xF<<STARTBIT))|\
              ((NIBBLE&0xF)<<STARTBIT))
#define READNIBBLE(WORD,STARTBIT)\
        ((WORD>>STARTBIT)&0xF)
				