.586P
.model flat, stdcall
ExitProcess PROTO STDCALL :DWORD
idd_print PROTO C, argCount:DWORD, kinds:DWORD, values:DWORD
idd_input PROTO STDCALL
idd_melt PROTO STDCALL, pStr:DWORD
idd_inspect PROTO STDCALL, kind:DWORD
idd_signal PROTO STDCALL, value:DWORD
idd_overflow PROTO STDCALL
SetConsoleOutputCP PROTO STDCALL :DWORD
.const
lit_1 LABEL BYTE
    BYTE 248, 224, 245, 242, 224, 32, 231, 237, 224, 237, 232, 233
    BYTE 0
lit_2 LABEL BYTE
    BYTE 49, 32, 45, 32, 234, 243, 225, 232, 242, 44, 32, 50
    BYTE 32, 45, 32, 239, 229, 240, 238, 44, 32, 51, 32, 45
    BYTE 32, 238, 239, 229, 240, 224, 246, 232, 232, 44, 32, 52
    BYTE 32, 45, 32, 226, 251, 245, 238, 228, 0
lit_5 LABEL BYTE
    BYTE 194, 226, 229, 228, 232, 242, 229, 32, 247, 232, 241, 235
    BYTE 238, 32, 226, 32, 228, 226, 238, 232, 247, 237, 238, 236
    BYTE 32, 226, 232, 228, 229, 40, 239, 238, 241, 235, 229, 228
    BYTE 238, 226, 224, 242, 229, 235, 252, 237, 238, 241, 242, 252
    BYTE 32, 228, 235, 232, 237, 238, 233, 32, 56, 32, 232, 231
    BYTE 32, 48, 32, 232, 32, 49, 32, 232, 32, 241, 243, 244
    BYTE 244, 232, 234, 241, 32, 228, 32, 226, 32, 234, 238, 237
    BYTE 246, 229, 58, 32, 41, 0
lit_8 LABEL BYTE
    BYTE 32, 226, 32, 228, 229, 241, 255, 242, 232, 247, 237, 238
    BYTE 233, 32, 241, 232, 241, 242, 229, 236, 229, 32, 240, 224
    BYTE 226, 229, 237, 32, 0
lit_9 LABEL BYTE
    BYTE 242, 232, 239, 32, 247, 232, 241, 235, 224, 58, 32, 0
lit_13 LABEL BYTE
    BYTE 205, 224, 228, 32, 247, 232, 241, 235, 238, 236, 32, 239
    BYTE 240, 238, 232, 231, 226, 229, 235, 232, 32, 241, 235, 229
    BYTE 228, 243, 254, 249, 232, 229, 32, 238, 239, 229, 240, 224
    BYTE 246, 232, 232, 32, 40, 247, 232, 241, 235, 238, 46, 239
    BYTE 229, 240, 229, 226, 229, 240, 237, 243, 242, 252, 32, 45
    BYTE 32, 49, 53, 41, 47, 50, 48, 32, 61, 32, 0
lit_15 LABEL BYTE
    BYTE 226, 226, 229, 228, 232, 242, 229, 32, 226, 224, 248, 229
    BYTE 32, 232, 236, 255, 58, 32, 0
lit_17 LABEL BYTE
    BYTE 242, 232, 239, 32, 226, 226, 238, 228, 224, 58, 32, 0
lit_18 LABEL BYTE
    BYTE 196, 238, 225, 240, 238, 32, 239, 238, 230, 224, 235, 238
    BYTE 226, 224, 242, 252, 32, 226, 32, 236, 232, 240, 32, 204
    BYTE 224, 233, 237, 234, 240, 224, 244, 242, 44, 32, 0
lit_20 LABEL BYTE
    BYTE 49, 32, 45, 32, 239, 240, 232, 225, 224, 226, 232, 242
    BYTE 252, 32, 234, 32, 247, 232, 241, 235, 243, 32, 49, 40
    BYTE 232, 237, 234, 240, 229, 236, 229, 237, 242, 41, 32, 50
    BYTE 32, 45, 32, 238, 242, 237, 255, 242, 252, 32, 238, 242
    BYTE 32, 247, 232, 241, 235, 224, 32, 49, 40, 228, 229, 234
    BYTE 240, 229, 236, 229, 237, 242, 41, 58, 32, 0
