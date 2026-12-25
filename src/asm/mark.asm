; The marks on the map of the race track
; original: 4:de94-df87

        include graphics.inc

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   draw_target:word
        extrn   graphics_display:word
        public  mark_by_display, mark_lowest_rows
mark_by_display         dw      mark_end
                        dw      mark_mcga
                        dw      mark_ega
                        dw      mark_tandy
mark_lowest_rows        dw      8000h, 0c000h, 0e000h, 0f000h, 0f800h, 0fc00h, 0fe00h, 0ff00h
                        dw      0ff80h, 0ffc0h, 0ffe0h, 0fff0h, 0fff8h, 0fffch, 0fffeh, 0ffffh
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  track_mark_draw

; 4:de94 - Draw a mark on the track: a column of 16 dots, one for each bit of `looks` that is set. Only the
; upper and lower edge are checked, and there must be more than one row left above the lower one. EGA and
; Tandy cards draw whole bytes, so there the place is not exact.
x                        = 8
y                        = 6
looks                    = 4
track_mark_draw          proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    es
                         push    si
                         push    di
                         mov     ax, draw_target.pixels_at
                         mov     es, ax
                         mov     dx, [bp + y]
                         mov     cx, draw_target.clip_top
                         sub     cx, dx
                         js      track_mark_draw_1
                         cmp     cx, 10h
                         jge     mark_end
                         shl     word ptr [bp + looks], cl
                         add     [bp + y], cx
track_mark_draw_1:
                         mov     bx, draw_target.clip_bottom
                         sub     bx, dx
                         jle     mark_end
                         cmp     bx, 10h
                         jge     track_mark_draw_2
                         shl     bx, 1
                         mov     dx, mark_lowest_rows[bx]
                         and     [bp + looks], dx
track_mark_draw_2:
                         mov     bx, graphics_display
                         mov     ax, mark_by_display[bx]
                         mov     bx, [bp + y]
                         mov     di, draw_target.rows
                         shl     bx, 1
                         mov     di, [bx + di]
                         add     di, draw_target.pixels
                         mov     cx, [bp + looks]
                         jmp     ax
mark_end:
                         pop     di
                         pop     si
                         pop     es
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     6
mark_mcga:
                         add     di, [bp + x]
                         mov     ax, 5652h
track_mark_draw_3:
                         shl     cx, 1
                         jae     track_mark_draw_4
                         mov     es:[di], ax
track_mark_draw_4:
                         add     di, draw_target.across
                         or      cx, cx
                         jne     track_mark_draw_3
                         je      mark_end
mark_tandy:
                         mov     si, draw_target.rows
                         mov     dx, [bp + x]
                         shr     dx, 1
                         mov     al, 0f8h
track_mark_draw_5:
                         shl     cx, 1
                         jae     track_mark_draw_6
                         mov     di, [bx + si]
                         add     di, draw_target.pixels
                         add     di, dx
                         mov     es:[di], al
track_mark_draw_6:
                         add     bx, 2
                         or      cx, cx
                         jne     track_mark_draw_5
                         je      mark_end
mark_ega:
                         mov     ax, [bp + x]
                         shr     ax, 1
                         shr     ax, 1
                         shr     ax, 1
                         add     di, ax
                         mov     dx, 3ceh
                         mov     ah, 30h
                         mov     al, 8
                         out     dx, ax
                         mov     dx, 3ceh
                         mov     ah, 8
                         mov     al, 1
                         out     dx, ax
                         mov     dx, 3ceh
                         mov     ah, 8
                         mov     al, 0
                         out     dx, ax
                         mov     dx, draw_target.across
                         shr     dx, 1
                         shr     dx, 1
                         shr     dx, 1
                         mov     ah, 20h
track_mark_draw_7:
                         shl     cx, 1
                         jae     track_mark_draw_8
                         mov     al, ah
                         xchg    al, es:[di]
track_mark_draw_8:
                         add     di, dx
                         or      cx, cx
                         jne     track_mark_draw_7
                         mov     dx, 3ceh
                         mov     ah, 0ffh
                         mov     al, 8
                         out     dx, ax
                         mov     dx, 3ceh
                         mov     ah, 0
                         mov     al, 1
                         out     dx, ax
                         mov     dx, 3ceh
                         mov     ah, 0
                         mov     al, 0
                         out     dx, ax
                         jmp     mark_end
track_mark_draw          endp

_TEXT   ends
        end
