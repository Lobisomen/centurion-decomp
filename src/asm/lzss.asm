; Unpacking of the game's files (LZSS)
; original: 0:01dc-0302

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   file_buffer:byte
        comm    near unpacked_window:byte:4096
        public  unpacked_to, packed_place, packed_in_buffer, packed_file
        public  packed_left
unpacked_to             dw      0, 0
packed_place            dw      0
packed_in_buffer        dw      0
packed_file             dw      0
packed_left             dw      0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  lzss_unpack, packed_next, packed_read
        public  unpacked_add

; 0:01dc - Every group of 8 things starts with a byte that has a bit for each of them, the lowest one first: 1
; = plain byte, 0 = reference. A reference has 12 bits for the place in the window and 4 for the length.
file                     = 10
to                       = 8
to_segment               = 6
packed_size              = 4
lzss_unpack              proc    near
                         push    bp
                         mov     bp, sp
                         push    es
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         push    di
                         mov     ax, [bp + to]
                         mov     unpacked_to + 2, ax
                         mov     ax, [bp + to_segment]
                         mov     unpacked_to, ax
                         mov     bx, [bp + file]
                         mov     packed_file, bx
                         mov     ax, [bp + packed_size]
                         mov     packed_left, ax
                         call    packed_read
                         dec     packed_place
                         mov     ax, ds
                         mov     es, ax
                         mov     di, offset DGROUP:unpacked_window
                         mov     cx, 7f7h
                         mov     ax, 2020h
                         rep     stosw
                         mov     si, 0feeh
                         xor     dx, dx
lzss_unpack_1:
                         shr     dx, 1
                         test    dx, 100h
                         jne     lzss_unpack_2
                         call    packed_next
                         jb      lzss_unpack_4
                         or      ax, 0ff00h
                         mov     dx, ax
lzss_unpack_2:
                         test    dx, 1
                         je      lzss_unpack_3
                         call    packed_next
                         jb      lzss_unpack_4
                         call    unpacked_add
                         mov     byte ptr unpacked_window[si], al
                         inc     si
                         and     si, 0fffh
                         jmp     lzss_unpack_1
lzss_unpack_3:
                         call    packed_next
                         jb      lzss_unpack_4
                         mov     di, ax
                         call    packed_next
lzss_unpack_4:
                         jb      lzss_unpack_6
                         mov     cx, ax
                         and     ax, 0f0h
                         shl     ax, 1
                         shl     ax, 1
                         shl     ax, 1
                         shl     ax, 1
                         or      di, ax
                         and     cx, 0fh
                         add     cx, 3
lzss_unpack_5:
                         mov     bx, di
                         and     bx, 0fffh
                         mov     al, byte ptr unpacked_window[bx]
                         mov     byte ptr unpacked_window[si], al
                         inc     si
                         and     si, 0fffh
                         call    unpacked_add
                         inc     di
                         loop    lzss_unpack_5
                         jmp     lzss_unpack_1
lzss_unpack_6:
                         pop     di
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     es
                         pop     bp
                         ret     8
lzss_unpack              endp

; 0:028a - The next byte, or PACKED_END.
packed_next              proc    near
                         push    si
                         inc     packed_place
                         mov     si, packed_place
                         cmp     si, packed_in_buffer
                         jae     packed_read_1
                         mov     al, file_buffer[si]
                         xor     ah, ah
                         clc
                         pop     si
                         ret
packed_next              endp

; 0:02a2 - Read the next part of the file. False at its end.
packed_read              proc    near
                         push    si
packed_read_1:
                         push    bx
                         push    cx
                         push    dx
                         mov     ax, 400h
                         cmp     packed_left, ax
                         jae     packed_read_2
                         mov     ax, packed_left
packed_read_2:
                         sub     packed_left, ax
                         mov     cx, ax
                         or      ax, ax
                         je      packed_read_3
                         mov     bx, packed_file
                         mov     dx, offset DGROUP:file_buffer
                         mov     ah, 3fh
                         int     21h
                         jb      packed_read_5
                         or      ax, ax
                         jne     packed_read_4
packed_read_3:
                         mov     ax, 0ffffh
                         stc
                         jb      packed_read_5
packed_read_4:
                         mov     packed_in_buffer, ax
                         mov     packed_place, 0
                         mov     al, file_buffer
                         clc
                         xor     ah, ah
packed_read_5:
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     si
                         ret
packed_read              endp

; 0:02e7
unpacked_add             proc    near
                         push    es
                         push    si
                         les     si, dword ptr unpacked_to
                         mov     es:[si], al
                         add     si, 1
                         jae     unpacked_add_1
                         add     unpacked_to + 2, 1000h
unpacked_add_1:
                         mov     unpacked_to, si
                         pop     si
                         pop     es
                         ret
unpacked_add             endp

_TEXT   ends
        end
