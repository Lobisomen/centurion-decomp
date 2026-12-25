; Lines
; original: 0:9288-9539

        include graphics.inc

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   draw_target:word
        extrn   draw_color:word
        extrn   graphics_display:word
        extrn   pixel_masks:byte
        extrn   tandy_two_pixels:byte
        public  line_step_both, line_step_one, line_row_bytes, line_by_display
line_step_both          dw      0
line_step_one           dw      0
line_row_bytes          dw      0
line_by_display         dw      draw_line_end
                        dw      draw_line_mcga
                        dw      draw_line_ega
                        dw      draw_line_tandy
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  draw_line

; 0:9288
x1                       = 10
y1                       = 8
x2                       = 6
y2                       = 4
draw_line                proc    near
                         push    bp
                         mov     bp, sp
                         push    si
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         push    es
                         mov     ax, draw_target.pixels_at
                         mov     es, ax
                         mov     bx, [bp + y1]
                         mov     si, [bp + x1]
                         cmp     si, [bp + x2]
                         jle     draw_line_1
                         xchg    si, [bp + x2]
                         mov     [bp + x1], si
                         xchg    bx, [bp + y2]
                         mov     [bp + y1], bx
draw_line_1:
                         mov     di, draw_target.rows
                         shl     bx, 1
                         mov     di, [bx + di]
                         add     di, draw_target.pixels
                         mov     bx, graphics_display
                         mov     ax, line_by_display[bx]
                         jmp     ax
draw_line_ega:
                         mov     dx, 3ceh
                         mov     ax, 205h
                         out     dx, ax
                         mov     cx, [bp + x2]
                         sub     cx, si
                         mov     bx, draw_target.across
                         sar     bx, 1
                         sar     bx, 1
                         sar     bx, 1
                         mov     dx, [bp + y2]
                         sub     dx, [bp + y1]
                         or      dx, dx
                         jns     draw_line_2
                         neg     bx
                         neg     dx
draw_line_2:
                         mov     line_row_bytes, bx
                         mov     ax, si
                         sar     ax, 1
                         sar     ax, 1
                         sar     ax, 1
                         add     di, ax
                         mov     bx, draw_color
                         mov     bh, bl
                         or      cx, cx
                         jne     draw_line_4
                         mov     cx, dx
                         inc     cx
                         and     si, 7
                         mov     dx, 3ceh
                         mov     ah, pixel_masks[si]
                         mov     al, 8
                         out     dx, ax
                         mov     bp, line_row_bytes
draw_line_3:
                         mov     bl, bh
                         xchg    bl, es:[di]
                         add     di, bp
                         loop    draw_line_3
                         jmp     draw_line_13
draw_line_4:
                         cmp     cx, dx
                         jle     draw_line_8
                         shl     dx, 1
                         mov     line_step_both, dx
                         sub     dx, cx
                         mov     bp, dx
                         sub     dx, cx
                         mov     line_step_one, dx
                         mov     dx, 3ceh
                         mov     al, 8
                         inc     cx
draw_line_5:
                         and     si, 7
                         mov     ah, pixel_masks[si]
                         out     dx, ax
                         mov     bl, bh
                         xchg    bl, es:[di]
                         inc     si
                         cmp     si, 8
                         jne     draw_line_6
                         inc     di
draw_line_6:
                         or      bp, bp
                         jns     draw_line_7
                         add     bp, line_step_both
                         loop    draw_line_5
                         jmp     short draw_line_13
draw_line_7:
                         add     di, line_row_bytes
                         add     bp, line_step_one
                         loop    draw_line_5
                         jmp     short draw_line_13
draw_line_8:
                         shl     cx, 1
                         mov     line_step_both, cx
                         sub     cx, dx
                         mov     bp, cx
                         sub     cx, dx
                         mov     line_step_one, cx
                         mov     cx, dx
                         inc     cx
                         mov     dx, 3ceh
                         mov     al, 8
draw_line_9:
                         and     si, 7
                         mov     ah, pixel_masks[si]
                         out     dx, ax
draw_line_10:
                         mov     bl, bh
                         xchg    bl, es:[di]
                         add     di, line_row_bytes
                         or      bp, bp
                         jns     draw_line_11
                         add     bp, line_step_both
                         loop    draw_line_10
                         jmp     short draw_line_13
draw_line_11:
                         inc     si
                         cmp     si, 8
                         jne     draw_line_12
                         inc     di
draw_line_12:
                         add     bp, line_step_one
                         loop    draw_line_9
draw_line_13:
                         mov     dx, 3ceh
                         mov     ah, 0ffh
                         mov     al, 8
                         out     dx, ax
                         mov     dx, 3ceh
                         mov     ax, 5
                         out     dx, ax
                         jmp     draw_line_end
draw_line_tandy:
                         mov     cx, [bp + x2]
                         sub     cx, si
                         mov     bx, 2
                         mov     dx, [bp + y2]
                         sub     dx, [bp + y1]
                         or      dx, dx
                         jns     draw_line_14
                         neg     bx
                         neg     dx
