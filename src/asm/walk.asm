; Lines and circles, point by point
; original: 0:97c8-9a8e

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        public  walk_visit, walk_step_one, walk_step_both, circle_visit
        public  circle_points_x, circle_points_y, circle_middle
walk_visit              dw      0
walk_step_one           dw      0
walk_step_both          dw      0
circle_visit            dw      0
circle_points_x         dw      8 dup (0)
circle_points_y         dw      8 dup (0)
circle_middle           dw      0, 0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  draw_pixel_line, line_walk, circle_filled
        public  circle_outline, circle_walk, circle_eighths
        public  circle_eight_points, circle_lines
        extrn   draw_horizontal:near
        extrn   draw_pixel:near

; 0:97c8 - Unlike draw_line, this stays inside of the clip area.
x1                       = 10
y1                       = 8
x2                       = 6
y2                       = 4
draw_pixel_line          proc    near
                         push    bp
                         mov     bp, sp
                         push    word ptr [bp + x1]
                         push    word ptr [bp + y1]
                         push    word ptr [bp + x2]
                         push    word ptr [bp + y2]
                         mov     ax, offset draw_pixel
                         push    ax
                         call    line_walk
                         pop     bp
                         ret     8
draw_pixel_line          endp

; 0:97e2 - The same method, but with a function instead of a color.
x1                       = 12
y1                       = 10
x2                       = 8
y2                       = 6
visit                    = 4
line_walk                proc    near
                         push    bp
                         mov     bp, sp
                         push    si
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         mov     ax, [bp + visit]
                         mov     walk_visit, ax
                         mov     si, [bp + x1]
                         mov     di, [bp + y1]
                         mov     dx, 1
                         mov     bx, [bp + x2]
                         sub     bx, si
                         or      bx, bx
                         jns     line_walk_1
                         neg     dx
                         neg     bx
line_walk_1:
                         mov     cx, 1
                         mov     ax, [bp + y2]
                         sub     ax, di
                         or      ax, ax
                         jns     line_walk_2
                         neg     cx
                         neg     ax
line_walk_2:
                         mov     bp, cx
                         or      bx, bx
                         jne     line_walk_5
                         or      ax, ax
                         jne     line_walk_3
                         jmp     line_walk_13
line_walk_3:
                         mov     cx, ax
line_walk_4:
                         push    si
                         push    di
                         call    walk_visit
                         add     di, bp
                         loop    line_walk_4
                         jmp     short line_walk_13
line_walk_5:
                         or      ax, ax
                         jne     line_walk_7
                         mov     cx, bx
line_walk_6:
                         push    si
                         push    di
                         call    walk_visit
                         add     si, dx
                         loop    line_walk_6
                         jmp     short line_walk_13
line_walk_7:
                         mov     cx, bx
                         cmp     cx, ax
                         jle     line_walk_10
                         shl     ax, 1
                         mov     walk_step_one, ax
                         sub     ax, cx
                         mov     bx, ax
                         sub     ax, cx
                         mov     walk_step_both, ax
line_walk_8:
                         push    si
                         push    di
                         call    walk_visit
                         add     si, dx
                         or      bx, bx
                         jns     line_walk_9
                         add     bx, walk_step_one
                         loop    line_walk_8
                         jmp     short line_walk_13
line_walk_9:
                         add     di, bp
                         add     bx, walk_step_both
                         loop    line_walk_8
                         jmp     short line_walk_13
line_walk_10:
                         shl     cx, 1
                         mov     walk_step_one, cx
                         sub     cx, ax
                         mov     bx, cx
                         sub     cx, ax
                         mov     walk_step_both, cx
                         mov     cx, ax
line_walk_11:
                         push    si
                         push    di
                         call    walk_visit
                         add     di, bp
                         or      bx, bx
                         jns     line_walk_12
                         add     bx, walk_step_one
                         loop    line_walk_11
                         jmp     short line_walk_13
line_walk_12:
                         add     si, dx
                         add     bx, walk_step_both
                         loop    line_walk_11
line_walk_13:
                         push    si
                         push    di
                         call    walk_visit
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     si
                         pop     bp
                         ret     10
line_walk                endp

; 0:98b2
x                        = 8
y                        = 6
radius                   = 4
circle_filled            proc    near
                         push    bp
                         mov     bp, sp
                         push    word ptr [bp + x]
                         push    word ptr [bp + y]
                         push    word ptr [bp + radius]
                         lea     ax, circle_lines
                         push    ax
                         call    circle_eighths
                         pop     bp
                         ret     6
circle_filled            endp

; 0:98ca
x                        = 8
y                        = 6
radius                   = 4
circle_outline           proc    near
                         push    bp
                         mov     bp, sp
                         mov     ax, offset draw_pixel
                         mov     circle_visit, ax
                         push    word ptr [bp + x]
                         push    word ptr [bp + y]
                         push    word ptr [bp + radius]
                         lea     ax, circle_eight_points
                         push    ax
                         call    circle_eighths
                         pop     bp
                         ret     6
circle_outline           endp

