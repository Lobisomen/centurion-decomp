; Random numbers
; original: 0:075a-079d

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        public  random_state
random_state            dw      0eaeah, 4747h
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  clock_read, random_below

; 0:075a - The time of day, as the number of ticks since midnight. The upper half comes first.
clock_read               proc    near
                         push    cx
                         push    dx
                         xor     ah, ah
                         int     1ah
                         mov     random_state, cx
                         mov     random_state + 2, dx
                         pop     dx
                         pop     cx
                         ret
clock_read               endp

; 0:076b - Random number from 0 to limit - 1. Two simple generators with swapped constants, combined with XOR.
limit                    = 4
random_below             proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    dx
                         mov     ax, random_state
                         mov     bx, 7abdh
                         mul     bx
                         add     ax, 1b0fh
                         mov     random_state, ax
                         mov     ax, random_state + 2
                         mov     bx, 1b0fh
                         mul     bx
                         add     ax, 7abdh
                         mov     random_state + 2, ax
                         xor     ax, random_state
                         mov     bx, [bp + limit]
                         mul     bx
                         mov     ax, dx
                         pop     dx
                         pop     bx
                         pop     bp
                         ret     2
random_below             endp

_TEXT   ends
        end
