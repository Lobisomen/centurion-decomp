; The timer: ticks, waiting, and the interrupt that keeps the sound going
; original: 0:0000-01b5

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   mouse_button:word
        extrn   sound_driver:dword
        extrn   sound_on:byte
        extrn   sound_present:byte
        comm    near file_buffer:byte:1024
        public  timer_ticks, timer_started_at, bios_timer_handler, bios_timer_countdown
        public  driver_sound_on
timer_ticks             dw      0, 0
timer_started_at        dw      0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh
                        dw      0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh
                        dw      0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh
                        dw      0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh, 0ffffh
bios_timer_handler      dw      0, 0
bios_timer_countdown    db      4
driver_sound_on         db      0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  timer_interrupt, timer_install, timer_restore
        public  timer_start, timer0_start, timer_start_all
        public  timer0_wait, pause_wait, timer_elapsed
        public  timer0_elapsed
        extrn   key_poll_as_mouse:near
        extrn   mouse_poll:near

; 0:0000 - Runs at every tick, whatever the game is doing. The BIOS keeps the time of day, so it still gets
; the ticks that it expects.
timer_interrupt          proc    near
                         clc
                         push    ax
                         push    bx
                         push    cx
                         push    dx
                         push    bp
                         push    di
                         push    si
                         push    ds
                         push    es
                         mov     ax, DGROUP
                         mov     ds, ax
                         inc     timer_ticks
                         jne     timer_interrupt_1
                         inc     timer_ticks + 2
timer_interrupt_1:
                         dec     bios_timer_countdown
                         jne     timer_interrupt_2
                         mov     al, 4
                         mov     bios_timer_countdown, al
                         int     64h
timer_interrupt_2:
                         mov     al, sound_present
                         or      al, al
                         je      timer_interrupt_5
                         mov     al, sound_on
                         cmp     al, driver_sound_on
                         je      timer_interrupt_4
                         mov     driver_sound_on, al
                         mov     al, sound_on
                         or      al, al
                         je      timer_interrupt_3
                         mov     ah, 4
                         call    sound_driver
                         jmp     short timer_interrupt_4
timer_interrupt_3:
                         mov     ah, 3
                         call    sound_driver
timer_interrupt_4:
                         mov     ah, 0
                         call    sound_driver
timer_interrupt_5:
                         mov     al, 20h
                         out     20h, al
                         pop     es
                         pop     ds
                         pop     si
                         pop     di
                         pop     bp
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     ax
                         iret
timer_interrupt          endp

; 0:0062
timer_install            proc    near
                         push    bx
                         push    dx
                         mov     ax, bios_timer_handler
                         or      ax, ax
                         jne     timer_install_1
                         mov     ax, bios_timer_handler + 2
                         or      ax, ax
                         jne     timer_install_1
                         mov     ax, 3508h
                         int     21h
                         mov     bios_timer_handler, bx
                         mov     bios_timer_handler + 2, es
                         push    ds
                         mov     ax, es
                         mov     ds, ax
                         mov     dx, bx
                         mov     ax, 2564h
                         int     21h
                         pop     ds
timer_install_1:
                         mov     ax, 2508h
                         push    ds
                         mov     dx, offset timer_interrupt + 1
                         mov     bx, _TEXT
                         mov     ds, bx
                         int     21h
                         pop     ds
                         mov     al, 0b6h
                         out     43h, al
                         mov     ax, 3fffh
                         out     40h, al
                         mov     al, ah
                         out     40h, al
                         pop     dx
                         pop     bx
                         ret
timer_install            endp

; 0:00ab
timer_restore            proc    near
                         push    dx
                         push    cx
                         mov     ax, bios_timer_handler
                         or      ax, bios_timer_handler + 2
                         je      timer_restore_1
                         mov     ax, 2508h
                         push    ds
                         mov     dx, bios_timer_handler
                         mov     cx, bios_timer_handler + 2
                         mov     ds, cx
                         int     21h
                         pop     ds
timer_restore_1:
                         mov     al, 0b6h
                         out     43h, al
                         mov     ax, 0ffffh
                         out     40h, al
                         mov     al, ah
                         out     40h, al
                         pop     cx
                         pop     dx
                         ret
