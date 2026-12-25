; Pictures and surfaces
; original: 0:84f8-89c8

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   graphics_display:word
        extrn   picture_palettes:byte
        public  grab_by_display, put_by_display
grab_by_display         dw      grab_end
                        dw      grab_mcga
                        dw      grab_ega
                        dw      grab_tandy
put_by_display          dw      put_end
                        dw      put_mcga
                        dw      put_ega
                        dw      put_tandy
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  picture_to_planes, sprite_remap_colors, largest_block
        public  large_block_reserve, large_block_resize, large_block_free
        public  picture_free, surface_grab, surface_draw
        public  picture_expand, picture_planes_copy

; 0:84f8 - Convert a picture from two pixels per byte to the four bit planes of an EGA card, stored one after
; the other. A fifth plane has ones where the picture is not transparent. Works on 8 pixels at a time. If the
; rows of the source are not a multiple of 4 bytes, up to 3 bytes too many are read; they end up to the right
; of the picture.
picture                  = 8
from_segment             = 6
from                     = 4
local_2                  = -2
local_4                  = -4
local_6                  = -6
local_8                  = -8
local_10                 = -10
local_12                 = -12
local_14                 = -14
local_16                 = -16
local_18                 = -18
local_20                 = -20
picture_to_planes        proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 14h
                         push    bx
                         push    cx
                         push    si
                         push    di
                         push    ds
                         mov     bx, [bp + picture]
                         mov     word ptr [bp + local_12], 0
                         mov     al, [bx + 8]
                         mov     [bp + local_16], al
                         mov     al, [bx + 6]
                         sub     ah, ah
                         mov     [bp + local_6], ax
                         mov     ax, [bx]
                         add     ax, 7
                         mov     cl, 3
                         shr     ax, cl
                         mov     [bx + 6], al
                         mov     al, [bx + 7]
                         mov     [bp + local_18], al
                         mul     byte ptr [bx + 6]
                         mov     [bp + local_2], ax
                         mov     ax, [bx + 0ah]
                         mov     [bp + local_14], ax
                         mov     ax, [bx + 0ch]
                         mov     es, ax
                         mov     ax, [bp + from_segment]
                         mov     ds, ax
                         mov     byte ptr [bp + local_20], 0
picture_to_planes_1:
                         mov     ax, [bp + from]
                         mov     [bp + local_8], ax
                         mov     ax, [bp + local_12]
                         shr     ax, 1
                         shr     ax, 1
                         add     ax, [bp + local_14]
                         mov     [bp + local_10], ax
                         mov     word ptr [bp + local_4], 0
picture_to_planes_2:
                         mov     si, [bp + local_8]
                         mov     di, [bp + local_10]
                         mov     cx, 4
picture_to_planes_3:
                         lodsb
                         shl     al, 1
                         rcl     dh, 1
                         shl     al, 1
                         rcl     dl, 1
                         shl     al, 1
                         rcl     bh, 1
                         shl     al, 1
                         rcl     bl, 1
                         shl     al, 1
                         rcl     dh, 1
                         shl     al, 1
                         rcl     dl, 1
                         shl     al, 1
                         rcl     bh, 1
                         shl     al, 1
                         rcl     bl, 1
                         loop    picture_to_planes_3
                         mov     cx, bx
                         mov     al, [bp + local_16]
                         mov     es:[di], cl
                         shr     al, 1
                         jae     picture_to_planes_4
                         not     cl
picture_to_planes_4:
                         mov     ah, cl
                         mov     bx, [bp + local_2]
                         mov     es:[bx + di], ch
                         shr     al, 1
                         jae     picture_to_planes_5
                         not     ch
picture_to_planes_5:
                         or      ah, ch
                         mov     cx, bx
                         add     bx, cx
                         mov     es:[bx + di], dl
                         shr     al, 1
                         jae     picture_to_planes_6
                         not     dl
