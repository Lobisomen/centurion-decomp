; Filled rectangles, horizontal lines, and what display there is
; original: 0:7ea0-8309

        include graphics.inc

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   draw_target:word
        extrn   clipping:word
        extrn   display_kind:word
        extrn   display_problem:word
        extrn   draw_color:word
        extrn   graphics_display:word
        extrn   tandy_two_pixels:byte
        public  fill_left_mask, fill_right_mask, fill_first_byte, fill_bytes
        public  fill_rows_left, fill_by_display, ega_backgrounds_start, kind_of_card
        public  spare_rect, tandy_pages_at, memory_kilobytes, tandy_memory
        public  tandy_more_pages
fill_left_mask          db      0
fill_right_mask         db      0
fill_first_byte         dw      0
fill_bytes              dw      0
fill_rows_left          dw      0
fill_by_display         dw      draw_horizontal_end
                        dw      draw_filled_mcga
                        dw      draw_filled_ega
                        dw      draw_filled_tandy
ega_backgrounds_start   dw      0ffffh
kind_of_card            db      81h, 82h, 84h, 81h, 0, 82h, 81h, 8
                        db      8, 81h, 85h, 2, 2
        even
spare_rect              dw      4 dup (0)
tandy_pages_at          dw      0ffffh
memory_kilobytes        dw      0ffffh
tandy_memory            db      4, 8, 10h, 20h
tandy_more_pages        db      0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  draw_filled, draw_horizontal, display_detect
        public  rect_intersect, rect_union, rect_contains
        public  tandy_pages_reserve
        extrn   large_block_free:near
        extrn   large_block_reserve:near
        extrn   largest_block:near
        extrn   video_mode_current:near

; 0:7ea0 - Fill a rectangle between two opposite corners, both included.
x1                       = 10
y1                       = 8
x2                       = 6
y2                       = 4
draw_filled              proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    es
                         push    si
                         push    di
                         mov     ax, offset draw_filled_end
                         push    ax
                         mov     di, [bp + y1]
                         mov     cx, [bp + y2]
                         mov     ax, clipping
                         or      ax, ax
                         je      draw_filled_4
                         cmp     di, cx
                         jl      draw_filled_1
                         xchg    di, cx
draw_filled_1:
                         cmp     di, draw_target.clip_top
                         jge     draw_filled_2
                         mov     di, draw_target.clip_top
draw_filled_2:
                         cmp     cx, draw_target.clip_bottom
                         jle     draw_filled_3
                         mov     cx, draw_target.clip_bottom
draw_filled_3:
                         cmp     cx, di
                         jl      draw_filled_5
draw_filled_4:
                         sub     cx, di
                         inc     cx
                         mov     fill_rows_left, cx
                         mov     si, [bp + x1]
                         mov     dx, [bp + x2]
                         or      ax, ax
                         je      draw_horizontal_5
                         jmp     short draw_horizontal_1
draw_filled_5:
                         pop     ax
draw_filled_end:
                         pop     di
                         pop     si
                         pop     es
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     8
draw_filled              endp

; 0:7ef6
x1                       = 8
y                        = 6
x2                       = 4
draw_horizontal          proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    es
                         push    si
                         push    di
                         mov     ax, offset draw_horizontal_end
                         push    ax
                         mov     di, [bp + y]
                         mov     si, [bp + x1]
                         mov     dx, [bp + x2]
                         mov     fill_rows_left, 1
                         test    clipping, 0ffffh
                         je      draw_horizontal_5
                         cmp     di, draw_target.clip_top
                         jl      draw_horizontal_6
                         cmp     di, draw_target.clip_bottom
                         jg      draw_horizontal_6
draw_horizontal_1:
                         cmp     si, dx
                         jl      draw_horizontal_2
                         xchg    si, dx
draw_horizontal_2:
                         cmp     si, draw_target.clip_left
                         jge     draw_horizontal_3
                         mov     si, draw_target.clip_left
draw_horizontal_3:
                         cmp     dx, draw_target.clip_right
                         jle     draw_horizontal_4
                         mov     dx, draw_target.clip_right
draw_horizontal_4:
                         cmp     dx, si
                         jl      draw_horizontal_6
draw_horizontal_5:
                         mov     ax, draw_target.pixels_at
                         mov     es, ax
                         shl     di, 1
                         add     di, draw_target.rows
                         mov     bx, di
                         mov     bp, graphics_display
                         mov     ax, fill_by_display[bp]
                         jmp     ax
draw_horizontal_6:
                         pop     ax
                         jmp     ax
