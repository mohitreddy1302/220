; Hello, World program
; Demonstrates memory-mapped I/O output

START:
    LDI R0, 'H'    ; Load 'H' into R0
    OUT R0         ; Output character
    LDI R0, 'e'    ; Load 'e' into R0
    OUT R0         ; Output character
    LDI R0, 'l'    ; Load 'l' into R0
    OUT R0         ; Output character
    LDI R0, 'l'    ; Load 'l' into R0
    OUT R0         ; Output character
    LDI R0, 'o'    ; Load 'o' into R0
    OUT R0         ; Output character
    LDI R0, ','    ; Load ',' into R0
    OUT R0         ; Output character
    LDI R0, ' '    ; Load space into R0
    OUT R0         ; Output character
    LDI R0, 'W'    ; Load 'W' into R0
    OUT R0         ; Output character
    LDI R0, 'o'    ; Load 'o' into R0
    OUT R0         ; Output character
    LDI R0, 'r'    ; Load 'r' into R0
    OUT R0         ; Output character
    LDI R0, 'l'    ; Load 'l' into R0
    OUT R0         ; Output character
    LDI R0, 'd'    ; Load 'd' into R0
    OUT R0         ; Output character
    LDI R0, '!'    ; Load '!' into R0
    OUT R0         ; Output character
    LDI R0, 10     ; Load newline (LF) into R0
    OUT R0         ; Output newline
    HLT            ; Halt execution

