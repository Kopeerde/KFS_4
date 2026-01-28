section .text
extern exception_handler  ; Ta fonction C

%macro isr_no_err 1
isr_stub_%1:
    cli
    push byte 0
    push byte %1
    jmp isr_common
%endmacro

%macro isr_err 1
isr_stub_%1:
    cli
    push byte %1
    jmp isr_common
%endmacro

%macro irq_stub 1
irq%1:
    cli
    push byte 0
    push byte (32 + %1)
    jmp isr_common
%endmacro

isr_common:
    pusha
    mov eax, [esp + 32]  ; IRQ num
    push eax
    call exception_handler
    add esp, 4
    popa
    add esp, 8           ; Clean pushes
    iret

; Exceptions 0-31
isr_no_err 0
isr_no_err 1
isr_no_err 2
isr_no_err 3
isr_no_err 4
isr_no_err 5
isr_no_err 6
isr_no_err 7
isr_err    8   ; DF
isr_no_err 9
isr_err    10
isr_err    11
isr_err    12
isr_err    13
isr_err    14
isr_no_err 15
isr_no_err 16
isr_err    17
isr_no_err 18
isr_no_err 19
isr_no_err 20
isr_no_err 21
isr_no_err 22
isr_no_err 23
isr_no_err 24
isr_no_err 25
isr_no_err 26
isr_no_err 27
isr_no_err 28
isr_no_err 29
isr_err    30
isr_no_err 31

%assign i 32
%assign j 0
%rep 16
    isr_stub_%+i: jmp irq%+j
%assign i i+1
%assign j j+1
%endrep


;isr_stub_32: jmp irq0
;isr_stub_33: jmp irq1
;isr_stub_34: jmp irq2
;isr_stub_35: jmp irq3
;isr_stub_36: jmp irq4
;isr_stub_37: jmp irq5
;isr_stub_38: jmp irq6
;isr_stub_39: jmp irq7
;isr_stub_40: jmp irq8
;isr_stub_41: jmp irq9
;isr_stub_42: jmp irq10
;isr_stub_43: jmp irq11
;isr_stub_44: jmp irq12
;isr_stub_45: jmp irq13
;isr_stub_46: jmp irq14
;isr_stub_47: jmp irq15


; IRQs 32-47
irq_stub 0
irq_stub 1  ; Keyboard !
irq_stub 2
irq_stub 3
irq_stub 4
irq_stub 5
irq_stub 6
irq_stub 7
irq_stub 8
irq_stub 9
irq_stub 10
irq_stub 11
irq_stub 12
irq_stub 13
irq_stub 14
irq_stub 15




global isr_stub_table
isr_stub_table:
%assign i 0
%rep 48
    dd isr_stub_%+i
%assign i i+1
%endrep
