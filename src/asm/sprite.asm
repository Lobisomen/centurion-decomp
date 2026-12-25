; Sprites
; original: 0:8e8e-9287

        include graphics.inc

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   draw_target:word
        extrn   graphics_display:word
        extrn   picture_palettes:byte
        public  right_masks, left_masks, sprite_by_display, sprite_mask_color
        public  sprite_mask
right_masks             db      80h, 0c0h, 0e0h, 0f0h, 0f8h, 0fch, 0feh, 0ffh
left_masks              db      0ffh, 7fh, 3fh, 1fh, 0fh, 7, 3, 1
                        db      0
sprite_by_display       dw      sprite_end
                        dw      sprite_mcga
                        dw      sprite_ega
                        dw      sprite_tandy
sprite_mask_color       db      0ffh
sprite_mask             dw      128 dup (0)
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  sprite_draw, sprite_build_mask
        extrn   rect_intersect:near

; 0:8e8e - Draw a sprite with its hotspot at (x, y). NULL draws nothing.
sprite                   = 8
x                        = 6
y                        = 4
local_8                  = -8
local_12                 = -12
local_16                 = -16
local_18                 = -18
local_20                 = -20
local_22                 = -22
local_24                 = -24
local_26                 = -26
local_28                 = -28
local_30                 = -30
local_32                 = -32
local_34                 = -34
local_36                 = -36
local_38                 = -38
local_40                 = -40
local_42                 = -42
local_44                 = -44
local_46                 = -46
local_48                 = -48
local_50                 = -50
local_52                 = -52
local_54                 = -54
local_56                 = -56
local_58                 = -58
local_60                 = -60
local_62                 = -62
sprite_draw              proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 40h
                         push    bx
                         push    cx
                         push    dx
                         push    ds
                         push    es
                         push    si
                         push    di
                         mov     bx, [bp + sprite]
                         or      bx, bx
                         jne     sprite_draw_1
                         jmp     sprite_end
sprite_draw_1:
                         cmp     word ptr [bx + 0ch], 0
                         jne     sprite_draw_2
                         mov     [bx + 0ch], ds
sprite_draw_2:
                         mov     ax, graphics_display
                         cmp     ax, 6
                         jne     sprite_draw_3
                         mov     al, [bx + 8]
                         cmp     al, sprite_mask_color
                         je      sprite_draw_3
                         call    sprite_build_mask
sprite_draw_3:
                         mov     ax, draw_target.across
                         mov     [bp + local_18], ax
                         mov     ax, draw_target.pixels_at
                         mov     es, ax
                         lea     si, [bp + local_8]
                         mov     ax, [bp + x]
                         sub     ax, [bx + 2]
                         mov     [si], ax
                         add     ax, [bx]
                         dec     ax
                         mov     [si + 4], ax
                         mov     ax, [bp + y]
                         sub     ax, [bx + 4]
                         mov     [si + 2], ax
                         xor     cx, cx
                         mov     cl, [bx + 7]
                         add     ax, cx
                         dec     ax
                         mov     [si + 6], ax
                         mov     di, offset DGROUP:draw_target
                         add     di, 0ah
                         push    di
                         push    si
                         lea     ax, [bp + local_16]
                         push    ax
                         call    rect_intersect
                         or      ax, ax
                         je      sprite_end
                         mov     cl, [bx + 6]
                         mov     [bp + local_26], cl
                         lea     di, [bp + local_16]
                         mov     ax, [di + 2]
                         sub     ax, [si + 2]
                         je      sprite_draw_4
                         mul     cl
sprite_draw_4:
                         mov     [bp + local_20], ax
                         mov     ax, [di + 6]
                         sub     ax, [di + 2]
                         inc     ax
                         mov     [bp + local_44], al
                         mov     bx, [di + 2]
                         shl     bx, 1
                         add     bx, draw_target.rows
                         mov     di, [bx]
                         add     di, draw_target.pixels
                         mov     dx, bx
                         mov     bx, graphics_display
                         mov     ax, sprite_by_display[bx]
                         jmp     ax
