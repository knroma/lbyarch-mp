%include "io64.inc"

section .data
    ; used for scanf and printf
    input_fmt db "%lf", 0
    output_fmt db "%lf", 10, 0

section .bss
    n resq 1 ; int, length of vectors
    A resq 1 ; Scalar, double-precision float
    
    X resq 1073741824 ; 2^30
    Y resq 1073741824 ; 2^30
    
    ; don't implement Z, use program flow so X stores Z: 
        ; multiply X by A -> store in X
        ; add Y to X -> store in X

section .text
global main
extern scanf
extern printf

main:
    mov rbp, rsp; for correct debugging
    ; ======================== input ========================
    ; ; ------------------------ get size n ------------------------ 
    PRINT_STRING "input size n: "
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
    NEWLINE
    
    ; ------------------------ get scalar A ------------------------ 
    NEWLINE 
    PRINT_STRING "input scalar A: "
    ; using C scanf cus I'm a chud
    MOV rdi, input_fmt
    MOV rsi, A
    XOR eax, eax
    call scanf
    
    MOV rdi, output_fmt
    MOVSD xmm0, [A]
    MOV eax, 1
    NEWLINE
    call printf
    
    ;output A for debugging
    
    ; ------------------------ input vector X ------------------------ 
    NEWLINE
    PRINT_STRING "input vector X:"
    
    ; ------------------------ input vector Y ------------------------ 
    NEWLINE
    PRINT_STRING "input vector Y:"
    
endprogram:
    xor rax, rax
    ret