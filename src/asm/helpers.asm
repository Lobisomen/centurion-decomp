; Small helpers
; original: 0:0494-055c

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  screen_copy, text_table_copy, keys_clear
        public  add_capped, subtract_floored, draw_square
        public  same_sign
        extrn   draw_horizontal:near

; 0:0494 - Copy a full VGA screen. The original took two memory segments.
from                     = 6
to                       = 4
screen_copy              proc    near
                         push    bp
                         mov     bp, sp
                         push    cx
                         push    es
                         push    si
                         push    di
                         push    ds
                         mov     ax, [bp + to]
                         mov     es, ax
                         mov     ax, [bp + from]
                         mov     ds, ax
                         xor     si, si
                         mov     di, si
                         mov     cx, 7d00h
                         rep     movsw
                         pop     ds
                         pop     di
                         pop     si
                         pop     es
                         pop     cx
                         pop     bp
                         ret     4
screen_copy              endp

; 0:04b8 - Copy entry number `index` out of a text block. A block starts with a list of 16-bit offsets,
; counted from the start of the block. An entry runs from its own offset to the next one, so the list has one
; more offset than there are entries. No terminator is added.
to                       = 8
index                    = 6
table                    = 4
text_table_copy          proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    si
                         push    di
                         push    ds
                         mov     ax, ds
                         mov     es, ax
                         mov     di, [bp + to]
                         mov     bx, [bp + table]
                         mov     si, [bx]
                         mov     ax, [bx + 2]
                         mov     ds, ax
                         mov     bx, [bp + index]
                         shl     bx, 1
                         add     bx, si
                         mov     ax, [bx]
                         add     si, ax
                         inc     bx
                         inc     bx
                         mov     cx, [bx]
                         sub     cx, ax
                         rep     movsb
                         pop     ds
                         pop     di
                         pop     si
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     6
text_table_copy          endp

; 0:04ed - Forget the keys that were pressed but not read yet.
keys_clear               proc    near
                         mov     ah, 1
                         int     16h
                         je      keys_clear_1
                         mov     ah, 0
                         int     16h
                         jmp     keys_clear
keys_clear_1:
                         ret
keys_clear               endp

; 0:04fa
value                    = 8
amount                   = 6
maximum                  = 4
add_capped               proc    near
                         push    bp
                         mov     bp, sp
                         mov     ax, [bp + value]
                         add     ax, [bp + amount]
                         cmp     ax, [bp + maximum]
                         jle     add_capped_1
                         mov     ax, [bp + maximum]
add_capped_1:
                         pop     bp
                         ret     6
add_capped               endp

; 0:050f
value                    = 8
amount                   = 6
minimum                  = 4
subtract_floored         proc    near
                         push    bp
                         mov     bp, sp
                         mov     ax, [bp + value]
                         sub     ax, [bp + amount]
                         cmp     ax, [bp + minimum]
                         jge     subtract_floored_1
                         mov     ax, [bp + minimum]
subtract_floored_1:
                         pop     bp
                         ret     6
subtract_floored         endp

; 0:0524 - Draw a square of 3 x 3 pixels around a point.
x                        = 6
y                        = 4
draw_square              proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         mov     bx, [bp + x]
                         mov     dx, bx
                         dec     bx
                         inc     dx
                         mov     si, [bp + y]
                         dec     si
                         mov     cx, 3
draw_square_1:
                         push    bx
                         push    si
                         push    dx
                         call    draw_horizontal
                         inc     si
                         loop    draw_square_1
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     4
draw_square              endp

; 0:054a - Zero counts as positive.
a                        = 6
b                        = 4
same_sign                proc    near
                         push    bp
                         mov     bp, sp
                         mov     ax, [bp + a]
                         xor     ax, [bp + b]
                         not     ax
                         and     ax, 8000h
                         pop     bp
                         ret     4
same_sign                endp

_TEXT   ends
        end
