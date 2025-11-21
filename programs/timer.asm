; Timer example program
; Demonstrates Fetch/Decode/Execute/Store cycle
; Counts down from 10 to 0

START:
    LDI R0, 10     ; Load initial count value (10)
    LDI R1, 0      ; Load zero for comparison
    
    ; Display "Timer: "
    LDI R2, 'T'
    OUT R2
    LDI R2, 'i'
    OUT R2
    LDI R2, 'm'
    OUT R2
    LDI R2, 'e'
    OUT R2
    LDI R2, 'r'
    OUT R2
    LDI R2, ':'
    OUT R2
    LDI R2, ' '
    OUT R2

LOOP:
    ; FETCH: Instruction at PC is fetched
    ; DECODE: Opcode is decoded (CMP instruction)
    ; EXECUTE: Compare R0 with R1
    CMP R0, R1     ; Compare count with zero
    
    ; STORE: Flags are updated based on comparison
    ; If Z flag is set, R0 == 0, jump to END
    
    ; FETCH: Next instruction (JZ)
    ; DECODE: Decode branch instruction
    ; EXECUTE: Check Z flag, if set, update PC
    JZ END         ; If count == 0, done
    
    ; FETCH: Next instruction (MOV)
    ; DECODE: Decode MOV instruction
    ; EXECUTE: Copy R0 to R2
    ; STORE: Store result in R2
    MOV R2, R0     ; Copy count to R2 for printing
    
    ; FETCH: Next instruction (CALL)
    ; DECODE: Decode CALL instruction
    ; EXECUTE: Push return address, jump to PRINT_NUM
    CALL PRINT_NUM ; Print the number
    
    ; FETCH: Next instruction (LDI)
    ; DECODE: Decode immediate load
    ; EXECUTE: Load immediate value
    ; STORE: Store in R2
    LDI R2, ' '    ; Space
    OUT R2
    
    ; FETCH: Next instruction (SUBI)
    ; DECODE: Decode subtract immediate
    ; EXECUTE: Subtract 1 from R0
    ; STORE: Store result back in R0, update flags
    SUBI R0, 1     ; Decrement count
    
    ; FETCH: Next instruction (JMP)
    ; DECODE: Decode jump
    ; EXECUTE: Update PC to LOOP address
    JMP LOOP       ; Continue loop

PRINT_NUM:
    ; Print number in R2 (0-255)
    ; Simple version: just print ASCII digit
    ADDI R2, '0'   ; Convert to ASCII
    OUT R2        ; Print digit
    SUBI R2, '0'   ; Restore original value
    RET            ; Return

END:
    LDI R2, 10     ; Newline
    OUT R2
    LDI R2, 'D'
    OUT R2
    LDI R2, 'o'
    OUT R2
    LDI R2, 'n'
    OUT R2
    LDI R2, 'e'
    OUT R2
    LDI R2, '!'
    OUT R2
    LDI R2, 10     ; Newline
    OUT R2
    HLT            ; Halt execution

