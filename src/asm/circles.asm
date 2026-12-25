; Circles: hits by the missiles of the sea battle
; original: 0:05b0-0631

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  circle_contains, circles_touch

; 0:05b0 - Correct while distances stay below 256; larger ones wrap around. On a 320 x 200 screen a far corner
; can therefore count as a hit.
x                        = 8
y                        = 6
circle                   = 4
circle_contains          proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         mov     bx, [bp + circle]
                         mov     ax, [bx]
                         sub     ax, [bp + x]
                         cwd
                         xor     ax, dx
                         sub     ax, dx
                         mul     ax
                         mov     cx, ax
                         mov     ax, [bx + 2]
                         sub     ax, [bp + y]
                         cwd
                         xor     ax, dx
                         sub     ax, dx
                         mul     ax
                         add     cx, ax
                         mov     ax, [bx + 4]
                         mul     ax
                         cmp     cx, ax
                         ja      circle_contains_1
                         mov     ax, 0ffffh
                         jmp     short circle_contains_2
circle_contains_1:
                         xor     ax, ax
circle_contains_2:
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     6
circle_contains          endp

; 0:05ed - Same limits as circle_contains.
a                        = 6
b                        = 4
circles_touch            proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         mov     bx, [bp + a]
                         mov     si, [bp + b]
                         mov     ax, [bx]
                         sub     ax, [si]
                         cwd
                         xor     ax, dx
                         sub     ax, dx
                         mul     ax
                         mov     cx, ax
                         mov     ax, [bx + 2]
                         sub     ax, [si + 2]
                         cwd
                         xor     ax, dx
                         sub     ax, dx
                         mul     ax
                         add     cx, ax
                         mov     ax, [bx + 4]
                         add     ax, [si + 4]
                         mul     ax
                         cmp     cx, ax
                         ja      circles_touch_1
                         mov     ax, 0ffffh
                         jmp     short circles_touch_2
circles_touch_1:
                         xor     ax, ax
circles_touch_2:
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     4
circles_touch            endp

_TEXT   ends
        end