picture_to_planes_6:
                         or      ah, dl
                         add     bx, cx
                         mov     es:[bx + di], dh
                         shr     al, 1
                         jae     picture_to_planes_7
                         not     dh
picture_to_planes_7:
                         or      ah, dh
                         add     bx, cx
                         mov     es:[bx + di], ah
                         mov     ax, 4
                         add     [bp + local_8], ax
                         add     [bp + local_12], ax
                         inc     word ptr [bp + local_10]
                         add     [bp + local_4], ax
                         mov     ax, [bp + local_6]
                         cmp     [bp + local_4], ax
                         jae     picture_to_planes_8
                         jmp     picture_to_planes_2
picture_to_planes_8:
                         add     [bp + from], ax
                         inc     byte ptr [bp + local_20]
                         mov     al, [bp + local_18]
                         cmp     al, [bp + local_20]
                         jbe     picture_to_planes_9
                         jmp     picture_to_planes_1
picture_to_planes_9:
                         pop     ds
                         pop     di
                         pop     si
                         pop     cx
                         pop     bx
                         mov     sp, bp
                         pop     bp
                         ret     6
picture_to_planes        endp

; 0:85fe - Exchange the 16 colors of a sprite, for example to change a uniform.
colors                   = 6
sprite                   = 4
sprite_remap_colors      proc    near
                         push    bp
                         mov     bp, sp
                         push    ds
                         push    si
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         mov     bx, [bp + sprite]
                         mov     al, [bx + 7]
                         mov     cl, [bx + 6]
                         mul     cl
                         mov     dx, ax
                         mov     al, [bx + 8]
                         and     ax, 0fh
                         add     ax, [bp + colors]
                         mov     di, ax
                         mov     al, [di]
                         mov     [bx + 8], al
                         les     di, [bx + 0ah]
                         lds     si, [bx + 0ah]
                         mov     cl, 4
                         xor     bh, bh
                         push    bp
                         mov     ax, [bp + colors]
                         mov     bp, ax
sprite_remap_colors_1:
                         xchg    di, bp
                         lodsb
                         mov     bl, al
                         and     bl, 0f0h
                         shr     bl, cl
                         mov     ah, ss:[bx + di]
                         mov     bl, al
                         and     bl, 0fh
                         shl     ah, cl
                         or      ah, ss:[bx + di]
                         xchg    di, bp
                         mov     al, ah
                         stosb
                         dec     dx
                         jne     sprite_remap_colors_1
                         pop     bp
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     si
                         pop     ds
                         pop     bp
                         ret     4
sprite_remap_colors      endp

; 0:865e - The size of the largest free block, in units of 16 bytes.
largest_block            proc    near
                         push    bx
                         mov     ah, 48h
                         mov     bx, 0ffffh
                         int     21h
                         mov     ax, bx
                         pop     bx
                         ret
largest_block            endp

; 0:866a
paragraphs               = 4
large_block_reserve      proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    di
                         push    es
                         mov     ah, 48h
                         mov     bx, [bp + paragraphs]
                         int     21h
                         jb      large_block_reserve_1
                         mov     es, ax
                         mov     cx, [bp + paragraphs]
                         shl     cx, 1
                         shl     cx, 1
                         shl     cx, 1
                         xor     ax, ax
                         mov     di, ax
                         rep     stosw
                         mov     ax, es
                         pop     es
                         pop     di
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     2
large_block_reserve_1:
                         mov     ah, 0ffh
                         pop     es
                         pop     di
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     2
large_block_reserve      endp

; 0:869f
paragraphs               = 6
block                    = 4
large_block_resize       proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    es
                         mov     ah, 4ah
                         mov     bx, [bp + paragraphs]
                         mov     es, [bp + block]
                         int     21h
                         jae     large_block_resize_1
                         mov     ah, 0ffh
large_block_resize_1:
                         pop     es
                         pop     bx
                         pop     bp
                         ret     4
