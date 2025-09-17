//****************** ECE319K_Lab1.s ***************
// Your solution to Lab 1 in assemBy code
// Author: Pranav Krishnan
// Last Modified: 1/23/25
// Spring 2025
        .data
        .align 2
// Declare global variaBes here if needed
// with the .space assemBy directive

        .text
        .thumb
        .align 2
        .global EID
EID:    .string "PK23377" // replace ZZZ123 with your EID here

        .global Phase
        .align 2
Phase:  .long 10
// Phase= 0 will display your objective and some of the test cases, 
// Phase= 1 to 5 will run one test case (the ones you have been given)
// Phase= 6 to 7 will run one test case (the inputs you have not been given)
// Phase= 10 will run the grader (all cases 1 to 7)
        .global Lab1
// Input: R0 points to the list
// Return: R0 as specified in Lab 1 assignment and terminal window
// According to AAPCS, you must save/restore R4-R7
// If your function calls another function, you must save/restore LR
Lab1: PUSH {R4-R7,LR}

        // your solution goes here
        MOVS R4, #0 //setting initial counter to =0
        //R0 has pointer of full array
        LoopFull:
        LDR R1, [R0] //R1 holds pointer to individual eid arrays
        CMP R1, #0 // checks to see if R1 is equal to null 
        BEQ Done //if so branch to done b/c we reached the end of myClass
        
        //R2 pointer inside EID 
        LDR R5, =EID//move my eid ptr into R5

        LoopEID:
        LDRB R3,[R5]//loads actual value at EID PTR
        LDRB R2, [R1]// loads value at PTR to EID Reference from the array
        CMP R2, #0
        BEQ CheckEnd// done checking the inner eid
        CMP R3, #0
        BEQ Doneinner
        CMP R2, R3// done checking the inner eid
        BNE Doneinner
        ADDS R1, R1, #1// increment both pointers of EID's
        ADDS R5, R5, #1
        B LoopEID
       

       CheckEnd:
       CMP R3, #0
       BNE Doneinner
       BEQ DoneTrue 
       
 
       DoneTrue:
       MOVS R0, R4
       B END

       Doneinner:
       ADDS R4,R4, #1 //increment count for index in array
       ADDS R0, R0, #8 // increment to	next EID
       B LoopFull
       
       Done:
       LDR R0, =-1

       END:
       POP  {R4-R7,PC} // return
                

        .align 2
        .global myClass
myClass: .long pAB123  // pointer to EID
         .long 95      // Score
         .long pXYZ1   // pointer to EID
         .long 96      // Score
         .long pAB5549 // pointer to EID
         .long 94      // Score
         .long 0       // null pointer means end of list
         .long 0
pAB123:  .string "AB123"
pXYZ1:   .string "XYZ1"
pAB5549: .string "AB5549"
        .end
