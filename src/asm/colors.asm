; Colors of a VGA screen
; original: 0:01b6-01db

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  color_set

; 0:01b6
color                    = 10
red                      = 8
green                    = 6
blue                     = 4
color_set                proc    near
                         push    bp
                         mov     bp, sp
                         push    dx
                         mov     ax, [bp + color]
                         mov     dx, 3c8h
                         out     dx, al
                         jmp     short color_set_1
color_set_1:
                         mov     dx, 3c9h
                         mov     ax, [bp + red]
                         out     dx, al
                         jmp     short color_set_2
color_set_2:
                         mov     ax, [bp + green]
                         out     dx, al
                         jmp     short color_set_3
color_set_3:
                         mov     ax, [bp + blue]
                         out     dx, al
                         pop     dx
                         pop     bp
                         ret     8
color_set                endp

_TEXT   ends
        end
