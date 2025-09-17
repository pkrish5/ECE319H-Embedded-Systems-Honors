// StringConversion.s
// Student names: Pranav Krishnan, Keshav Bhargava
// Last modification date: 3/10/25
// Runs on any Cortex M0
// ECE319K lab 6 number to string conversion
//
// You write udivby10 and Dec2String
     .data
     .align 2
   
// no globals allowed for Lab 6
    .global OutChar    // virtual output device
    .global OutDec     // your Lab 6 function
    .global Test_udivby10

    .text
    .align 2
// **test of udivby10**
// since udivby10 is not AAPCS compliant, we must test it in assembly
Test_udivby10:
    PUSH {LR}

    MOVS R0,#123
    BL   udivby10
// put a breakpoint here
// R0 should equal 12 (0x0C)
// R1 should equal 3

    LDR R0,=12345
    BL   udivby10
// put a breakpoint here
// R0 should equal 1234 (0x4D2)
// R1 should equal 5

    MOVS R0,#0
    BL   udivby10
// put a breakpoint here
// R0 should equal 0
// R1 should equal 0
    POP {PC}

//****************************************************
// divisor=10
// Inputs: R0 is 16-bit dividend
// quotient*10 + remainder = dividend
// Output: R0 is 16-bit quotient=dividend/10
//         R1 is 16-bit remainder=dividend%10 (modulus)
// not AAPCS compliant because it returns two values
udivby10:
   PUSH {R4-R7, LR}
   //R7 FP
   //SUBS SP, SP, 8
   //MOVS R7, SP
   MOV  R6, R0
   LDR R4, =52429
   MULS  R4, R0, R4
   LSRS R0, R4, 19

   MOVS R5, 0x0A
   MULS R5, R0, R5
   SUBS R1, R6, R5
   //ADDS SP, SP, 8
   POP{R4-R7}
   POP  {PC}

  
//-----------------------OutDec-----------------------
// Convert a 16-bit number into unsigned decimal format
// Call the function OutChar to output each character
// You will call OutChar 1 to 5 times
// OutChar does not do actual output, OutChar does virtual output used by the grader
// Input: R0 (call by value) 16-bit unsigned number
// Output: none
// Invariables: This function must not permanently modify registers R4 to R11
OutDec1:
   PUSH {LR}


   POP  {PC}
//* * * * * * * * End of OutDec * * * * * * * *

// ECE319H recursive version
// Call the function OutChar to output each character
// You will call OutChar 1 to 5 times
// Input: R0 (call by value) 16-bit unsigned number
// Output: none
// Invariables: This function must not permanently modify registers R4 to R11
.equ    REMOFF, 0

OutDec:
    PUSH {R4-R7, LR}
    SUB  SP, SP, #4
    MOV  R7, SP
    CMP  R0, #10
    BLT  BaseCase
    BL   udivby10
    STR  R1, [R7, #REMOFF]
    BL   OutDec
    LDR  R1, [R7, #REMOFF]
    LDR  R5, =0x30
    ADDS R0, R1, R5
    BL   OutChar
    ADD  SP, SP, #4
    POP {R4-R7, PC}

BaseCase:
    LDR  R5, =0x30
    ADDS R0, R0, R5
    BL   OutChar
    ADD  SP, SP, #4
    POP {R4-R7, PC}

    .end