timer_restore            endp

; 0:00d7
timer                    = 4
timer_start              proc    near
                         push    bp
                         mov     bp, sp
                         push    si
                         mov     si, [bp + timer]
                         and     si, 0fh
                         shl     si, 1
                         shl     si, 1
                         mov     ax, timer_ticks
                         mov     timer_started_at[si], ax
                         mov     ax, timer_ticks + 2
                         mov     timer_started_at + 2[si], ax
                         pop     si
                         pop     bp
                         ret     2
timer_start              endp

; 0:00f8
timer0_start             proc    near
                         xor     ax, ax
                         push    ax
                         call    timer_start
                         ret
timer0_start             endp

; 0:00ff
timer_start_all          proc    near
                         push    bx
                         push    cx
                         push    si
                         mov     ax, timer_ticks
                         mov     bx, timer_ticks + 2
                         mov     cx, 10h
                         xor     si, si
timer_start_all_1:
                         mov     timer_started_at[si], ax
                         mov     timer_started_at + 2[si], bx
                         add     si, 4
                         loop    timer_start_all_1
                         pop     si
                         pop     cx
                         pop     bx
                         ret
timer_start_all          endp

; 0:011f - Wait until this many ticks have passed since timer 0 was started.
ticks                    = 4
timer0_wait              proc    near
                         push    bp
                         mov     bp, sp
                         push    dx
                         mov     ax, timer_started_at
                         mov     dx, timer_started_at + 2
                         add     ax, [bp + ticks]
                         adc     dx, 0
timer0_wait_1:
                         cmp     dx, timer_ticks + 2
                         jb      timer0_wait_2
                         ja      timer0_wait_1
                         cmp     ax, timer_ticks
                         ja      timer0_wait_1
timer0_wait_2:
                         pop     dx
                         pop     bp
                         ret     2
timer0_wait              endp

; 0:0143 - Let some time pass, but stop at a click or a key. The original goes wrong if there is no mouse and
; the arrow keys move the pointer meanwhile: if the pointer is visible, the end of the wait becomes some
; unrelated number, and if it is hidden, the wait ends as soon as it gets beyond column 255.
ticks                    = 4
pause_wait               proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    dx
                         call    timer0_start
                         mov     bx, timer_started_at
                         mov     dx, timer_started_at + 2
                         add     bx, [bp + ticks]
                         adc     dx, 0
pause_wait_1:
                         cmp     dx, timer_ticks + 2
                         jb      pause_wait_2
                         call    mouse_poll
                         cmp     mouse_button, 0
                         jne     pause_wait_2
                         call    key_poll_as_mouse
                         cmp     ax, 0
                         jne     pause_wait_2
                         cmp     dx, timer_ticks + 2
                         ja      pause_wait_1
                         cmp     bx, timer_ticks
                         ja      pause_wait_1
pause_wait_2:
                         pop     dx
                         pop     bx
                         pop     bp
                         ret     2
pause_wait               endp

; 0:0183 - Ticks since the timer was started, or 65535 for "a long time". Original quirk: the answer is also
; 65535 whenever the upper half of the tick counter has changed since the start, even if only a few ticks have
; passed. That happens once every 65536 ticks, about every 15 minutes.
timer                    = 4
timer_elapsed            proc    near
                         push    bp
                         mov     bp, sp
                         push    dx
                         push    si
                         mov     si, [bp + timer]
                         and     si, 0fh
                         shl     si, 1
                         shl     si, 1
                         mov     ax, timer_ticks
                         mov     dx, timer_ticks + 2
                         sub     dx, timer_started_at + 2[si]
                         sbb     ax, timer_started_at[si]
                         or      dx, dx
                         je      timer_elapsed_1
                         mov     ax, 0ffffh
timer_elapsed_1:
                         pop     si
                         pop     dx
                         pop     bp
                         ret     2
timer_elapsed            endp

; 0:01ae
timer0_elapsed           proc    near
                         xor     ax, ax
                         push    ax
                         call    timer_elapsed
                         ret
timer0_elapsed           endp

_TEXT   ends
        end
