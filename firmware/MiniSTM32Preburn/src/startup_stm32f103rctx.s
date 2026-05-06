.syntax unified
.cpu cortex-m3
.thumb

.global g_pfnVectors
.global Reset_Handler

.section .text.Reset_Handler
.weak Reset_Handler
.type Reset_Handler, %function
Reset_Handler:
    ldr   r0, =_estack
    mov   sp, r0

    ldr   r0, =_sdata
    ldr   r1, =_edata
    ldr   r2, =_etext
CopyData:
    cmp   r0, r1
    bcc   CopyDataLoop
    b     ZeroBss
CopyDataLoop:
    ldr   r3, [r2], #4
    str   r3, [r0], #4
    b     CopyData

ZeroBss:
    ldr   r0, =_sbss
    ldr   r1, =_ebss
    movs  r2, #0
ZeroBssLoop:
    cmp   r0, r1
    bcc   ZeroBssStore
    b     CallMain
ZeroBssStore:
    str   r2, [r0], #4
    b     ZeroBssLoop

CallMain:
    bl    main
LoopForever:
    b     LoopForever

.size Reset_Handler, .-Reset_Handler

.section .text.Default_Handler,"ax",%progbits
Default_Handler:
    b Default_Handler

.macro weak_handler name
    .weak \name
    .thumb_set \name, Default_Handler
.endm

weak_handler NMI_Handler
weak_handler HardFault_Handler
weak_handler MemManage_Handler
weak_handler BusFault_Handler
weak_handler UsageFault_Handler
weak_handler SVC_Handler
weak_handler DebugMon_Handler
weak_handler PendSV_Handler
weak_handler SysTick_Handler

.section .isr_vector,"a",%progbits
.type g_pfnVectors, %object
g_pfnVectors:
    .word _estack
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler

    .rept 60
    .word Default_Handler
    .endr

.size g_pfnVectors, .-g_pfnVectors
