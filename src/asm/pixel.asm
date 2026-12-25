; Single pixels, and the rows of a screen
; original: 0:830a-84f7

        include graphics.inc

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   draw_target:word
        extrn   own_segment:word
        public  draw_color, pixel_masks, tandy_two_pixels, pixel_by_display
        public  color_by_display, clipping, graphics_display, row_bytes_by_display
        public  rows_by_display
draw_color              dw      0
pixel_masks             db      80h, 40h, 20h, 10h, 8, 4, 2, 1
tandy_two_pixels        db      0, 11h, 22h, 33h, 44h, 55h, 66h, 77h
                        db      88h, 99h, 0aah, 0bbh, 0cch, 0ddh, 0eeh, 0ffh
pixel_by_display        dw      draw_pixel_end
                        dw      draw_pixel_mcga
                        dw      draw_pixel_ega
                        dw      draw_pixel_tandy
color_by_display        dw      pixel_color_end
                        dw      pixel_color_mcga
                        dw      pixel_color_ega
                        dw      pixel_color_tandy
clipping                dw      0ffffh
graphics_display        dw      0
row_bytes_by_display    dw      0, 140h, 28h, 0a0h
rows_by_display         dw      rows_none
                        dw      rows_mcga
                        dw      fill_rows
                        dw      rows_tandy
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  draw_pixel, pixel_color, show_visible_screen
        public  fill_rows, text_mode_show, video_mode_current
        public  video_mode_use, retrace_wait

; 0:830a
x                        = 6
y                        = 4
draw_pixel               proc    near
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
                         mov     cx, [bp + x]
                         mov     ax, [bp + y]
                         test    clipping, 0ffffh
                         je      draw_pixel_1
                         cmp     ax, draw_target.clip_top
                         jl      draw_pixel_end
                         cmp     ax, draw_target.clip_bottom
                         jg      draw_pixel_end
                         cmp     cx, draw_target.clip_left
                         jl      draw_pixel_end
                         cmp     cx, draw_target.clip_right
                         jg      draw_pixel_end
draw_pixel_1:
                         mov     di, draw_target.rows
                         mov     bx, ax
                         shl     bx, 1
                         mov     di, [bx + di]
                         add     di, draw_target.pixels
                         mov     bx, graphics_display
                         mov     ax, pixel_by_display[bx]
                         jmp     ax
draw_pixel_mcga:
                         add     di, cx
                         mov     ax, draw_color
                         cmp     ah, 40h
                         je      draw_pixel_2
                         mov     es:[di], al
                         jmp     short draw_pixel_end
draw_pixel_2:
                         xor     es:[di], al
                         jmp     short draw_pixel_end
draw_pixel_tandy:
                         mov     bx, draw_color
                         mov     dh, bh
                         and     bx, 0fh
                         mov     dl, tandy_two_pixels[bx]
                         shr     cx, 1
                         mov     bx, 0ff0h
                         jb      draw_pixel_3
                         not     bx
draw_pixel_3:
                         add     di, cx
                         cmp     dh, 40h
                         jne     draw_pixel_4
                         and     dl, bh
                         xor     es:[di], dl
                         jmp     short draw_pixel_end
draw_pixel_4:
                         and     dl, bh
                         and     es:[di], bl
                         or      es:[di], dl
draw_pixel_end:
                         pop     di
                         pop     si
                         pop     es
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     4
draw_pixel_ega:
                         mov     dx, 3ceh
                         mov     ax, 205h
                         out     dx, ax
                         mov     si, cx
                         and     si, 7
                         sar     cx, 1
                         sar     cx, 1
                         sar     cx, 1
                         add     di, cx
                         mov     dx, 3ceh
                         mov     ah, pixel_masks[si]
                         mov     al, 8
                         out     dx, ax
                         mov     bx, draw_color
                         cmp     bh, 40h
                         jne     draw_pixel_5
                         mov     dx, 3ceh
                         mov     ax, 1803h
                         out     dx, ax
draw_pixel_5:
                         xchg    bl, es:[di]
                         mov     dx, 3ceh
                         mov     ax, 3
                         out     dx, ax
                         mov     dx, 3ceh
                         mov     ah, 0ffh
                         mov     al, 8
                         out     dx, ax
                         mov     dx, 3ceh
                         mov     ax, 5
                         out     dx, ax
                         jmp     draw_pixel_end
draw_pixel               endp