lit_23 LABEL BYTE
    BYTE 208, 229, 231, 243, 235, 252, 242, 224, 242, 32, 232, 237
    BYTE 234, 240, 229, 236, 229, 237, 242, 224, 58, 32, 0
lit_25 LABEL BYTE
    BYTE 208, 229, 231, 243, 235, 252, 242, 224, 242, 32, 228, 229
    BYTE 234, 240, 229, 236, 229, 237, 242, 224, 58, 32, 0
lit_27 LABEL BYTE
    BYTE 226, 251, 245, 238, 228, 32, 232, 231, 32, 248, 224, 245
    BYTE 242, 251, 0
lit_29 LABEL BYTE
    BYTE 232, 241, 241, 235, 229, 228, 238, 226, 224, 237, 232, 229
    BYTE 32, 231, 224, 226, 229, 240, 248, 229, 237, 238, 33, 0
.data
g_3 DWORD 1
g_6 DWORD 0
g_7 DWORD 0
g_10 DWORD 15
g_16 DWORD 3
g_21 DWORD 1
argValues DWORD 256 DUP(0)
argKinds DWORD 256 DUP(0)


.code

Mir PROC
    push ebp
    mov ebp, esp
    push 1251
    call SetConsoleOutputCP
    mov eax, OFFSET lit_1
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 1
    call idd_print
    add esp, 12
    mov eax, OFFSET lit_2
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 1
    call idd_print
    add esp, 12
    invoke idd_input
    push eax
    pop eax
    invoke idd_melt, eax
    push eax
    pop eax
    mov DWORD PTR [g_3], eax
    mov eax, DWORD PTR [g_3]
    push eax
    mov eax, 1
    push eax
    pop eax
    mov ebx, eax
    mov eax, DWORD PTR [esp]
    cmp eax, ebx
    jne chest_next_1
    mov eax, OFFSET lit_5
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 1
    call idd_print
    add esp, 12
    invoke idd_input
    push eax
    pop eax
    mov DWORD PTR [g_6], eax
    mov eax, DWORD PTR [g_6]
    push eax
    pop eax
    invoke idd_signal, eax
    push eax
    pop eax
    mov DWORD PTR [g_7], eax
    mov eax, DWORD PTR [g_6]
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    mov eax, OFFSET lit_8
    push eax
    pop eax
    mov DWORD PTR [argValues + 4], eax
    mov DWORD PTR [argKinds + 4], 2
    mov eax, DWORD PTR [g_7]
    push eax
    pop eax
    mov DWORD PTR [argValues + 8], eax
    mov DWORD PTR [argKinds + 8], 1
    push OFFSET argValues
    push OFFSET argKinds
    push 3
    call idd_print
    add esp, 12
    mov eax, OFFSET lit_9
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    invoke idd_inspect, 1
    push eax
    pop eax
    mov DWORD PTR [argValues + 4], eax
    mov DWORD PTR [argKinds + 4], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 2
    call idd_print
    add esp, 12
    mov eax, DWORD PTR [g_7]
    push eax
    pop eax
    neg eax
    test eax, eax
    js kubit_neg_2
    cmp eax, 127
    jg kubit_overflow
    jmp kubit_valid_3
kubit_neg_2:
    cmp eax, -128
    jl kubit_overflow
kubit_valid_3:
    push eax
    mov eax, 15
    push eax
    pop ebx
    pop eax
    sub eax, ebx
    test eax, eax
    js kubit_neg_4
    cmp eax, 127
    jg kubit_overflow
    jmp kubit_valid_5
kubit_neg_4:
    cmp eax, -128
    jl kubit_overflow
kubit_valid_5:
    push eax
    mov eax, 20
    push eax
    pop ebx
    pop eax
    cdq
    idiv ebx
    test eax, eax
    js kubit_neg_6
    cmp eax, 127
    jg kubit_overflow
    jmp kubit_valid_7
kubit_neg_6:
    cmp eax, -128
    jl kubit_overflow
kubit_valid_7:
    push eax
    pop eax
    mov DWORD PTR [g_10], eax
    mov eax, OFFSET lit_13
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    mov eax, DWORD PTR [g_10]
    push eax
    pop eax
    mov DWORD PTR [argValues + 4], eax
    mov DWORD PTR [argKinds + 4], 1
    push OFFSET argValues
    push OFFSET argKinds
    push 2
    call idd_print
    add esp, 12
    jmp chest_end_0