large_block_resize       endp

; 0:86b8
block                    = 4
large_block_free         proc    near
                         push    bp
                         mov     bp, sp
                         push    es
                         mov     ah, 49h
                         mov     es, [bp + block]
                         int     21h
                         jae     large_block_free_1
                         mov     ah, 0ffh
large_block_free_1:
                         pop     es
                         pop     bp
                         ret     2
large_block_free         endp

; 0:86cc - Free the pixels of a picture.
sprite                   = 4
picture_free             proc    near
                         push    bp
                         mov     bp, sp
                         mov     bx, [bp + sprite]
                         push    word ptr [bx + 0ch]
                         call    large_block_free
                         mov     sp, bp
                         pop     bp
                         ret     2
picture_free             endp

; 0:86de
from                     = 8
position                 = 6
surface                  = 4
local_2                  = -2
local_4                  = -4
surface_grab             proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 0ah
                         push    ds
                         push    es
                         push    si
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         mov     bx, [bp + position]
                         mov     cx, [bx + 2]
                         mov     ax, [bx]
                         mov     [bp + local_4], ax
                         mov     bx, [bp + from]
                         mov     ax, [bx + 6]
                         mov     [bp + local_2], ax
                         mov     si, [bx + 2]
                         mov     bx, [bx]
                         add     bx, cx
                         add     bx, cx
                         add     si, [bx]
                         mov     dx, bx
                         mov     bx, [bp + surface]
                         mov     ax, [bx + 2]
                         mov     es, ax
                         mov     di, [bx]
                         mov     bx, graphics_display
                         mov     ax, grab_by_display[bx]
                         jmp     ax
grab_ega:
                         mov     bx, [bp + from]
                         mov     cx, [bx + 4]
                         mov     ds, cx
                         mov     dx, 3ceh
                         mov     ax, 105h
                         out     dx, ax
                         mov     cl, 3
                         mov     dx, [bp + local_4]
                         sar     dx, cl
                         add     si, dx
                         mov     bx, [bp + surface]
                         mov     ax, ss:[bx + 4]
                         mov     dx, [bp + local_2]
                         sar     dx, cl
                         sub     dx, ax
                         mov     bx, ss:[bx + 6]
surface_grab_1:
                         mov     cx, ax
                         rep     movsb
                         add     si, dx
                         dec     bx
                         jne     surface_grab_1
                         mov     dx, 3ceh
                         mov     ax, 5
                         out     dx, ax
                         jmp     short grab_end
grab_mcga:
                         mov     bx, [bp + from]
                         mov     cx, [bx + 4]
                         mov     ds, cx
                         add     si, [bp + local_4]
                         mov     bx, [bp + surface]
                         mov     ax, ss:[bx + 4]
                         mov     dx, [bp + local_2]
                         sub     dx, ax
                         mov     bx, ss:[bx + 6]
surface_grab_2:
                         mov     cx, ax
                         rep     movsb
                         add     si, dx
                         dec     bx
                         jne     surface_grab_2
grab_end:
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     si
                         pop     es
                         pop     ds
                         mov     sp, bp
                         pop     bp
                         ret     6
grab_tandy:
                         mov     bx, [bp + from]
                         mov     ax, [bx + 4]
                         mov     ds, ax
                         mov     bx, [bp + surface]
                         mov     ax, ss:[bx + 4]
                         mov     cx, ss:[bx + 6]
                         mov     bx, dx
                         mov     dx, [bp + local_4]
                         sar     dx, 1
                         push    bp
                         mov     bp, cx
surface_grab_3:
                         mov     si, ss:[bx]
                         add     si, dx
                         mov     cx, ax
                         rep     movsb
                         add     bx, 2
                         dec     bp
                         jne     surface_grab_3
                         pop     bp
                         jmp     grab_end
surface_grab             endp

