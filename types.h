/* types.h                                            // Specifies the header file name
 * Description : User-defined data type definitions    // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : Data Types                            // Specifies the module
 */

#ifndef TYPES_H                                      // Checks whether TYPES_H is not defined
#define TYPES_H                                      // Defines TYPES_H to prevent multiple inclusion

typedef unsigned char  u8;                           // Defines u8 as an unsigned 8-bit integer (0 to 255)
typedef signed char    s8;                           // Defines s8 as a signed 8-bit integer (-128 to 127)

typedef unsigned short u16;                          // Defines u16 as an unsigned 16-bit integer (0 to 65535)
typedef signed short   s16;                          // Defines s16 as a signed 16-bit integer (-32768 to 32767)

typedef unsigned int   u32;                          // Defines u32 as an unsigned 32-bit integer
typedef signed int     s32;                          // Defines s32 as a signed 32-bit integer

typedef float          f32;                          // Defines f32 as a 32-bit floating-point data type

#endif                                               // Ends the TYPES_H header guard
