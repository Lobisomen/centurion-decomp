; Text for the DOS screen
; original: 0:9a8e-9aa8

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  text_print

; 0:9a8e
text                     = 6
length_                  = 4
text_print               proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         mov     ah, 40h
                         mov     bx, 1
                         mov     cx, [bp + length_]
                         mov     dx, [bp + text]
                         int     21h
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     4
text_print               endp

_TEXT   ends
        end