; 0:83e9
x                        = 6
y                        = 4
pixel_color              proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    es
                         push    di
                         mov     di, draw_target.rows
                         mov     ax, draw_target.pixels_at
                         mov     es, ax
                         mov     bx, [bp + y]
                         shl     bx, 1
                         mov     di, [bx + di]
                         add     di, draw_target.pixels
                         mov     bx, graphics_display
                         mov     ax, color_by_display[bx]
                         jmp     ax
pixel_color_mcga:
                         add     di, [bp + x]
                         mov     al, es:[di]
                         jmp     short pixel_color_end
pixel_color_ega:
                         mov     cl, 3
                         mov     ax, [bp + x]
                         mov     bx, ax
                         and     bx, 7
                         shr     ax, cl
                         add     di, ax
                         xor     ch, ch
pixel_color_1:
                         shl     ch, 1
                         mov     dx, 3ceh
                         mov     ah, cl
                         mov     al, 4
                         out     dx, ax
                         mov     al, es:[di]
                         and     al, pixel_masks[bx]
                         je      pixel_color_2
                         or      ch, 1
pixel_color_2:
                         dec     cl
                         jns     pixel_color_1
                         mov     al, ch
                         jmp     short pixel_color_end
pixel_color_tandy:
                         mov     ax, [bp + x]
                         mov     cx, ax
                         shr     ax, 1
                         add     di, ax
                         mov     al, es:[di]
                         shr     cx, 1
                         jb      pixel_color_3
                         mov     cl, 4
                         shr     al, cl
pixel_color_3:
                         and     al, 0fh
pixel_color_end:
                         xor     ah, ah
                         pop     di
                         pop     es
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     4
pixel_color              endp

; 0:8466 - Show the game's own mode on the screen.
show_visible_screen      proc    near
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         cld
                         mov     ax, ds
                         mov     own_segment, ax
                         mov     cx, draw_target.pixels
                         mov     bx, draw_target.rows
                         mov     si, graphics_display
                         mov     dx, row_bytes_by_display[si]
                         mov     ax, rows_by_display[si]
                         xor     si, si
                         jmp     ax
show_visible_screen      endp

; 0:8488 - Where each row of the screen begins. A Tandy has the first of every four rows in the first part of
; its memory, the second ones in the next part, and so on.
fill_rows                proc    near
                         mov     al, 0dh
                         jmp     short fill_rows_1
rows_mcga:
                         mov     al, 13h
fill_rows_1:
                         mov     [bx + si], cx
                         add     cx, dx
                         add     si, 2
                         cmp     si, 190h
                         jne     fill_rows_1
                         jmp     short fill_rows_2
rows_tandy:
                         mov     ax, cx
                         mov     [bx + si], ax
                         add     ax, 2000h
                         mov     [bx + si + 2], ax
                         add     ax, 2000h
                         mov     [bx + si + 4], ax
                         add     ax, 2000h
                         mov     [bx + si + 6], ax
                         add     cx, dx
                         add     si, 8
                         cmp     si, 190h
                         jne     rows_tandy
                         mov     al, 9
fill_rows_2:
                         xor     ah, ah
                         int     10h
rows_none:
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         ret
fill_rows                endp

; 0:84c9 - The usual mode for text, with 25 lines of 80 letters.
text_mode_show           proc    near
                         mov     al, 3
                         xor     ah, ah
                         int     10h
                         ret
text_mode_show           endp

; 0:84d0
video_mode_current       proc    near
                         mov     ah, 0fh
                         int     10h
                         and     al, 7fh
                         xor     ah, ah
                         ret
video_mode_current       endp

; 0:84d9
mode                     = 4
video_mode_use           proc    near
                         push    bp
                         mov     bp, sp
                         mov     al, [bp + mode]
                         xor     ah, ah
                         int     10h
                         pop     bp
                         ret     2
video_mode_use           endp

; 0:84e7 - Wait until the beam that draws the picture has reached the bottom and starts to go back to the top,
; and then until it is there.
retrace_wait             proc    near
                         push    dx
                         mov     dx, 3dah
retrace_wait_1:
                         in      al, dx
                         test    al, 8
                         je      retrace_wait_1
retrace_wait_2:
                         in      al, dx
                         test    al, 8
                         jne     retrace_wait_2
                         pop     dx
                         ret
retrace_wait             endp

_TEXT   ends
        end