sprite_end:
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
sprite_ega:
                         mov     ax, [si]
                         and     al, 7
                         mov     [bp + local_40], al
                         mov     bx, [bp + sprite]
                         mov     al, [bx + 7]
                         mul     byte ptr [bx + 6]
                         mov     [bp + local_32], ax
                         shl     ax, 1
                         shl     ax, 1
                         mov     si, [bx + 0ah]
                         add     ax, si
                         mov     [bp + local_34], ax
                         mov     cl, 3
                         mov     bx, [bp + local_16]
                         mov     ax, bx
                         sar     ax, cl
                         mov     [bp + local_22], al
                         xor     ah, ah
                         add     di, ax
                         mov     dx, [bp + local_8]
                         sar     dx, cl
                         sub     ax, dx
                         dec     ax
                         add     [bp + local_20], ax
                         and     bx, 7
                         mov     al, left_masks[bx]
                         mov     [bp + local_36], al
                         mov     bx, [bp + local_12]
                         mov     ax, bx
                         sar     ax, cl
                         mov     [bp + local_24], al
                         sub     al, [bp + local_22]
                         mov     [bp + local_28], al
                         mov     dl, [bp + local_26]
                         sub     dl, al
                         dec     dl
                         mov     [bp + local_30], dl
                         and     bx, 7
                         mov     al, right_masks[bx]
                         mov     [bp + local_38], al
                         mov     dl, [bp + local_28]
                         or      dl, dl
                         jne     sprite_draw_5
                         mov     al, [bp + local_38]
                         and     al, [bp + local_36]
                         mov     [bp + local_36], al
sprite_draw_5:
                         mov     ax, [bp + local_18]
                         shr     ax, cl
                         sub     al, [bp + local_28]
                         xor     ah, ah
                         dec     ax
                         mov     [bp + local_18], ax
                         mov     ax, [bp + local_20]
                         add     [bp + local_34], ax
                         add     si, ax
                         mov     [bp + local_50], si
                         mov     [bp + local_48], di
                         mov     bx, [bp + sprite]
                         mov     ax, [bx + 0ch]
                         mov     ds, ax
                         xor     al, al
                         mov     [bp + local_42], al
sprite_draw_6:
                         mov     cl, al
                         mov     dx, 3ceh
                         mov     ah, al
                         mov     al, 4
                         out     dx, ax
                         mov     al, 1
                         shl     al, cl
                         mov     dx, 3c4h
                         mov     ah, al
                         mov     al, 2
                         out     dx, ax
                         mov     cl, [bp + local_40]
                         mov     bx, [bp + local_34]
                         mov     di, [bp + local_48]
                         mov     al, [bp + local_44]
                         mov     [bp + local_46], al
sprite_draw_7:
                         mov     ch, [bp + local_28]
                         mov     dh, [bx]
                         inc     bx
                         mov     dl, [bx]
                         shr     dx, cl
                         and     dl, [bp + local_36]
                         mov     dh, dl
                         not     dh
                         mov     ah, [si]
                         inc     si
                         mov     al, [si]
                         shr     ax, cl
                         and     dh, es:[di]
                         and     al, dl
                         or      al, dh
                         stosb
                         or      ch, ch
                         je      sprite_draw_10
                         dec     ch
                         je      sprite_draw_9
sprite_draw_8:
                         mov     dx, [bx]
                         xchg    dl, dh
                         inc     bx
                         shr     dx, cl
                         mov     dh, dl
                         not     dh
                         mov     ax, [si]
                         xchg    al, ah
                         inc     si
                         shr     ax, cl
                         and     dh, es:[di]
                         and     al, dl
                         or      al, dh
                         stosb
                         dec     ch
                         jne     sprite_draw_8
sprite_draw_9:
                         mov     dx, [bx]
                         xchg    dl, dh
                         inc     bx
                         shr     dx, cl
                         and     dl, [bp + local_38]
                         mov     dh, dl
                         not     dh
                         mov     ax, [si]
                         xchg    al, ah
                         inc     si
                         shr     ax, cl
                         and     dh, es:[di]
                         and     al, dl
                         or      al, dh
                         stosb
