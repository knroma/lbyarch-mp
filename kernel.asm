%include "io64.inc"
bits 64

; general program flow
; get input
; multiply X by A -> store in X
; add Y to X -> store in X
; store X in Z

section .data
    ; used for scanf and printf
    input_float db "%lf", 0
    output_float db "%lf", 10, 0
    input_unsigned db "%u", 0
    prompt_get_input db "input here: ", 10, 0
    insert_newline db "\n", 10, 0

    ; size of a qword
    size dq 8

section .bss
    n resq 1 ; int, length of vectors
    A resq 1 ; Scalar, double-precision float
    
    ; 2^30 max size
    X resq 1073741824 
    Y resq 1073741824 
    Z resq 1073741824 
    
section .text
global main
extern scanf, printf

printNewLine:
    SUB rsp, 8*5
    LEA rcx, [insert_newline]
    call printf
    ADD rsp,8*5
    ret

main:
    mov rbp, rsp; for correct debugging
    ; ======================== input ========================
    ; ; ------------------------ get size n ------------------------ 
    ;PRINT_STRING "input size n: "
    GET_UDEC 8, r8 
    MOV r9, 1073741824

    ; if n>2^30, stop program
    CMP r8, r9
    JG endprogram
    
    ; if n<=0, stop program
    MOV r9, 0
    CMP r8, r9
    JLE endprogram
    
    MOV [n], r8 ; assign r8 -> n
    PRINT_UDEC 8, [n]
    
    call printNewLine

    
    ; ------------------------ get scalar A ------------------------ 
    
    call printNewLine

    PRINT_STRING "input scalar A: "
    
    ; scanf C for float input
    ALIGN_STACK
    MOV rcx, input_float
    MOV rdx, A
    call scanf
    
    ;output A for debugging
    UNALIGN_STACK
    MOV rcx, output_float
    MOV rdx, qword [A]
    MOVQ xmm1, rdx
    
    call printNewLine

    ALIGN_STACK
    call printf
    
    
    UNALIGN_STACK
    
    ; ------------------------ input vector X ------------------------ 
    
    call printNewLine

    PRINT_STRING "input vector X:"
    
    call printNewLine

    
    ;rax will be the iterator
    MOV rax, 0x0000_0000_0000_0000
    ; rbx will be the iterator
    MOV rbx, rax

    getElemVecX:
    PRINT_UDEC 8, rbx
    
    call printNewLine

    ADD rbx, [size]
    
    INC rax
    CMP rax, [n]
    jne getElemVecX
    
    ; ------------------------ input vector Y ------------------------ 
    
    call printNewLine

    PRINT_STRING "input vector Y:"
    
    call printNewLine

    
    ; rax will be the counter
    MOV rax, 0x0000_0000_0000_0000
    ; rbx will be the iterator
    MOV rbx, rax

    getElemVecY:
    PRINT_UDEC 8, rbx
    
    call printNewLine

    ADD rbx, [size]
    
    INC rax
    CMP rax, [n]
    jne getElemVecY
    
endprogram:
    xor rax, rax
    ret