; 0:87bc - Draw a surface. The original does not check the left and upper edge.
to                       = 8
position                 = 6
surface                  = 4
local_2                  = -2
local_4                  = -4
local_6                  = -6
local_8                  = -8
surface_draw             proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 8
                         push    ds
                         push    si
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         mov     bx, [bp + position]
                         mov     cx, [bx + 2]
                         mov     ax, [bx]
                         mov     [bp + local_8], ax
                         mov     bx, [bp + to]
                         mov     ax, [bx + 4]
                         mov     es, ax
                         mov     di, [bx + 2]
                         mov     ax, [bx + 6]
                         mov     [bp + local_4], ax
                         mov     si, [bx + 8]
                         sub     si, cx
                         mov     bx, [bx]
                         add     bx, cx
                         add     bx, cx
                         mov     dx, bx
                         add     di, [bx]
                         mov     bx, graphics_display
                         mov     ax, put_by_display[bx]
                         mov     bx, [bp + surface]
                         mov     cx, [bx + 4]
                         add     cx, [bp + local_8]
                         sub     cx, [bp + local_4]
                         jge     surface_draw_1
                         xor     cx, cx
surface_draw_1:
                         mov     [bp + local_2], cx
                         mov     cx, [bx + 6]
                         cmp     si, cx
                         jge     surface_draw_2
                         mov     cx, si
surface_draw_2:
                         or      cx, cx
                         jle     put_end
                         mov     [bp + local_6], cx
                         mov     si, [bx]
                         mov     cx, [bx + 2]
                         mov     ds, cx
                         jmp     ax
put_ega:
                         mov     dx, 3ceh
                         mov     ax, 105h
                         out     dx, ax
                         mov     cl, 3
                         mov     dx, [bp + local_8]
                         sar     dx, cl
                         add     di, dx
                         mov     ax, [bp + local_2]
                         add     ax, 7
                         sar     ax, cl
                         mov     [bp + local_2], ax
                         mov     byte ptr cs:put_ega_skip + 2, al
                         mov     ax, ss:[bx + 4]
                         sub     ax, [bp + local_2]
                         mov     dx, [bp + local_4]
                         sar     dx, cl
                         sub     dx, ax
                         mov     bx, [bp + local_6]
surface_draw_3:
                         mov     cx, ax
                         rep     movsb
put_ega_skip:
                         add     si, 0
                         add     di, dx
                         dec     bx
                         jne     surface_draw_3
                         mov     dx, 3ceh
                         mov     ax, 5
                         out     dx, ax
                         jmp     short put_end
put_mcga:
                         add     di, [bp + local_8]
                         mov     ax, [bp + local_2]
                         mov     byte ptr cs:put_mcga_skip + 2, al
                         mov     ax, ss:[bx + 4]
                         sub     ax, [bp + local_2]
                         mov     dx, [bp + local_4]
                         sub     dx, ax
                         mov     bx, [bp + local_6]
surface_draw_4:
                         mov     cx, ax
                         rep     movsb
put_mcga_skip:
                         add     si, 0
                         add     di, dx
                         dec     bx
                         jne     surface_draw_4
put_end:
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     si
                         pop     ds
                         mov     sp, bp
                         pop     bp
                         ret     6
put_tandy:
                         mov     ax, [bp + local_2]
                         inc     ax
                         sar     ax, 1
                         mov     [bp + local_2], ax
                         mov     byte ptr cs:put_tandy_skip + 2, al
                         mov     ax, ss:[bx + 4]
                         sub     ax, [bp + local_2]
                         mov     cx, [bp + local_6]
                         mov     bx, dx
                         mov     dx, [bp + local_8]
                         sar     dx, 1
                         push    bp
                         mov     bp, cx
surface_draw_5:
                         mov     di, ss:[bx]
                         add     di, dx
                         mov     cx, ax
                         rep     movsb
put_tandy_skip:
                         add     si, 0
                         add     bx, 2
                         dec     bp
                         jne     surface_draw_5
                         pop     bp
                         jmp     put_end