sprite_draw_10:
                         mov     al, [bp + local_30]
                         cbw
                         add     si, ax
                         add     bx, ax
                         add     di, [bp + local_18]
                         dec     byte ptr [bp + local_46]
                         jne     sprite_draw_7
                         mov     si, [bp + local_50]
                         add     si, [bp + local_32]
                         mov     [bp + local_50], si
                         inc     byte ptr [bp + local_42]
                         mov     al, [bp + local_42]
                         cmp     al, 4
                         je      sprite_draw_11
                         jmp     sprite_draw_6
sprite_draw_11:
                         mov     dx, 3c4h
                         mov     ah, 0fh
                         mov     al, 2
                         out     dx, ax
                         jmp     sprite_end
sprite_mcga:
                         mov     al, 0ffh
                         mov     dx, [bp + local_16]
                         sub     dx, [si]
                         shr     dx, 1
                         jae     sprite_draw_12
                         xor     al, al
sprite_draw_12:
                         mov     [bp + local_54], al
                         mov     ax, [si + 4]
                         sub     ax, [si]
                         shr     ax, 1
                         mov     bx, [bp + local_12]
                         sub     bx, [si]
                         shr     bx, 1
                         sub     ax, bx
                         add     ax, dx
                         mov     [bp + local_56], ax
                         mov     bx, [bp + sprite]
                         mov     si, [bx + 0ah]
                         add     si, [bp + local_20]
                         add     si, dx
                         mov     ch, [bx + 8]
                         mov     cl, 4
                         mov     al, [bx + 9]
                         xor     ah, ah
                         shl     ax, cl
                         add     ax, offset DGROUP:picture_palettes
                         mov     [bp + local_58], ax
                         mov     ax, [bx + 0ch]
                         mov     ds, ax
                         add     di, [bp + local_16]
                         mov     bx, [bp + local_12]
                         sub     bx, [bp + local_16]
                         inc     bx
                         mov     [bp + local_60], bx
                         mov     ax, [bp + local_18]
                         sub     ax, bx
                         mov     [bp + local_52], ax
sprite_draw_13:
                         mov     dx, [bp + local_60]
                         test    byte ptr [bp + local_54], 0ffh
                         jne     sprite_draw_14
                         lodsb
                         jmp     short sprite_draw_16
sprite_draw_14:
                         lodsb
                         mov     ah, al
                         shr     al, cl
                         cmp     al, ch
                         je      sprite_draw_15
                         mov     bx, [bp + local_58]
                         add     bl, al
                         adc     bh, 0
                         mov     al, ss:[bx]
                         mov     es:[di], al
sprite_draw_15:
                         inc     di
                         dec     dx
                         je      sprite_draw_18
                         mov     al, ah
sprite_draw_16:
                         and     al, 0fh
                         cmp     al, ch
                         je      sprite_draw_17
                         mov     bx, [bp + local_58]
                         add     bl, al
                         adc     bh, 0
                         mov     al, ss:[bx]
                         mov     es:[di], al
sprite_draw_17:
                         inc     di
                         dec     dx
                         jne     sprite_draw_14
sprite_draw_18:
                         add     di, [bp + local_52]
                         add     si, [bp + local_56]
                         dec     byte ptr [bp + local_44]
                         jne     sprite_draw_13
                         jmp     sprite_end
sprite_tandy:
                         mov     [bp + local_62], dx
                         xor     cl, cl
                         test    word ptr [si], 1
                         je      sprite_draw_19
                         mov     cl, 4
sprite_draw_19:
                         mov     [bp + local_40], cl
                         mov     dx, [bp + local_16]
                         sar     dx, 1
                         mov     [bp + local_22], dl
                         mov     bx, [si]
                         sar     bx, 1
                         sub     dx, bx
                         mov     si, dx
                         mov     cx, [bp + local_12]
                         sar     cx, 1
                         mov     [bp + local_24], cl
                         sub     cl, [bp + local_22]
                         mov     [bp + local_28], cl
                         mov     bx, 0ffffh
                         test    word ptr [bp + local_16], 1
                         je      sprite_draw_20
                         mov     bl, 0fh