draw_horizontal_end:
                         pop     di
                         pop     si
                         pop     es
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     6
draw_filled_ega:
                         xchg    si, bx
                         mov     cx, bx
                         sar     bx, 1
                         sar     bx, 1
                         sar     bx, 1
                         mov     fill_first_byte, bx
                         and     cl, 7
                         mov     ax, 0ffh
                         sar     ax, cl
                         mov     fill_left_mask, al
                         mov     cx, dx
                         and     cl, 7
                         mov     ax, 0ff80h
                         sar     ax, cl
                         mov     fill_right_mask, al
                         sar     dx, 1
                         sar     dx, 1
                         sar     dx, 1
                         sub     dx, bx
                         jne     draw_horizontal_7
                         mov     al, fill_left_mask
                         and     al, fill_right_mask
                         mov     fill_left_mask, al
                         mov     fill_right_mask, dl
                         inc     dx
draw_horizontal_7:
                         mov     fill_bytes, dx
                         mov     dx, 3ceh
                         mov     ax, 205h
                         out     dx, ax
                         mov     bx, draw_color
                         cmp     bh, 40h
                         jne     draw_horizontal_8
                         mov     dx, 3ceh
                         mov     ax, 1803h
                         out     dx, ax
draw_horizontal_8:
                         mov     di, [di]
                         add     di, fill_first_byte
                         add     di, draw_target.pixels
                         mov     cx, fill_bytes
                         mov     dx, 3ceh
                         mov     ah, fill_left_mask
                         mov     al, 8
                         out     dx, ax
                         mov     ax, bx
                         xchg    al, es:[di]
                         inc     di
                         dec     cx
                         je      draw_horizontal_10
                         mov     dx, 3ceh
                         mov     ah, 0ffh
                         mov     al, 8
                         out     dx, ax
                         mov     ax, bx
                         cmp     ah, 40h
                         je      draw_horizontal_9
                         rep     stosb
                         jmp     short draw_horizontal_10
draw_horizontal_9:
                         mov     ah, es:[di]
                         stosb
                         loop    draw_horizontal_9
draw_horizontal_10:
                         mov     dx, 3ceh
                         mov     ah, fill_right_mask
                         mov     al, 8
                         out     dx, ax
                         mov     ax, bx
                         xchg    al, es:[di]
                         inc     si
                         inc     si
                         mov     di, si
                         dec     fill_rows_left
                         jne     draw_horizontal_8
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
                         pop     ax
                         jmp     ax
draw_filled_mcga:
                         sub     dx, si
                         inc     dx
                         mov     ax, draw_color
                         cmp     ah, 40h
                         je      draw_horizontal_12
draw_horizontal_11:
                         mov     cx, dx
                         mov     di, [di]
                         add     di, si
                         add     di, draw_target.pixels
                         rep     stosb
                         inc     bx
                         inc     bx
                         mov     di, bx
                         dec     fill_rows_left
                         jne     draw_horizontal_11
                         pop     ax
                         jmp     ax
draw_horizontal_12:
                         mov     cx, dx
                         mov     di, [di]
                         add     di, si
                         add     di, draw_target.pixels
draw_horizontal_13:
                         xor     es:[di], al
                         inc     di
                         loop    draw_horizontal_13
                         inc     bx
                         inc     bx
                         mov     di, bx
                         dec     fill_rows_left
                         jne     draw_horizontal_12
                         pop     ax
                         jmp     ax
draw_filled_tandy:
                         inc     dx
                         sar     dx, 1
                         rcl     ch, 1
                         mov     ax, si
                         inc     ax
                         sar     ax, 1
                         rcl     ch, 1
                         sub     dx, ax
                         mov     fill_bytes, dx
                         mov     dx, bx
                         sar     si, 1
                         mov     ah, ch
                         mov     bx, draw_color
                         mov     bp, bx
                         and     bx, 0fh
                         mov     bl, tandy_two_pixels[bx]
draw_horizontal_14:
                         mov     di, [di]
                         add     di, si
                         add     di, draw_target.pixels
                         mov     cx, fill_bytes
                         test    bp, 4000h
                         jne     draw_horizontal_16
                         test    ah, 1
                         jne     draw_horizontal_15
                         mov     al, es:[di]
                         mov     bh, bl
                         and     bh, 0fh
                         and     al, 0f0h
                         or      al, bh
                         stosb
draw_horizontal_15:
                         mov     al, bl
                         rep     stosb
                         test    ah, 2
                         je      draw_horizontal_20
                         mov     al, es:[di]
                         mov     bh, bl
                         and     bh, 0f0h
                         and     al, 0fh
                         or      al, bh
                         stosb
                         jmp     short draw_horizontal_20
