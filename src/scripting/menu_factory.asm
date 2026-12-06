; The grade editor and display patches both precede this hook. At game entry +0Ah
; the parent is in its home slot and rbp, rsi, rdi and r12 are on the stack.
EXTERN s8_menu_factory_hook:QWORD
EXTERN s8_dispatch_menu_controls:PROC
EXTERN s8_adjust_damage:PROC
PUBLIC s8_build_menu_controls, s8_menu_factory_after_cheat
PUBLIC s8_damage_return

.code
s8_build_menu_controls PROC FRAME
    mov [rsp+20h], r9
    push rbp
    .pushreg rbp
    push rsi
    .pushreg rsi
    push rdi
    .pushreg rdi
    push r12
    .pushreg r12
    .endprolog
    jmp qword ptr [s8_menu_factory_hook+8] ; MinHook trampoline at entry +0Ah

; The game has already executed the prologue described above. Return to its
; caller's stack layout so the C++ menu handler gets a normal x64 call frame.
s8_menu_factory_after_cheat LABEL NEAR
    pop r12
    pop rdi
    pop rsi
    pop rbp
    jmp s8_dispatch_menu_controls
s8_build_menu_controls ENDP

; The game and cheat leave the computed damage in RAX and the context in RDI.
; The remaining pop restores the caller's RDI and exposes its real return slot.
s8_damage_return PROC
    mov rcx, rax
    mov rdx, rdi
    pop rdi
    mov r8, rsp
    jmp s8_adjust_damage
s8_damage_return ENDP
END
