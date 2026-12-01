%include "io64.inc"
bits 64

section .data
    ; used for scanf and printf
    input_fmt db "%lf", 0
    output_fmt db "%lf", 10, 0
    
    ; size of a qword
    size dq 8

section .bss
    n resq 1 ; int, length of vectors
    A resq 1 ; Scalar, double-precision float
    
    X resq 1073741824 ; 2^30
    Y resq 1073741824 ; 2^30
    Z resq 1073741824 ; 2^30
    
    ; general program flow
    ; get input
    ; multiply X by A -> store in X
    ; add Y to X -> store in X
    ; store X in Z

section .text
global main
extern scanf, printf

main:
    mov rbp, rsp; for correct debugging
    ; ======================== input ========================
    ; ; ------------------------ get size n ------------------------ 
    ;PRINT_STRING "input size n: "
    GET_UDEC 8, rax
    MOV rbx, 1073741824

    ; if n>2^30, stop program
    CMP rax, rbx
    JG endprogram
    
    ; if n<=0, stop program
    MOV rbx, 0
    CMP rax, rbx
    JLE endprogram
    
    MOV [n], rax ; assign rax -> n
    PRINT_UDEC 8, [n]
    NEWLINE
    
    ; ------------------------ get scalar A ------------------------ 
    NEWLINE 
    PRINT_STRING "input scalar A: "
    
    ; scanf C for float input
    ALIGN_STACK
    MOV rcx, input_fmt
    MOV rdx, A
    call scanf
    
    ;output A for debugging
    UNALIGN_STACK
    MOV rcx, output_fmt
    MOV rdx, qword [A]
    MOVQ xmm1, rdx
    NEWLINE
    ALIGN_STACK
    call printf
    
    
    UNALIGN_STACK
    
    ; ------------------------ input vector X ------------------------ 
    NEWLINE
    PRINT_STRING "input vector X:"
    NEWLINE
    
    ;rax will be the iterator
    MOV rax, 0x0000_0000_0000_0000
    ; rbx will be the iterator
    MOV rbx, rax
    getElemVecX:
    PRINT_UDEC 8, rbx
    NEWLINE
    ADD rbx, [size]
    
    INC rax
    CMP rax, [n]
    jne getElemVecX
    
    ; ------------------------ input vector Y ------------------------ 
    NEWLINE
    PRINT_STRING "input vector Y:"
    NEWLINE
    
    ; rax will be the counter
    MOV rax, 0x0000_0000_0000_0000
    ; rbx will be the iterator
    MOV rbx, rax
    getElemVecY:
    PRINT_UDEC 8, rbx
    NEWLINE
    ADD rbx, [size]
    
    INC rax
    CMP rax, [n]
    jne getElemVecY
    
endprogram:
    xor rax, rax
    ret