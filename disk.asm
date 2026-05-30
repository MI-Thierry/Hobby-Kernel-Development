; https://en.wikipedia.org/wiki/INT_13H
disk_load:
    pusha       
    push dx     ; Save dx register as backup

    mov ah, 0x02    ; Setting Read Sectors from driver service
    mov al, dh      ; Setting number of sectors to as which was passed from caller function in dh
    mov ch, 0       ; Setting cyclinder to read from to zero in ch register
    mov cl, 0x2     ; Setting the start sector to 2 in cl register
    mov dh, 0       ; Setting the head to zero in dh register

    int 0x13        ; Raise INT 0x13 to read data from drive
    jc disk_error   ; Jump to `disk_error` section when CF (Set when there's read error) is set 

    pop dx          ; Restore the value of dx from stack
    cmp al, dh      ; Compare dh to al to make sure that the request sector to read in equal to sectors read
    jne sector_error    ; Jump to `sector_error` when the dh and al is not equal
    jmp end_disk_load   ; Jump to `end_disk_load` when the operation is successful

disk_error:
    mov bx, disk_error_msg  ; Load the error message to bx as paramater to `print` function
    call print              ; Print the error
    call print_nl           ; Print newline and carriage return
    mov dh, ah              ; Moving the error to dh regiter as a parameter to `print_hex` function. dl contains drive number
    call print_hex

    jmp end_disk_load

sector_error:
    mov bx, sector_error_msg
    call print
    call print_nl

end_disk_load:
    popa
    ret

disk_error_msg:
    db "Failed to read data from disk", 0

sector_error_msg:
    db "Failed to read specified sectors", 0