draw_horizontal_16:
                         test    ah, 1
                         jne     draw_horizontal_17
                         mov     bh, bl
                         and     bh, 0fh
                         xor     es:[di], bh
                         inc     di
draw_horizontal_17:
                         or      cx, cx
                         je      draw_horizontal_19
draw_horizontal_18:
                         xor     es:[di], bl
                         inc     di
                         loop    draw_horizontal_18
draw_horizontal_19:
                         test    ah, 2
                         je      draw_horizontal_20
                         mov     bh, bl
                         and     bh, 0f0h
                         xor     es:[di], bh
draw_horizontal_20:
                         inc     dx
                         inc     dx
                         mov     di, dx
                         dec     fill_rows_left
                         jne     draw_horizontal_14
                         pop     ax
                         jmp     ax
draw_horizontal          endp

; 0:8102
display_detect           proc    near
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         push    di
                         mov     ax, 1a00h
                         int     10h
                         cmp     al, 1ah
                         jne     display_detect_1
                         cmp     bl, 0ch
                         ja      display_detect_1
                         xor     bh, bh
                         mov     al, kind_of_card[bx]
                         cmp     al, 0
                         jne     display_detect_4
display_detect_1:
                         call    video_mode_current
                         and     al, 7
                         cmp     al, 7
                         mov     al, 82h
                         je      display_detect_4
                         mov     ah, 12h
                         mov     bl, 10h
                         int     10h
                         cmp     bl, 10h
                         je      display_detect_2
                         mov     ax, 40h
                         mov     es, ax
                         mov     al, es:[87h]
                         and     al, 8
                         mov     al, 86h
                         jne     display_detect_4
                         xor     bh, bh
                         inc     bx
                         clc
                         mov     cl, 3
                         rcr     bx, cl
                         dec     bx
                         mov     ega_backgrounds_start, bx
                         mov     al, 4
                         cmp     bx, 0ffffh
                         jae     display_detect_4
                         mov     al, 83h
                         jb      display_detect_4
display_detect_2:
                         mov     ax, 0f000h
                         mov     es, ax
                         mov     al, 6
                         mov     bl, es:[0c000h]
                         cmp     bl, 21h
                         je      display_detect_4
                         mov     dx, 3d4h
                         mov     al, 0fh
                         out     dx, al
                         inc     dx
                         in      al, dx
                         mov     bh, al
                         mov     al, 47h
                         out     dx, al
                         mov     cx, 100h
display_detect_3:
                         loop    display_detect_3
                         in      al, dx
                         xchg    bh, al
                         out     dx, al
                         mov     al, 84h
                         cmp     bh, 47h
                         je      display_detect_4
                         mov     al, 81h
display_detect_4:
                         xor     ah, ah
                         xor     bx, bx
                         test    al, 80h
                         jne     display_detect_5
                         mov     bx, ax
                         xor     ax, ax
display_detect_5:
                         and     ax, 7fh
                         mov     display_kind, bx
                         mov     display_problem, ax
                         pop     di
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         ret
display_detect           endp

; 0:81a8 - Work out the common part of two rectangles; false if there is none. `common` may be NULL if only
; the answer matters.
a                        = 8
b                        = 6
common                   = 4
rect_intersect           proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    si
                         push    di
                         mov     si, [bp + a]
                         or      si, si
                         je      rect_intersect_6
                         mov     di, [bp + b]
                         or      di, di
                         je      rect_intersect_6
                         mov     bx, [bp + common]
                         or      bx, bx
                         jne     rect_intersect_1
                         mov     bx, offset DGROUP:spare_rect
rect_intersect_1:
                         mov     ax, [si]
                         cmp     ax, [di]
                         jge     rect_intersect_2
                         mov     ax, [di]
rect_intersect_2:
                         mov     [bx], ax
                         mov     ax, [si + 2]
                         cmp     ax, [di + 2]
                         jge     rect_intersect_3
                         mov     ax, [di + 2]
rect_intersect_3:
                         mov     [bx + 2], ax
                         mov     ax, [si + 4]
                         cmp     ax, [di + 4]
                         jle     rect_intersect_4
                         mov     ax, [di + 4]
rect_intersect_4:
                         mov     [bx + 4], ax
                         mov     ax, [si + 6]
                         cmp     ax, [di + 6]
                         jle     rect_intersect_5
                         mov     ax, [di + 6]
rect_intersect_5:
                         mov     [bx + 6], ax
                         cmp     ax, [bx + 2]
                         jge     rect_intersect_7
