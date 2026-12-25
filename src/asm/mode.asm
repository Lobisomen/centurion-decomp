; The video modes
; original: 0:9712-97c7

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   graphics_display:word
        public  ega_registers, ega_bright_registers
ega_registers           db      0, 1, 2, 3, 4, 5, 6, 7
                        db      8, 9, 0ah, 0bh, 0ch, 0dh, 0eh, 0fh
                        db      0
ega_bright_registers    db      0, 1, 2, 3, 4, 5, 6, 7
                        db      10h, 11h, 12h, 13h, 14h, 15h, 16h, 17h
                        db      0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  palette_color_set, palette_registers_set, palette_registers_show
        public  colors_load, video_mode_mcga_keep
        extrn   retrace_wait:near

; 0:9712
number_                  = 8
color_low                = 6
color_high               = 4
palette_color_set        proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         mov     ah, 10h
                         mov     bx, [bp + number_]
                         cmp     graphics_display, 2
                         jne     palette_color_set_1
                         mov     al, 10h
                         mov     dh, [bp + color_low]
                         mov     ch, [bp + 5]
                         mov     cl, [bp + color_high]
                         jmp     short palette_color_set_2
palette_color_set_1:
                         xor     al, al
                         mov     bh, [bp + color_high]
palette_color_set_2:
                         int     10h
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     6
palette_color_set        endp

; 0:973f
registers                = 4
palette_registers_set    proc    near
                         push    bp
                         mov     bp, sp
                         push    dx
                         push    es
                         mov     ax, ds
                         mov     es, ax
                         mov     dx, [bp + registers]
                         mov     ah, 10h
                         mov     al, 2
                         int     10h
                         pop     es
                         pop     dx
                         pop     bp
                         ret     2
palette_registers_set    endp

; 0:9757
registers                = 4
local_18                 = -18
palette_registers_show   proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 12h
                         push    cx
                         push    dx
                         push    es
                         push    di
                         push    si
                         mov     ax, ds
                         mov     es, ax
                         call    retrace_wait
                         mov     si, 3deh
                         lea     di, [bp + local_18]
                         mov     cx, 11h
                         rep     movsb
                         mov     si, [bp + registers]
                         mov     di, 3deh
                         mov     cx, 11h
                         rep     movsb
                         mov     dx, [bp + registers]
                         mov     ah, 10h
                         mov     al, 2
                         int     10h
                         lea     si, [bp + local_18]
                         mov     di, 3deh
                         mov     cx, 11h
                         rep     movsb
                         pop     si
                         pop     di
                         pop     es
                         pop     dx
                         pop     cx
                         mov     sp, bp
                         pop     bp
                         ret     2
palette_registers_show   endp

; 0:979e - Set all 256 colors, from a table with three bytes for each.
colors                   = 4
colors_load              proc    near
                         push    bp
                         mov     bp, sp
                         push    bx
                         push    cx
                         push    dx
                         push    es
                         mov     ax, ds
                         mov     es, ax
                         mov     dx, [bp + colors]
                         mov     bx, 0
                         mov     cx, 100h
                         mov     ah, 10h
                         mov     al, 12h
                         int     10h
                         pop     es
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     bp
                         ret     2
colors_load              endp

; 0:97c0
video_mode_mcga_keep     proc    near
                         mov     ah, 0
                         mov     al, 93h
                         int     10h
                         ret
video_mode_mcga_keep     endp

_TEXT   ends
        end
