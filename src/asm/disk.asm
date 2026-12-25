; Disk drives and disk errors
; original: 0:0302-0387

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        public  dos_error_segment, dos_error_offset, first_disk_error
dos_error_segment       dw      0
dos_error_offset        dw      0
first_disk_error        db      0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  disk_errors_install, disk_errors_restore, disk_error_interrupt
        public  drive_select, drive_current, floppy_drives_count

; 0:0302
disk_errors_install      proc    near
                         push    bx
                         push    dx
                         push    es
                         mov     ax, 3524h
                         int     21h
                         mov     dos_error_segment, es
                         mov     dos_error_offset, bx
                         mov     ax, 2524h
                         push    ds
                         push    cs
                         pop     ds
                         mov     dx, offset disk_error_interrupt
                         int     21h
                         pop     ds
                         pop     es
                         pop     dx
                         pop     bx
                         ret
disk_errors_install      endp

; 0:0322
disk_errors_restore      proc    near
                         push    dx
                         mov     dx, dos_error_offset
                         push    ds
                         mov     ax, dos_error_segment
                         mov     ds, ax
                         mov     ax, 2524h
                         int     21h
                         pop     ds
                         pop     dx
                         ret
disk_errors_restore      endp

; 0:0335 - Runs when DOS cannot use a disk. Without this, DOS would write a question across the picture. Here
; it goes on as if nothing had happened, so the game gets wrong data or none.
disk_error_interrupt     proc    near
                         push    bx
                         push    ds
                         mov     bx, DGROUP
                         mov     ds, bx
                         cmp     first_disk_error, 0
                         jne     disk_error_interrupt_2
                         and     ah, 80h
                         je      disk_error_interrupt_1
                         push    ds
                         push    bp
                         pop     ds
                         mov     ax, [si + 4]
                         pop     ds
                         and     ax, 8000h
                         jne     disk_error_interrupt_1
                         mov     di, 0dh
disk_error_interrupt_1:
                         mov     ax, di
                         add     al, 14h
                         mov     first_disk_error, al
disk_error_interrupt_2:
                         xor     al, al
                         pop     ds
                         pop     bx
                         iret
disk_error_interrupt     endp

; 0:0363
drive                    = 4
drive_select             proc    near
                         push    bp
                         mov     bp, sp
                         push    dx
                         mov     ah, 0eh
                         mov     dl, [bp + drive]
                         int     21h
                         pop     dx
                         pop     bp
                         ret     2
drive_select             endp

; 0:0373
drive_current            proc    near
                         mov     ah, 19h
                         int     21h
                         xor     ah, ah
                         ret
drive_current            endp

; 0:037a
floppy_drives_count      proc    near
                         int     11h
                         mov     cl, 6
                         shr     ax, cl
                         and     ax, 3
                         add     ax, 1
                         ret
floppy_drives_count      endp

_TEXT   ends
        end
