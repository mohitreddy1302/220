; Fibonacci sequence program
; Computes and outputs first 10 Fibonacci numbers

START:
    LDI R0, 0      ; F(0) = 0
    LDI R1, 1      ; F(1) = 1
    LDI R2, 0      ; Counter
    LDI R3, 10     ; Limit (10 numbers)
    
    ; Output F(0)
    MOV R4, R0
    CALL PRINT_NUM
    LDI R4, ','
    OUT R4
    LDI R4, ' '
    OUT R4
    
    ; Output F(1)
    MOV R4, R1
    CALL PRINT_NUM
    LDI R4, ','
    OUT R4
    LDI R4, ' '
    OUT R4
    
    ; Initialize counter
    LDI R2, 2
    
LOOP:
    ; Check if counter >= limit
    MOV R4, R2
    CMP R4, R3
    JZ END         ; If counter == limit, done
    
    ; Compute next Fibonacci number: R5 = R0 + R1
    MOV R5, R0
    ADD R5, R1
    
    ; Output the number
    MOV R4, R5
    CALL PRINT_NUM
    LDI R4, ','
    OUT R4
    LDI R4, ' '
    OUT R4
    
    ; Update: R0 = R1, R1 = R5
    MOV R0, R1
    MOV R1, R5
    
    ; Increment counter
    ADDI R2, 1
    
    JMP LOOP       ; Continue loop

PRINT_NUM:
    ; Print number in R4 (supports 0..255)
    ; We'll extract hundreds, tens, units via repeated subtraction.
    ; Preserve R0, R5, R6, R7 (caller may rely on them). We need R0 as temp.
    PUSH R0
    PUSH R5
    PUSH R6
    PUSH R7
    ; R5 = hundreds, R6 = tens, R7 = units/temp
    LDI R5, 0
    LDI R6, 0
    LDI R7, 0

    ; Handle zero explicitly
    LDI R7, 0
    CMP R4, R7
    JZ PRINT_ZERO_FULL

    ; Count hundreds (subtract 100 while possible)
HUNDREDS_LOOP:
    LDI R7, 100
    CMP R4, R7
    JNC DO_SUB_HUND
    JMP AFTER_HUNDREDS
DO_SUB_HUND:
    SUBI R4, 100
    ADDI R5, 1
    JMP HUNDREDS_LOOP
AFTER_HUNDREDS:

    ; Count tens (subtract 10 while possible)
TENS_LOOP:
    LDI R7, 10
    CMP R4, R7
    JNC DO_SUB_TENS
    JMP AFTER_TENS
DO_SUB_TENS:
    SUBI R4, 10
    ADDI R6, 1
    JMP TENS_LOOP
AFTER_TENS:

    ; Remaining R4 is units (0..9)
    MOV R7, R4

    ; Print hundreds if non-zero
    LDI R0, 0        ; temp zero (use R0 temporarily)
    CMP R5, R0
    JZ SKIP_HUNDREDS_PRINT
    MOV R0, R5
    ADDI R0, '0'
    OUT R0
SKIP_HUNDREDS_PRINT:

    ; Print tens if hundreds>0 or tens>0
    CMP R5, R0       ; if hundreds != 0 then print tens even if zero
    JNZ PRINT_TENS_FROM_HUND
    CMP R6, R0
    JZ SKIP_TENS_PRINT
PRINT_TENS_FROM_HUND:
    MOV R0, R6
    ADDI R0, '0'
    OUT R0
SKIP_TENS_PRINT:

    ; Print units
    MOV R0, R7
    ADDI R0, '0'
    OUT R0

    ; Restore saved registers and return
    POP R7
    POP R6
    POP R5
    POP R0
    RET

PRINT_ZERO_FULL:
    LDI R0, '0'
    OUT R0
    POP R7
    POP R6
    POP R5
    POP R0
    RET

END:
    LDI R4, 10     ; Newline
    OUT R4
    HLT            ; Halt execution