sprite_draw_20:
                         mov     [bp + local_36], bl
                         test    word ptr [bp + local_12], 1
                         jne     sprite_draw_21
                         mov     bh, 0f0h
sprite_draw_21:
                         mov     [bp + local_38], bh
                         mov     al, [bp + local_26]
                         sub     al, cl
                         xor     ah, ah
                         mov     [bp + local_56], ax
                         or      cl, cl
                         jne     sprite_draw_22
                         and     bl, bh
                         mov     [bp + local_36], bl
sprite_draw_22:
                         mov     bx, [bp + sprite]
                         add     si, [bx + 0ah]
                         add     si, [bp + local_20]
                         mov     ax, [bx + 0ch]
                         mov     ds, ax
                         mov     cl, [bp + local_40]
sprite_draw_23:
                         mov     bx, [bp + local_62]
                         mov     di, ss:[bx]
                         add     bx, 2
                         mov     [bp + local_62], bx
                         mov     bl, [bp + local_22]
                         xor     bh, bh
                         add     di, bx
                         mov     ch, [bp + local_28]
                         mov     ax, [si - 1]
                         ror     ax, cl
                         mov     bl, ah
                         mov     dh, [bp + local_36]
                         and     dh, byte ptr ss:sprite_mask[bx]
                         mov     dl, dh
                         not     dl
                         and     dl, es:[di]
                         and     ah, dh
                         or      ah, dl
                         mov     es:[di], ah
                         inc     di
                         or      ch, ch
                         je      sprite_draw_27
                         dec     ch
                         je      sprite_draw_26
sprite_draw_24:
                         mov     ax, [si]
                         ror     ax, cl
                         inc     si
                         mov     bl, ah
                         mov     dh, byte ptr ss:sprite_mask[bx]
                         or      dh, dh
                         je      sprite_draw_25
                         mov     dl, dh
                         not     dl
                         and     dl, es:[di]
                         and     ah, dh
                         or      ah, dl
                         mov     es:[di], ah
sprite_draw_25:
                         inc     di
                         dec     ch
                         jne     sprite_draw_24
sprite_draw_26:
                         mov     ax, [si]
                         ror     ax, cl
                         mov     bl, ah
                         mov     dh, [bp + local_38]
                         and     dh, byte ptr ss:sprite_mask[bx]
                         mov     dl, dh
                         not     dl
                         and     dl, es:[di]
                         and     ah, dh
                         or      ah, dl
                         mov     es:[di], ah
                         inc     di
                         inc     si
sprite_draw_27:
                         add     si, [bp + local_56]
                         dec     byte ptr [bp + local_44]
                         je      sprite_draw_28
                         jmp     sprite_draw_23
sprite_draw_28:
                         jmp     sprite_end
sprite_draw              endp

; 0:924a - transparent: 0 to 15.
sprite_build_mask        proc    near
                         push    bx
                         mov     bx, ds
                         mov     es, bx
                         mov     di, offset DGROUP:sprite_mask
                         mov     sprite_mask_color, al
                         mov     bl, al
                         mov     ax, 0ffffh
                         mov     cx, 80h
                         rep     stosw
                         xor     bh, bh
                         mov     ah, bl
                         sub     di, 100h
                         mov     al, 0f0h
                         mov     cx, 10h
sprite_build_mask_1:
                         mov     [bx + di], al
                         add     bx, 10h
                         loop    sprite_build_mask_1
                         xor     bh, bh
                         mov     bl, ah
                         mov     cl, 4
                         shl     bx, cl
                         mov     al, 0fh
                         mov     cx, 10h
sprite_build_mask_2:
                         and     [bx + di], al
                         inc     bx
                         loop    sprite_build_mask_2
                         pop     bx
                         ret
sprite_build_mask        endp

_TEXT   ends
        end
