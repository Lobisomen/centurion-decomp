; Copies of parts of a screen
; original: 0:953a-9711

        include graphics.inc

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   visible_screen:word
        extrn   graphics_display:word
        public  copy_by_display
copy_by_display         dw      copy_area_end
                        dw      copy_area_mcga
                        dw      copy_area_ega
                        dw      copy_area_tandy
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  screen_copy_area, copy_tandy_page

; 0:953a
from                     = 12
to                       = 10
area                     = 8
x                        = 6
y                        = 4
local_2                  = -2
local_4                  = -4
local_6                  = -6
local_8                  = -8
local_10                 = -10
local_12                 = -12
screen_copy_area         proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 0ch
                         push    bx
                         push    cx
                         push    dx
                         push    ds
                         push    es
                         push    si
                         push    di
                         mov     bx, [bp + to]
                         mov     ax, [bx + 4]
                         mov     es, ax
                         mov     di, [bx + 2]
                         mov     ax, [bx + 6]
                         mov     [bp + local_2], ax
                         mov     bx, [bx]
                         add     bx, [bp + y]
                         add     bx, [bp + y]
                         mov     [bp + local_12], bx
                         add     di, [bx]
                         mov     bx, [bp + from]
                         mov     ax, [bx + 4]
                         mov     [bp + local_6], ax
                         mov     cx, [bx + 2]
                         mov     ax, [bx + 6]
                         mov     [bp + local_4], ax
                         mov     si, [bx]
                         mov     bx, [bp + area]
                         mov     dx, [bx + 2]
                         add     si, dx
                         add     si, dx
                         mov     [bp + local_10], si
                         mov     si, [si]
                         add     si, cx
                         mov     ax, [bx + 6]
                         sub     ax, dx
                         inc     ax
                         mov     [bp + local_8], ax
                         mov     cx, [bx]
                         mov     dx, [bx + 4]
                         mov     bx, graphics_display
                         mov     ax, copy_by_display[bx]
                         mov     bx, [bp + x]
                         jmp     ax
copy_area_ega:
                         mov     ax, [bp + local_6]
                         mov     ds, ax
                         mov     ax, cx
                         mov     cl, 3
                         sar     word ptr [bp + local_4], cl
                         sar     word ptr [bp + local_2], cl
                         sar     ax, cl
                         add     si, ax
                         sar     bx, cl
                         add     di, bx
                         sar     dx, cl
                         sub     dx, ax
                         inc     dx
                         mov     cx, dx
                         mov     dx, 3ceh
                         mov     ax, 105h
                         out     dx, ax
                         mov     ax, [bp + local_4]
                         sub     ax, cx
                         mov     bx, [bp + local_2]
                         sub     bx, cx
                         mov     dx, cx
screen_copy_area_1:
                         mov     cx, dx
                         rep     movsb
                         add     si, ax
                         add     di, bx
                         dec     word ptr [bp + local_8]
                         jne     screen_copy_area_1
                         mov     dx, 3ceh
                         mov     ax, 5
                         out     dx, ax
                         jmp     short copy_area_end
copy_area_mcga:
                         mov     ax, [bp + local_6]
                         mov     ds, ax
                         add     si, cx
                         add     di, [bp + x]
                         sub     dx, cx
                         inc     dx
                         mov     ax, [bp + local_4]
                         sub     ax, dx
                         mov     bx, [bp + local_2]
                         sub     bx, dx
                         mov     cx, dx
                         mov     dx, cx
screen_copy_area_2:
                         mov     cx, dx
                         rep     movsb
                         add     si, ax
                         add     di, bx
                         dec     word ptr [bp + local_8]
                         jne     screen_copy_area_2
copy_area_end:
                         pop     di
                         pop     si
                         pop     es
                         pop     ds
                         pop     dx
                         pop     cx
                         pop     bx
                         mov     sp, bp
                         pop     bp
                         ret     10
copy_area_tandy:
                         sar     bx, 1
                         mov     [bp + local_2], bx
                         sar     cx, 1
                         mov     [bp + local_4], cx
                         sar     dx, 1
                         sub     dx, cx
                         mov     ax, dx
                         inc     ax
                         mov     bx, [bp + local_10]
                         mov     dx, [bp + local_12]
                         mov     cx, [bp + local_6]
                         mov     ds, cx
screen_copy_area_3:
                         mov     si, ss:[bx]
                         add     si, [bp + local_4]
                         xchg    bx, dx
                         mov     di, ss:[bx]
                         add     di, [bp + local_2]
                         xchg    bx, dx
                         add     dx, 2
                         add     bx, 2
                         mov     cx, ax
                         rep     movsb
                         dec     word ptr [bp + local_8]
                         jne     screen_copy_area_3
                         je      copy_area_end
screen_copy_area         endp

; 0:965e - Copy an area from one page of a Tandy to the same place on the other. Every row waits in normal
; memory while the page changes. In the end, the visible page is the one to draw on.
area                     = 8
from                     = 6
to                       = 4
local_2                  = -2
local_4                  = -4
local_6                  = -6
local_8                  = -8
local_169                = -169
copy_tandy_page          proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 0a9h
                         push    bx
                         push    cx
                         push    dx
                         push    ds
                         push    es
                         push    si
                         push    di
                         mov     ax, graphics_display
                         cmp     ax, 6
                         je      copy_tandy_page_1
                         jmp     copy_tandy_page_3
copy_tandy_page_1:
                         mov     bx, [bp + to]
                         mov     ax, [bx + 6]
                         mov     dx, [bx + 2]
                         sub     ax, dx
                         inc     ax
                         mov     [bp + local_8], ax
                         mov     ax, [bx]
                         sar     ax, 1
                         mov     [bp + local_2], ax
                         mov     cx, [bx + 4]
                         sar     cx, 1
                         sub     cx, ax
                         inc     cx
                         mov     [bp + local_6], cx
                         shl     dx, 1
                         mov     bx, visible_screen.rows
                         add     bx, dx
copy_tandy_page_2:
                         mov     dx, 3dfh
                         mov     al, [bp + area]
                         shl     al, 1
                         shl     al, 1
                         shl     al, 1
                         or      al, 0c6h
                         out     dx, al
                         mov     ax, 0b800h
                         mov     ds, ax
                         mov     si, ss:[bx]
                         add     si, [bp + local_2]
                         mov     [bp + local_4], si
                         mov     ax, ss
                         mov     es, ax
                         lea     di, [bp + local_169]
                         mov     cx, [bp + local_6]
                         rep     movsb
                         mov     dx, 3dfh
                         mov     al, [bp + from]
                         shl     al, 1
                         shl     al, 1
                         shl     al, 1
                         or      al, 0c6h
                         out     dx, al
                         mov     ax, es
                         mov     ds, ax
                         lea     si, [bp + local_169]
                         mov     ax, 0b800h
                         mov     es, ax
                         mov     di, [bp + local_4]
                         mov     cx, [bp + local_6]
                         rep     movsb
                         add     bx, 2
                         dec     word ptr [bp + local_8]
                         jne     copy_tandy_page_2
                         mov     dx, 3dfh
                         mov     al, 6
                         shl     al, 1
                         shl     al, 1
                         shl     al, 1
                         or      al, 0c6h
                         out     dx, al
copy_tandy_page_3:
                         pop     di
                         pop     si
                         pop     es
                         pop     ds
                         pop     dx
                         pop     cx
                         pop     bx
                         mov     sp, bp
                         pop     bp
                         ret     6
copy_tandy_page          endp

_TEXT   ends
        end