draw_line_14:
                         mov     line_row_bytes, bx
                         mov     ax, si
                         sar     ax, 1
                         add     di, ax
                         mov     bx, draw_color
                         and     bx, 0fh
                         mov     ah, tandy_two_pixels[bx]
                         mov     bx, [bp + y1]
                         shl     bx, 1
                         cmp     cx, dx
                         jle     draw_line_19
                         shl     dx, 1
                         mov     line_step_both, dx
                         sub     dx, cx
                         mov     bp, dx
                         sub     dx, cx
                         mov     line_step_one, dx
                         inc     cx
draw_line_15:
                         mov     dx, 0f00fh
                         test    si, 1
                         je      draw_line_16
                         not     dx
draw_line_16:
                         mov     al, ah
                         and     al, dh
                         and     es:[di], dl
                         or      es:[di], al
                         inc     si
                         test    si, 1
                         jne     draw_line_17
                         inc     di
draw_line_17:
                         or      bp, bp
                         jns     draw_line_18
                         add     bp, line_step_both
                         loop    draw_line_15
                         jmp     short draw_line_24
draw_line_18:
                         add     bp, line_step_one
                         add     bx, line_row_bytes
                         mov     di, draw_target.rows
                         mov     di, [bx + di]
                         add     di, draw_target.pixels
                         mov     dx, si
                         sar     dx, 1
                         add     di, dx
                         loop    draw_line_15
                         jmp     short draw_line_24
draw_line_19:
                         shl     cx, 1
                         mov     line_step_both, cx
                         sub     cx, dx
                         mov     bp, cx
                         sub     cx, dx
                         mov     line_step_one, cx
                         mov     cx, dx
                         inc     cx
draw_line_20:
                         mov     dx, 0f00fh
                         test    si, 1
                         je      draw_line_21
                         not     dx
draw_line_21:
                         mov     al, ah
                         and     al, dh
                         and     es:[di], dl
                         or      es:[di], al
                         add     bx, line_row_bytes
                         mov     di, draw_target.rows
                         mov     di, [bx + di]
                         add     di, draw_target.pixels
                         mov     dx, si
                         sar     dx, 1
                         add     di, dx
                         or      bp, bp
                         jns     draw_line_22
                         add     bp, line_step_both
                         loop    draw_line_20
                         jmp     short draw_line_24
draw_line_22:
                         add     bp, line_step_one
                         inc     si
                         test    si, 1
                         jne     draw_line_23
                         inc     di
draw_line_23:
                         loop    draw_line_20
draw_line_24:
                         jmp     draw_line_end
draw_line_mcga:
                         add     di, si
                         mov     cx, [bp + x2]
                         sub     cx, si
                         mov     bx, draw_target.across
                         mov     dx, [bp + y2]
                         sub     dx, [bp + y1]
                         or      dx, dx
                         jns     draw_line_25
                         neg     bx
                         neg     dx
draw_line_25:
                         mov     bp, bx
                         mov     ax, draw_color
                         or      cx, cx
                         jne     draw_line_28
                         or      dx, dx
                         jne     draw_line_26
                         jmp     short draw_line_35
draw_line_26:
                         mov     cx, dx
draw_line_27:
                         mov     es:[di], al
                         add     di, bp
                         loop    draw_line_27
                         jmp     short draw_line_35
draw_line_28:
                         or      dx, dx
                         jne     draw_line_29
                         rep     stosb
                         jmp     short draw_line_35
draw_line_29:
                         cmp     cx, dx
                         jle     draw_line_32
                         shl     dx, 1
                         mov     line_step_both, dx
                         sub     dx, cx
                         mov     bx, dx
                         sub     dx, cx
                         mov     line_step_one, dx
draw_line_30:
                         stosb
                         or      bx, bx
                         jns     draw_line_31
                         add     bx, line_step_both
                         loop    draw_line_30
                         jmp     short draw_line_35
draw_line_31:
                         add     di, bp
                         add     bx, line_step_one
                         loop    draw_line_30
                         jmp     short draw_line_35
draw_line_32:
                         shl     cx, 1
                         mov     line_step_both, cx
                         sub     cx, dx
                         mov     bx, cx
                         sub     cx, dx
                         mov     line_step_one, cx
                         mov     cx, dx
draw_line_33:
                         mov     es:[di], al
                         add     di, bp
                         or      bx, bx
                         jns     draw_line_34
                         add     bx, line_step_both
                         loop    draw_line_33
                         jmp     short draw_line_35
draw_line_34:
                         inc     di
                         add     bx, line_step_one
                         loop    draw_line_33
draw_line_35:
                         mov     es:[di], al
draw_line_end:
                         pop     es
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     si
                         pop     bp
                         ret     8
draw_line                endp

_TEXT   ends
        end
