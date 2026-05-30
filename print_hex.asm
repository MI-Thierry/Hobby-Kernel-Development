print_hex:
    pusha
    mov cx, 0

    

print_hex_loop:
    mov ax, dx
    and ax, 0x000f

    add al, 0x30
    cmp al, 0x39
    jle step2
    add al, 7

step2:
    mov bx, hex_code + 5
    sub bx, cx
    mov [bx], al

    ror dx, 4
    cmp cx, 3
    je end_hex

    add cx, 1
    jmp print_hex_loop


end_hex:
    mov bx, hex_code
    call print
    popa
    ret

hex_code:
    db "0x0000",0