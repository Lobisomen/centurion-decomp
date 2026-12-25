; Is there an AdLib card?
; original: 0:055c-05b0

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  adlib_detect, reset_timers, write_register
        public  write_and_wait

; 0:055c - Start a timer of the card and see whether it runs out.
adlib_detect             proc    near
                         mov     dx, 388h
                         mov     bx, 389h
                         call    reset_timers
                         in      al, dx
                         and     al, 0e0h
                         mov     ah, al
                         mov     cx, 0ff02h
                         call    write_register
                         mov     cx, 2104h
                         call    write_register
                         mov     cx, 0ffffh
adlib_detect_1:
                         loop    adlib_detect_1
                         in      al, dx
                         and     al, 0e0h
                         push    ax
                         call    reset_timers
                         pop     cx
                         mov     ax, 0ffffh
                         cmp     cx, 0c0h
                         je      adlib_detect_2
                         mov     ax, 0
adlib_detect_2:
                         ret
adlib_detect             endp

; 0:0590 - Stop both timers and forget that they have run out.
reset_timers             proc    near
                         mov     cx, 6004h
                         call    write_register
                         mov     cx, 8004h
                         call    write_register
                         ret
reset_timers             endp

; 0:059d
write_register           proc    near
                         mov     al, cl
                         call    write_and_wait
                         mov     al, ch
                         call    write_and_wait
                         ret
write_register           endp

; 0:05a8 - The original does this for one port at a time, and waits a moment in between.
write_and_wait           proc    near
                         out     dx, al
                         xchg    bx, dx
                         jmp     short write_and_wait_1
write_and_wait_1:
                         jmp     short write_and_wait_2
write_and_wait_2:
                         ret
write_and_wait           endp

_TEXT   ends
        end
