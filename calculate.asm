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
    prompt_get_input_n db "input size n: ", 10, 0
    prompt_get_input_A db "input scalar A: ", 10, 0
    prompt_get_input_X db "input vector X: ", 10, 0
    prompt_get_input_Y db "input vector Y: ", 10, 0
    insert_newline db 10, 0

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

; ensure rsp, rcx not used
printNewLine:
    SUB rsp, 8*5
    LEA rcx, [insert_newline]
    call printf
    ADD rsp,8*5
    ret

; use LEA rcx, [msg] before calling
; ensure rcx, rsp not used
printString:
    SUB rsp, 8*5
    call printf
    ADD rsp, 8*5
    ret

main:
    mov rbp, rsp; for correct debugging
    ; ======================== input ========================
    ; ; ------------------------ get size n ------------------------ 
    LEA rcx, [prompt_get_input_n]
    call printString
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
    LEA rcx, [prompt_get_input_A]
    call printString
    
    ; scanf C for float input
    SUB rsp, 8*5
    MOV rcx, input_float
    MOV rdx, A
    call scanf
    ADD rsp,8*5

    call printNewLine
    ; output A for debugging
    MOV rcx, output_float
    MOV rdx, qword [A]
    MOVQ xmm1, rdx
    SUB rsp, 8*5
    call printf
    ADD rsp,8*5
    
    ; ------------------------ input vector X ------------------------ 
    call printNewLine
    LEA rcx, [prompt_get_input_X]
    call printString
    call printNewLine

    
    ;r8 will be the counter
    MOV r8, 0x0000_0000_0000_0000
    ; r9 will be the iterator
    MOV r9, r8

    getElemVecX:
    PRINT_UDEC 8, r9
    ; expected: 0, 8, 16, ....
    call printNewLine

    ADD r9, [size]
    ; iterate -> next loop or continue
    INC r8
    CMP r8, [n]
    JNE getElemVecX
    
    ; ------------------------ input vector Y ------------------------ 
    call printNewLine
    LEA rcx, [prompt_get_input_X]
    call printString
    call printNewLine

    
    ; r8 will be the counter
    MOV r8, 0x0000_0000_0000_0000
    ; r9 will be the iterator
    MOV r9, r8

    getElemVecY:
    PRINT_UDEC 8, r9
    call printNewLine

    ADD r9, [size]
    ; iterate -> next loop or continue
    INC r8
    CMP r8, [n]
    JNE getElemVecY
    
endprogram:
    xor rax, rax
    ret