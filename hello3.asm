bits 64
global _start

section .text
_start:

    sub rsp, 24

    mov rax, 0x7266206f6c6c6548     ; Hello fr
    mov [rsp], rax

    mov rax, 0x6c6c656873206d6f     ; om shell
    mov [rsp + 8], rax

    mov dword [rsp + 16], 0x65646f63 ; code
    mov byte  [rsp + 20], 10         ; newline
    mov byte  [rsp + 21], 0         ; null terminator

    ; write(1, message, message_len)
    mov eax, 1                  ; SYS_write
    mov edi, 1                  ; stdout
    mov rsi, rsp       ; pointer to the message
    mov edx, 21         ; number of bytes
    syscall

    add rsp, 24

    ; exit(0)
    mov eax, 60                 ; SYS_exit
    xor edi, edi                ; exit status 0
    syscall
