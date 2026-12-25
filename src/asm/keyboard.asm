; The keyboard
; original: 0:03aa-0493

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   display_kind:word
        extrn   sound_on:byte
        public  bios_keyboard_handler, arrows_held, arrow_last, shift_keys
        public  arrow_repeats, arrow_bits
bios_keyboard_handler   dw      0, 0
arrows_held             db      0
arrow_last              db      0
shift_keys              db      0
arrow_repeats           db      0
arrow_bits              db      0ah, 8, 9, 4, 2, 80h, 1, 1
                        db      6, 4, 5
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  key_poll, keyboard_install, keyboard_restore
        public  keyboard_interrupt

; 0:03aa - Character of the next key that was pressed, or 0 if there is none. Special keys and Ctrl+S are
; skipped.
key_poll                 proc    near
                         mov     ah, 1
                         int     16h
                         jne     key_poll_1
                         xor     al, al
                         jmp     short key_poll_5
key_poll_1:
                         xor     ah, ah
                         int     16h
                         cmp     ah, 52h
                         jne     key_poll_2
                         mov     al, 10h
key_poll_2:
                         cmp     ah, 9bh
                         jne     key_poll_3
                         mov     al, 10h
key_poll_3:
                         cmp     al, 13h
                         jne     key_poll_4
                         xor     al, al
key_poll_4:
                         or      al, al
                         je      key_poll
key_poll_5:
                         xor     ah, ah
                         ret
key_poll                 endp

; 0:03d3
keyboard_install         proc    near
                         push    bx
                         push    ds
                         push    dx
                         mov     ax, 3509h
                         int     21h
                         mov     bios_keyboard_handler, bx
                         mov     bios_keyboard_handler + 2, es
                         push    cs
                         pop     ds
                         mov     dx, offset keyboard_interrupt + 1
                         mov     ax, 2509h
                         int     21h
                         pop     dx
                         pop     ds
                         pop     bx
                         ret
keyboard_install         endp

; 0:03f1
keyboard_restore         proc    near
                         push    ds
                         push    dx
                         lds     dx, dword ptr bios_keyboard_handler
                         mov     ax, 2509h
                         int     21h
                         pop     dx
                         pop     ds
                         ret
keyboard_restore         endp

; 0:03ff - Runs whenever a key is pressed or let go. Ctrl+S turns the sound on and off. The BIOS gets the key
; as well.
keyboard_interrupt       proc    near
                         clc
                         sti
                         push    ax
                         push    bx
                         push    ds
                         mov     bx, 40h
                         mov     ds, bx
                         mov     al, ds:[17h]
                         mov     bx, DGROUP
                         mov     ds, bx
                         mov     shift_keys, al
                         in      al, 60h
                         mov     ah, al
                         cmp     al, 1fh
                         jne     keyboard_interrupt_1
                         mov     bl, shift_keys
                         and     bl, 4
                         cmp     bl, 4
                         jne     keyboard_interrupt_1
                         xor     sound_on, 0ffh
                         jmp     short keyboard_interrupt_6
keyboard_interrupt_1:
                         and     al, 7fh
                         cmp     display_kind, 6
                         je      keyboard_interrupt_2
                         cmp     al, 4eh
                         je      keyboard_interrupt_6
                         cmp     al, 4ah
                         je      keyboard_interrupt_6
                         jne     keyboard_interrupt_4
keyboard_interrupt_2:
                         cmp     al, 29h
                         jne     keyboard_interrupt_3
                         mov     al, 48h
keyboard_interrupt_3:
                         cmp     al, 2bh
                         jne     keyboard_interrupt_4
                         mov     al, 4bh
keyboard_interrupt_4:
                         cmp     al, 47h
                         jb      keyboard_interrupt_6
                         cmp     al, 51h
                         ja      keyboard_interrupt_6
                         sub     al, 47h
                         mov     bx, offset DGROUP:arrow_bits
                         xlat
                         mov     arrow_last, al
                         mov     bl, arrows_held
                         or      bl, al
                         and     ah, 80h
                         je      keyboard_interrupt_5
                         mov     arrow_repeats, 0feh
                         xor     bl, al
keyboard_interrupt_5:
                         inc     arrow_repeats
                         mov     arrows_held, bl
keyboard_interrupt_6:
                         pushf
                         cli
                         call    dword ptr bios_keyboard_handler
                         mov     bx, 40h
                         mov     ds, bx
                         mov     al, ds:[17h]
                         mov     bx, DGROUP
                         mov     ds, bx
                         mov     shift_keys, al
                         pop     ds
                         pop     bx
                         pop     ax
                         iret
keyboard_interrupt       endp

_TEXT   ends
        end