surface_draw             endp

; 0:88d3 - Turn a two-pixels-per-byte picture into one byte per pixel, in screen colors. The game loads the
; packed picture into the second half of the same memory block, one byte too early. The output catches up with
; the input at the very end, so the last pixel is made from a byte that has just been overwritten. Reading
; each byte twice keeps that wrong pixel, as in the original.
from                     = 6
to                       = 4
local_17                 = -17
picture_expand           proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 11h
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         push    di
                         push    es
                         push    ds
                         mov     si, [bp + to]
                         or      si, si
                         je      picture_expand_4
                         mov     ax, [si + 2]
                         mov     es, ax
                         mov     ax, [si]
                         mov     di, ax
                         mov     bx, [bp + from]
                         or      bx, bx
                         je      picture_expand_4
                         mov     al, [bx + 6]
                         sub     ah, ah
                         shl     ax, 1
                         mov     [si + 4], ax
                         mov     dl, [bx + 6]
                         mov     dh, [bx + 7]
                         mov     cl, 4
                         mov     al, [bx + 9]
                         xor     ah, ah
                         shl     ax, cl
                         add     ax, offset DGROUP:picture_palettes
                         mov     si, ax
                         mov     cx, 10h
                         lea     bx, [bp + local_17]
picture_expand_1:
                         lodsb
                         mov     [bx], al
                         inc     bx
                         loop    picture_expand_1
                         mov     bx, [bp + from]
                         mov     ax, [bx + 0ch]
                         mov     bx, [bx + 0ah]
                         mov     ds, ax
                         xor     ah, ah
                         mov     cl, 4
picture_expand_2:
                         mov     ch, dl
picture_expand_3:
                         mov     al, [bx]
                         shr     ax, cl
                         mov     si, ax
                         mov     al, [bp + si + local_17]
                         stosb
                         mov     al, [bx]
                         inc     bx
                         and     ax, 0fh
                         mov     si, ax
                         mov     al, [bp + si + local_17]
                         stosb
                         dec     ch
                         jne     picture_expand_3
                         dec     dh
                         jne     picture_expand_2
picture_expand_4:
                         pop     ds
                         pop     es
                         pop     di
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         mov     sp, bp
                         pop     bp
                         ret     4
picture_expand           endp

; 0:895d - Copy a picture that has been converted to the memory of an EGA card.
from                     = 6
to                       = 4
local_2                  = -2
local_4                  = -4
picture_planes_copy      proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 4
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         push    di
                         push    es
                         push    ds
                         mov     si, [bp + to]
                         or      si, si
                         je      picture_planes_copy_2
                         mov     ax, [si + 2]
                         mov     es, ax
                         mov     di, [si]
                         mov     [bp + local_2], di
                         mov     bx, [bp + from]
                         or      bx, bx
                         je      picture_planes_copy_2
                         mov     al, [bx + 6]
                         sub     ah, ah
                         mov     [si + 4], ax
                         mov     cl, [bx + 7]
                         mov     si, [bx + 0ah]
                         mul     cl
                         mov     [bp + local_4], ax
                         mov     ax, [bx + 0ch]
                         mov     ds, ax
                         mov     bl, 1
picture_planes_copy_1:
                         mov     dx, 3c4h
                         mov     ah, bl
                         mov     al, 2
                         out     dx, ax
                         mov     cx, [bp + local_4]
                         mov     di, [bp + local_2]
                         rep     movsb
                         shl     bl, 1
                         test    bl, 10h
                         je      picture_planes_copy_1
                         mov     dx, 3c4h
                         mov     ah, 0fh
                         mov     al, 2
                         out     dx, ax
picture_planes_copy_2:
                         pop     ds
                         pop     es
                         pop     di
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         mov     sp, bp
                         pop     bp
                         ret     4
picture_planes_copy      endp

_TEXT   ends
        end
