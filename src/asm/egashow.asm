; Which part of the EGA memory is on the screen
; original: 0:0388-03aa

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  ega_screen_show

; 0:0388 - The card shows its memory from this place on.
screen                   = 4
ega_screen_show          proc    near
                         push    bp
                         mov     bp, sp
                         push    dx
                         push    bx
                         mov     bx, [bp + screen]
                         mov     al, bl
                         mov     dx, 3d4h
                         mov     ah, al
                         mov     al, 0dh
                         out     dx, ax
                         mov     al, bh
                         mov     dx, 3d4h
                         mov     ah, al
                         mov     al, 0ch
                         out     dx, ax
                         pop     bx
                         pop     dx
                         pop     bp
                         ret     2
ega_screen_show          endp

_TEXT   ends
        end
