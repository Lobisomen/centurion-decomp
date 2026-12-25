; Letters
; original: 0:8d82-8e8d

        include graphics.inc

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   graphics_display:word
        extrn   sprite_mask_color:byte
        extrn   tandy_two_pixels:byte
        public  letter_sprite, font, letter_by_display, letter_rows_left
        public  text_color
letter_sprite           dw      7 dup (0)
font                    dw      0, 0, 0                 ; letter_widths, letter_tops, letter_pixels
                        db      0, 0, 0, 0              ; letter_height, line_space, letter_space, letter_wide
letter_by_display       dw      letter_end
                        dw      letter_packed
                        dw      letter_planes
                        dw      letter_packed
letter_rows_left        db      0
text_color              dw      0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  text_draw_letter
        extrn   sprite_draw:near

; 0:8d82 - Draw a letter, from the space to character 127.
letter                   = 8
x                        = 6
y                        = 4
text_draw_letter         proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         push    di
                         mov     si, font.letter_pixels
                         mov     di, offset DGROUP:letter_sprite
                         mov     ax, ds
                         mov     es, ax
                         mov     al, [bp + letter]
                         sub     al, 20h
                         mov     [bp + letter], al
                         mov     bl, al
                         mov     cl, font.letter_wide
                         shl     al, cl
                         mov     ch, font.letter_height
                         mul     ch
                         add     si, ax
                         mov     [di + 7], ch
                         shl     ch, cl
                         xor     bh, bh
                         add     bx, font.letter_widths
                         mov     al, [bx]
                         xor     ah, ah
                         mov     [di], ax
                         or      al, al
                         je      letter_end
                         mov     dx, text_color
                         and     dh, 3fh
                         mov     [di + 9], dh
                         mov     dh, sprite_mask_color
                         and     dx, 0f0fh
                         cmp     dl, dh
                         jne     text_draw_letter_1
                         not     dh
                         and     dh, 0fh
text_draw_letter_1:
                         mov     [di + 8], dh
                         mov     bl, [bp + letter]
                         xor     bh, bh
                         add     bx, font.letter_tops
                         mov     bl, [bx]
                         xor     bh, bh
                         add     bx, [bp + y]
                         mov     [bp + y], bx
                         mov     bx, graphics_display
                         mov     bx, letter_by_display[bx]
                         jmp     bx
letter_planes:
                         inc     cl
                         mov     [di + 6], cl
                         mov     di, [di + 0ah]
                         mov     bl, ch
                         xor     bh, bh
                         or      dl, 10h
                         mov     ah, 5
text_draw_letter_2:
                         mov     cx, bx
                         shr     dl, 1
                         jae     text_draw_letter_3
                         rep     movsb
                         sub     si, bx
                         jmp     short text_draw_letter_4
text_draw_letter_3:
                         xor     al, al
                         rep     stosb
text_draw_letter_4:
                         dec     ah
                         jne     text_draw_letter_2
text_draw_letter_5:
                         mov     ax, offset DGROUP:letter_sprite
                         push    ax
                         push    word ptr [bp + x]
                         push    word ptr [bp + y]
                         call    sprite_draw
letter_end:
                         pop     di
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     6
letter_packed:
                         push    bp
                         inc     al
                         shr     al, 1
                         mov     [di + 6], al
                         xchg    al, ch
                         shr     al, cl
                         mov     letter_rows_left, al
                         mov     di, [di + 0ah]
                         xor     bh, bh
                         mov     bl, dl
                         mov     dl, tandy_two_pixels[bx]
                         mov     bl, dh
                         mov     dh, tandy_two_pixels[bx]
text_draw_letter_6:
                         mov     al, ch
                         cbw
                         mov     bp, ax
                         lodsb
                         mov     ah, al
                         or      cl, cl
                         je      text_draw_letter_7
                         lodsb
text_draw_letter_7:
                         mov     bh, dh
                         shl     ax, 1
                         jae     text_draw_letter_8
                         mov     bh, dl
text_draw_letter_8:
                         and     bh, 0f0h
                         mov     bl, dh
                         shl     ax, 1
                         jae     text_draw_letter_9
                         mov     bl, dl
text_draw_letter_9:
                         and     bl, 0fh
                         or      bl, bh
                         mov     es:[di], bl
                         inc     di
                         dec     bp
                         jne     text_draw_letter_7
                         dec     letter_rows_left
                         jne     text_draw_letter_6
                         pop     bp
                         jmp     text_draw_letter_5
text_draw_letter         endp

_TEXT   ends
        end