rect_intersect_6:
                         xor     ax, ax
                         jmp     short rect_intersect_9
rect_intersect_7:
                         mov     ax, [bx + 4]
                         cmp     ax, [bx]
                         jge     rect_intersect_8
                         jl      rect_intersect_6
rect_intersect_8:
                         mov     ax, 0ffffh
rect_intersect_9:
                         pop     di
                         pop     si
                         pop     bx
                         pop     bp
                         ret     6
rect_intersect           endp

; 0:8216 - Smallest rectangle around two others.
a                        = 8
b                        = 6
both                     = 4
rect_union               proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    si
                         push    di
                         mov     si, [bp + a]
                         mov     di, [bp + b]
                         mov     bx, [bp + both]
                         or      bx, bx
                         je      rect_union_5
                         mov     ax, [si]
                         cmp     ax, [di]
                         jle     rect_union_1
                         mov     ax, [di]
rect_union_1:
                         mov     [bx], ax
                         mov     ax, [si + 2]
                         cmp     ax, [di + 2]
                         jle     rect_union_2
                         mov     ax, [di + 2]
rect_union_2:
                         mov     [bx + 2], ax
                         mov     ax, [si + 4]
                         cmp     ax, [di + 4]
                         jge     rect_union_3
                         mov     ax, [di + 4]
rect_union_3:
                         mov     [bx + 4], ax
                         mov     ax, [si + 6]
                         cmp     ax, [di + 6]
                         jge     rect_union_4
                         mov     ax, [di + 6]
rect_union_4:
                         mov     [bx + 6], ax
rect_union_5:
                         pop     di
                         pop     si
                         pop     bx
                         pop     bp
                         ret     6
rect_union               endp

; 0:8264 - A missing rectangle contains nothing.
x                        = 8
y                        = 6
rect                     = 4
rect_contains            proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         mov     bx, [bp + rect]
                         or      bx, bx
                         je      rect_contains_1
                         mov     ax, [bp + x]
                         cmp     ax, [bx]
                         jl      rect_contains_1
                         cmp     ax, [bx + 4]
                         jg      rect_contains_1
                         mov     ax, [bp + y]
                         cmp     ax, [bx + 2]
                         jl      rect_contains_1
                         cmp     ax, [bx + 6]
                         jg      rect_contains_1
                         mov     ax, 0ffffh
                         jmp     short rect_contains_2
rect_contains_1:
                         xor     ax, ax
rect_contains_2:
                         pop     bx
                         pop     bp
                         ret     6
rect_contains            endp

; 0:8294 - The two pages of the screen are at the end of the memory. The BIOS already keeps a part of it for
; them, and the rest comes from DOS. To get exactly that part, everything in front of it is reserved first.
; False if another program has it.
tandy_pages_reserve      proc    near
                         push    bx
                         push    cx
                         push    dx
                         int     12h
                         mov     memory_kilobytes, ax
                         cmp     ax, 280h
                         je      tandy_pages_reserve_3
                         cmp     graphics_display, 6
                         jne     tandy_pages_reserve_3
                         xor     bl, bl
                         mov     bh, 8
                         cmp     tandy_more_pages, 0
                         je      tandy_pages_reserve_1
                         add     bh, 8
tandy_pages_reserve_1:
                         push    bx
                         mov     ax, 7000h
                         mov     bx, 1
                         int     15h
                         jae     tandy_pages_reserve_2
                         xor     dx, dx
tandy_pages_reserve_2:
                         mov     bl, dh
                         and     bx, 3
                         mov     ah, tandy_memory[bx]
                         xor     al, al
                         pop     bx
                         sub     bx, ax
                         jle     tandy_pages_reserve_3
                         mov     ax, memory_kilobytes
                         mov     cl, 6
                         shl     ax, cl
                         sub     ax, bx
                         push    ax
                         call    largest_block
                         sub     ax, bx
                         dec     ax
                         push    ax
                         call    large_block_reserve
                         push    ax
                         push    bx
                         call    large_block_reserve
                         mov     bx, ax
                         call    large_block_free
                         xor     ax, ax
                         pop     cx
                         cmp     cx, bx
                         je      tandy_pages_reserve_4
                         mov     ax, 0ffffh
                         jmp     short tandy_pages_reserve_4
tandy_pages_reserve_3:
                         xor     bx, bx
                         xor     ax, ax
tandy_pages_reserve_4:
                         mov     tandy_pages_at, bx
                         pop     dx
                         pop     cx
                         pop     bx
                         ret
tandy_pages_reserve      endp

_TEXT   ends
        end
