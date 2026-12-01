bits 64
global _start

section .text
_start:
    ; write(1, message, message_len)
    mov eax, 1                  ; SYS_write
    mov edi, 1                  ; stdout
    lea rsi, [rel message]       ; pointer to the message
    mov edx, message_len         ; number of bytes
    syscall

    ; exit(0)
    mov eax, 60                 ; SYS_exit
    xor edi, edi                ; exit status 0
    syscall

section .rodata
message:
    db "hello from shellcode", 10
message_len equ $ - message
