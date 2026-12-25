; The mouse
; original: 0:0632-072e

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        public  mouse_button, mouse_click_count, mouse_position, mouse_present
        public  mouse_limits
mouse_button            dw      0
mouse_click_count       dw      9fh
mouse_position          dw      63h, 0
mouse_present           dw      0ffffh
mouse_limits            dw      0, 0, 13fh, 0c7h
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  mouse_reset, mouse_poll, mouse_move_to
        public  mouse_poll_presses, mouse_poll_releases, read_clicks
        public  mouse_limit_x, mouse_limit_y

; 0:0632 - Returns whether there is a mouse.
mouse_reset              proc    near
                         mov     al, 33h
                         mov     ah, 35h
                         int     21h
                         mov     ax, es
                         or      ax, bx
                         je      mouse_reset_1
                         mov     ax, 0
                         int     33h
mouse_reset_1:
                         ret
mouse_reset              endp

; 0:0644
mouse_poll               proc    near
                         push    bx
                         push    cx
                         push    dx
                         mov     ax, mouse_present
                         mov     mouse_button, ax
                         or      ax, ax
                         je      mouse_poll_1
                         mov     ax, 3
                         int     33h
                         mov     ax, bx
                         mov     bx, 0ffffh
                         mov     mouse_button, ax
                         mov     mouse_position, cx
                         mov     mouse_position + 2, dx
mouse_poll_1:
                         pop     dx
                         pop     cx
                         pop     bx
                         ret
mouse_poll               endp

; 0:066a
x                        = 6
y                        = 4
mouse_move_to            proc    near
                         push    bp
                         mov     bp, sp
                         push    cx
                         push    dx
                         mov     cx, [bp + x]
                         mov     dx, [bp + y]
                         mov     mouse_position, cx
                         mov     mouse_position + 2, dx
                         mov     ax, mouse_present
                         or      ax, ax
                         je      mouse_move_to_1
                         mov     ax, 4
                         int     33h
mouse_move_to_1:
                         call    mouse_poll
                         pop     dx
                         pop     cx
                         pop     bp
                         ret     4
mouse_move_to            endp

; 0:0692 - Count how often a button (0 = left, 1 = right) was pressed since the last call. The position
; becomes the one where that happened last.
button                   = 4
mouse_poll_presses       proc    near
                         push    bp
                         mov     bp, sp
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         mov     ax, mouse_present
                         or      ax, ax
                         je      mouse_poll_presses_1
                         mov     ax, 5
                         mov     bx, [bp + button]
                         int     33h
                         call    read_clicks
mouse_poll_presses_1:
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     bp
                         ret     2
mouse_poll_presses       endp

; 0:06b3 - The same for letting go of the button. The game never uses it.
button                   = 4
mouse_poll_releases      proc    near
                         push    bp
                         mov     bp, sp
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         mov     ax, mouse_present
                         or      ax, ax
                         je      mouse_poll_releases_1
                         mov     ax, 6
                         mov     bx, [bp + button]
                         int     33h
                         call    read_clicks
mouse_poll_releases_1:
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     bp
                         ret     2
mouse_poll_releases      endp

; 0:06d4 - What the driver has counted for a button.
read_clicks              proc    near
                         mov     mouse_button, ax
                         mov     mouse_click_count, bx
                         mov     mouse_position, cx
                         mov     mouse_position + 2, dx
                         ret
read_clicks              endp

; 0:06e4 - Keep the mouse between two columns of the screen.
left                     = 6
right                    = 4
mouse_limit_x            proc    near
                         push    bp
                         mov     bp, sp
                         push    cx
                         push    dx
                         mov     cx, [bp + left]
                         mov     mouse_limits, cx
                         mov     dx, [bp + right]
                         mov     mouse_limits + 4, dx
                         mov     ax, mouse_present
                         or      ax, ax
                         je      mouse_limit_x_1
                         mov     ax, 7
                         int     33h
mouse_limit_x_1:
                         pop     dx
                         pop     cx
                         pop     bp
                         ret     4
mouse_limit_x            endp

; 0:0709 - The same for rows.
top                      = 6
bottom                   = 4
mouse_limit_y            proc    near
                         push    bp
                         mov     bp, sp
                         push    cx
                         push    dx
                         mov     cx, [bp + top]
                         mov     mouse_limits + 2, cx
                         mov     dx, [bp + bottom]
                         mov     mouse_limits + 6, dx
                         mov     ax, mouse_present
                         or      ax, ax
                         je      mouse_limit_y_1
                         mov     ax, 8
                         int     33h
mouse_limit_y_1:
                         pop     dx
                         pop     cx
                         pop     bp
                         ret     4
mouse_limit_y            endp

_TEXT   ends
        end
