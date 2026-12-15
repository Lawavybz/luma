.intel_syntax noprefix
.text
.globl main
.extern luma_print_num
.extern luma_print_newline
.extern luma_read_num
main:
    push rbp
    mov rbp, rsp
    sub rsp, 8192
    mov rax, 20
    mov QWORD PTR [rbp-8], rax
    mov rax, 22
    mov QWORD PTR [rbp-16], rax
    mov rax, 42
    mov QWORD PTR [rbp-32], rax
    mov rax, 42
    mov QWORD PTR [rbp-24], rax
    mov rax, 42
    mov rcx, rax
    call luma_print_num
    mov r10, r10
    jmp L1
L1:
    nop
    xor eax, eax
    add rsp, 8192
    pop rbp
    ret
