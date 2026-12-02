section .text
    bits 64
    default rel
    global daxpy_asm

daxpy_asm:
    ; =============== Initialize Data =============== 
    ; RCX   -> n
    ; XMM1  -> A
    ; R8    -> X
    ; R9    -> Y
    ; Stack -> Z

    ; align rbp to access the first element of Z
    PUSH rbp
    ; moves through shadow space (rsp + 48 bytes)
    MOV rbp, [rsp + 48]

    ; check n==0
    MOV rax, 0
    CMP rcx, rax
    JE endprogram


    ; =============== Initialize Data =============== 
    ; use rax to iterate (0 to n)
    MOV rax, 0
    calculate:
    MOVSD xmm0, [r8] ; save X[i] in xmm0
    MOVSD xmm2, [r9] ; save Y[i] in xmm2
    
    ; xmm1 -> A
    ; xmm0 -> X[i]
    ; xmm2 -> Y[i]

    MULSD xmm0, xmm1 ; X[i] = X[i]*A
    ADDSD xmm0, xmm2 ; X[i] = X[i]+Y[i]

    ; assign result to Z[i]
    MOVSD [rbp], xmm0

    ; move iterators to next item
    ADD r8, 8
    ADD r9, 8
    ADD rbp, 8

    ; if n==0; end program; 
    ; otherwise, loop again
    INC rax
    CMP rax, rcx
    JNE calculate


endprogram:
    POP rbp
    ret