print:
    pusha       ; Push all registers to stack

print_loop:
    mov ah, 0x0e    ; Set TTY Mode
    mov al, [bx]    ; Load the character stored on address store on bx register

    cmp al, 0       ; Compare value on al with zero
    je end          ; Jumping to end section when value on al is equal to zero

    int 0x10        ; Raising interrupt
    add bx, 1       ; Incrementing the value

    jmp print_loop  ; Repeating
end:
    popa            ; Pop all registers from stack
    ret             ; Return the flow to the calling codes
    

print_nl:
    pusha

    mov ah, 0x0e
    mov al, 0x0a    ; 0x0a for line feed
    int 0x10

    mov al, 0x0d    ; 0x0d for carriage return
    int 0x10

    popa
    ret