chest_next_1:
    mov eax, 2
    push eax
    pop eax
    mov ebx, eax
    mov eax, DWORD PTR [esp]
    cmp eax, ebx
    jne chest_next_8
    mov eax, OFFSET lit_15
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 1
    call idd_print
    add esp, 12
    invoke idd_input
    push eax
    pop eax
    mov DWORD PTR [g_16], eax
    mov eax, OFFSET lit_17
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    invoke idd_inspect, 2
    push eax
    pop eax
    mov DWORD PTR [argValues + 4], eax
    mov DWORD PTR [argKinds + 4], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 2
    call idd_print
    add esp, 12
    mov eax, OFFSET lit_18
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    mov eax, DWORD PTR [g_16]
    push eax
    pop eax
    mov DWORD PTR [argValues + 4], eax
    mov DWORD PTR [argKinds + 4], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 2
    call idd_print
    add esp, 12
    jmp chest_end_0
chest_next_8:
    mov eax, 3
    push eax
    pop eax
    mov ebx, eax
    mov eax, DWORD PTR [esp]
    cmp eax, ebx
    jne chest_next_9
    mov eax, OFFSET lit_20
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 1
    call idd_print
    add esp, 12
    invoke idd_input
    push eax
    pop eax
    invoke idd_melt, eax
    push eax
    pop eax
    mov DWORD PTR [g_21], eax
    mov eax, DWORD PTR [g_21]
    push eax
    mov eax, 1
    push eax
    pop eax
    mov ebx, eax
    mov eax, DWORD PTR [esp]
    cmp eax, ebx
    jne chest_next_11
    mov eax, DWORD PTR [g_21]
    inc eax
    test eax, eax
    js kubit_neg_12
    cmp eax, 127
    jg kubit_overflow
    jmp kubit_valid_13
kubit_neg_12:
    cmp eax, -128
    jl kubit_overflow
kubit_valid_13:
    mov DWORD PTR [g_21], eax
    mov eax, OFFSET lit_23
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    mov eax, DWORD PTR [g_21]
    push eax
    pop eax
    mov DWORD PTR [argValues + 4], eax
    mov DWORD PTR [argKinds + 4], 1
    push OFFSET argValues
    push OFFSET argKinds
    push 2
    call idd_print
    add esp, 12
    jmp chest_end_10
chest_next_11:
    mov eax, 2
    push eax
    pop eax
    mov ebx, eax
    mov eax, DWORD PTR [esp]
    cmp eax, ebx
    jne chest_next_14
    mov eax, DWORD PTR [g_21]
    dec eax
    test eax, eax
    js kubit_neg_15
    cmp eax, 127
    jg kubit_overflow
    jmp kubit_valid_16
kubit_neg_15:
    cmp eax, -128
    jl kubit_overflow
kubit_valid_16:
    mov DWORD PTR [g_21], eax
    mov eax, OFFSET lit_25
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    mov eax, DWORD PTR [g_21]
    push eax
    pop eax
    mov DWORD PTR [argValues + 4], eax
    mov DWORD PTR [argKinds + 4], 1
    push OFFSET argValues
    push OFFSET argKinds
    push 2
    call idd_print
    add esp, 12
    jmp chest_end_10
chest_next_14:
    add esp, 4
chest_end_10:
    jmp chest_end_0
chest_next_9:
    mov eax, 4
    push eax
    pop eax
    mov ebx, eax
    mov eax, DWORD PTR [esp]
    cmp eax, ebx
    jne chest_next_17
    mov eax, OFFSET lit_27
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 1
    call idd_print
    add esp, 12
    mov eax, 0
    invoke ExitProcess, eax
    jmp chest_end_0
chest_next_17:
    add esp, 4
chest_end_0:
    mov eax, OFFSET lit_29
    push eax
    pop eax
    mov DWORD PTR [argValues + 0], eax
    mov DWORD PTR [argKinds + 0], 2
    push OFFSET argValues
    push OFFSET argKinds
    push 1
    call idd_print
    add esp, 12
    mov eax, 0
    invoke ExitProcess, eax
    jmp mir_end
kubit_overflow:
    invoke idd_overflow
mir_end:
    mov esp, ebp
    pop ebp
    ret
Mir ENDP

main PROC
    call Mir
    invoke ExitProcess, 0
main ENDP

end main