[org 0x7c00]

mov [boot_drive], dl

mov bp, 0x8000
mov sp, bp

mov bx, boot_msg
call print
call print_nl


mov bx, 0x1000
mov es, bx
mov bx, 0x0000
mov dl, [boot_drive]
mov dh, 10
call disk_load

mov ax, 0x1000
mov ds, ax
mov es, ax

; Settings stack segment
cli
mov ss, ax
mov sp, ax
sti

jmp 0x1000:0x0000

jmp $

%include "print.asm"
%include "print_hex.asm"
%include "disk.asm"

boot_msg:
    db 'The system in booting...',0

boot_drive:
    db 0

times 510-($-$$) db 0
dw 0xaa55