; 0:98e8 - A circle (Bresenham's method for one eighth, the rest by symmetry). Points on the diagonals are
; visited twice.
x                        = 10
y                        = 8
radius                   = 6
visit                    = 4
circle_walk              proc    near
                         push    bp
                         mov     bp, sp
                         mov     ax, [bp + visit]
                         mov     circle_visit, ax
                         push    word ptr [bp + x]
                         push    word ptr [bp + y]
                         push    word ptr [bp + radius]
                         lea     ax, circle_eight_points
                         push    ax
                         call    circle_eighths
                         pop     bp
                         ret     8
circle_walk              endp

; 0:9906
x                        = 10
y                        = 8
radius                   = 6
show                     = 4
circle_eighths           proc    near
                         push    bp
                         mov     bp, sp
                         push    si
                         push    di
                         push    bx
                         push    cx
                         push    dx
                         mov     bx, offset DGROUP:circle_middle
                         mov     ax, [bp + x]
                         mov     [bx], ax
                         mov     ax, [bp + y]
                         mov     [bx + 2], ax
                         xor     si, si
                         mov     di, [bp + radius]
                         mov     dx, 3
                         sub     dx, di
                         sub     dx, di
circle_eighths_1:
                         push    dx
                         push    si
                         push    di
                         call    word ptr [bp + show]
                         pop     dx
                         or      dx, dx
                         jge     circle_eighths_2
                         add     dx, 5
                         mov     ax, si
                         shl     ax, 1
                         shl     ax, 1
                         add     dx, ax
                         inc     si
                         cmp     si, di
                         jl      circle_eighths_1
                         jge     circle_eighths_3
circle_eighths_2:
                         add     dx, 0ah
                         mov     ax, si
                         sub     ax, di
                         shl     ax, 1
                         shl     ax, 1
                         add     dx, ax
                         dec     di
                         inc     si
                         cmp     si, di
                         jl      circle_eighths_1
circle_eighths_3:
                         cmp     si, di
                         jne     circle_eighths_4
                         push    si
                         push    di
                         call    word ptr [bp + show]
circle_eighths_4:
                         pop     dx
                         pop     cx
                         pop     bx
                         pop     di
                         pop     si
                         pop     bp
                         ret     8
circle_eighths           endp

; 0:996a
down_                    = 6
across_                  = 4
local_2                  = -2
local_4                  = -4
circle_eight_points      proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 4
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         push    di
                         xor     ax, ax
                         mov     [bp + local_2], ax
                         inc     al
                         mov     [bp + local_4], al
                         mov     bx, offset DGROUP:circle_middle
                         mov     si, [bx]
                         mov     di, [bx + 2]
                         mov     ax, [bp + down_]
                         mov     cx, [bp + across_]
                         xor     bx, bx
circle_eight_points_1:
                         mov     dx, di
                         add     dx, cx
                         mov     circle_points_y[bx], dx
                         mov     dx, si
                         add     dx, ax
                         mov     circle_points_x[bx], dx
                         inc     word ptr [bp + local_2]
                         add     bx, 2
                         or      cx, cx
                         je      circle_eight_points_2
                         mov     circle_points_x[bx], dx
                         mov     dx, di
                         sub     dx, cx
                         mov     circle_points_y[bx], dx
                         inc     word ptr [bp + local_2]
                         add     bx, 2
                         or      ax, ax
                         je      circle_eight_points_3
                         mov     circle_points_y[bx], dx
                         mov     dx, si
                         sub     dx, ax
                         mov     circle_points_x[bx], dx
                         inc     word ptr [bp + local_2]
                         add     bx, 2
                         mov     circle_points_x[bx], dx
                         mov     dx, di
                         add     dx, cx
                         mov     circle_points_y[bx], dx
                         inc     word ptr [bp + local_2]
                         add     bx, 2
                         jmp     short circle_eight_points_3
circle_eight_points_2:
                         or      ax, ax
                         je      circle_eight_points_3
                         mov     dx, si
                         sub     dx, ax
                         mov     circle_points_x[bx], dx
                         mov     dx, di
                         sub     dx, cx
                         mov     circle_points_y[bx], dx
                         inc     word ptr [bp + local_2]
                         add     bx, 2
circle_eight_points_3:
                         mov     dl, [bp + local_4]
                         or      dl, dl
                         je      circle_eight_points_4
                         xchg    ax, cx
                         xor     dl, dl
                         mov     [bp + local_4], dl
                         jmp     circle_eight_points_1
circle_eight_points_4:
                         mov     cx, [bp + local_2]
circle_eight_points_5:
                         push    cx
                         mov     bx, cx
                         dec     bx
                         shl     bx, 1
                         push    circle_points_x[bx]
                         push    circle_points_y[bx]
                         call    circle_visit
                         pop     cx
                         loop    circle_eight_points_5
                         pop     di
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         mov     sp, bp
                         pop     bp
                         ret     4
circle_eight_points      endp

; 0:9a31
down_                    = 6
across_                  = 4
local_2                  = -2
circle_lines             proc    near
                         push    bp
                         mov     bp, sp
                         sub     sp, 2
                         push    bx
                         push    cx
                         push    dx
                         push    si
                         push    di
                         mov     al, 1
                         mov     [bp + local_2], al
                         mov     bx, offset DGROUP:circle_middle
                         mov     si, [bx]
                         mov     di, [bx + 2]
                         mov     cx, [bp + down_]
                         mov     dx, [bp + across_]
circle_lines_1:
                         mov     ax, si
                         mov     bx, ax
                         sub     ax, cx
                         push    ax
                         mov     ax, di
                         add     ax, dx
                         push    ax
                         add     bx, cx
                         push    bx
                         call    draw_horizontal
                         mov     ax, si
                         mov     bx, ax
                         sub     ax, cx
                         push    ax
                         mov     ax, di
                         sub     ax, dx
                         push    ax
                         add     bx, cx
                         push    bx
                         call    draw_horizontal
                         mov     al, [bp + local_2]
                         or      al, al
                         je      circle_lines_2
                         xchg    cx, dx
                         xor     al, al
                         mov     [bp + local_2], al
                         jmp     circle_lines_1
circle_lines_2:
                         pop     di
                         pop     si
                         pop     dx
                         pop     cx
                         pop     bx
                         mov     sp, bp
                         pop     bp
                         ret     4
circle_lines             endp

_TEXT   ends
        end
