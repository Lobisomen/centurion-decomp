; The sound driver for the Roland MT-32
; original: roland:0000-0374

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:_TEXT

        public  driver_call, play, stop
        public  turn_sound_on, turn_sound_off, tick
        public  random_number, send_command, reset
        public  send, send_system_message, wait_a_moment

                        jmp     driver_call
                        jmp     play
                        jmp     stop
                        jmp     stop
                        jmp     stop
                        jmp     stop
song_segment            dw      0
instrument_numbers      db      24h, 30h, 31h, 34h, 36h, 38h, 39h, 3ah, 3bh, 49h, 4bh, 52h
                        db      54h, 58h, 5ah, 5ch, 5eh, 5fh, 67h, 68h, 70h, 79h, 7ah
system_message          label   word
                        db      10h, 0, 1, 2, 5, 3, 3, 0ah, 6, 4, 3, 0
                        db      0, 0, 6, 1, 2, 3, 4, 5, 6, 7, 8, 9
                        db      0ffh
message_start           label   word
                        db      7fh, 0, 0, 0, 0ffh
channel_used            db      0, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0
                        db      0, 0, 0, 0
song_position           dw      0
song_start              dw      0
event_kind              db      0
event_channel           db      0
ticks_to_wait           db      0
event_ignored           db      0
two_values              db      0
song_playing            db      0
unused_byte_1           db      5 dup (0)
sound_is_on             db      1
unused_byte_2           db      0
moment                  dw      0c000h
random_seed             dw      563ah, 20h, 2a00h, 4c45h, 4345h, 5254h, 4e4fh, 4349h
                        dw      4120h, 5452h, 2a53h, 10ffh, 100h, 301h, 0ff07h
actions                 dw      tick
                        dw      play
                        dw      stop
                        dw      turn_sound_off
                        dw      turn_sound_on

; roland:0094
driver_call              proc    near
                         push    bx
                         push    cx
                         push    dx
                         push    di
                         push    si
                         push    ds
                         push    cs
                         pop     ds
                         mov     si, bx
                         xor     bh, bh
                         mov     bl, ah
                         shl     bl, 1
                         call    actions[bx]
                         pop     ds
                         pop     si
                         pop     di
                         pop     dx
                         pop     cx
                         pop     bx
                         retf
driver_call              endp

; roland:00af
play                     proc    near
                         cli
                         mov     song_playing, 0
                         mov     song_segment, cx
                         push    es
                         mov     es, cx
                         mov     ax, es:[0]
                         mov     song_position, ax
                         mov     song_start, ax
                         mov     ticks_to_wait, 0
                         call    reset
                         xor     di, di
play_1:
                         mov     al, es:[di + 2]
                         mov     channel_used[di], al
                         inc     di
                         cmp     di, 10h
                         jne     play_1
                         xor     di, di
play_2:
                         mov     bl, es:[di + 12h]
                         mov     cx, di
                         inc     di
                         cmp     di, 10h
                         jne     play_2
                         pop     es
                         mov     unused_byte_1, 0
                         mov     unused_byte_2, 0
                         mov     song_playing, 1
                         sti
                         ret
play                     endp

; roland:00fe
stop                     proc    near
                         cli
                         mov     song_playing, 0
                         call    reset
                         sti
                         ret
stop                     endp

; roland:0109
turn_sound_on            proc    near
                         cli
                         mov     sound_is_on, 1
                         sti
                         ret
turn_sound_on            endp

; roland:0111
turn_sound_off           proc    near
                         cli
                         mov     sound_is_on, 0
                         xor     cl, cl
turn_sound_off_1:
                         mov     al, 0d0h
                         call    send_command
                         mov     al, 0b0h
                         add     al, cl
                         call    send
                         mov     al, 7bh
                         call    send
                         mov     al, 0
                         call    send
                         mov     al, 0d0h
                         call    send_command
                         inc     cl
                         cmp     cl, 0ah
                         jne     turn_sound_off_1
                         sti
                         ret
turn_sound_off           endp

; roland:013d
tick                     proc    near
                         cmp     song_playing, 1
                         je      tick_1
                         jmp     tick_21
tick_1:
                         mov     es, song_segment
                         mov     si, song_position
                         cmp     ticks_to_wait, 0
                         je      tick_2
                         dec     ticks_to_wait
                         jmp     tick_20
tick_2:
                         mov     al, es:[si]
                         inc     si
                         test    al, al
                         js      tick_3
                         jmp     tick_13
tick_3:
                         cmp     al, 0fch
                         jne     tick_4
                         jmp     tick_22
tick_4:
                         mov     ah, al
                         and     ah, 0fh
                         mov     event_channel, ah
                         mov     ah, al
                         and     ah, 0f0h
                         mov     event_kind, ah
                         cmp     ah, 0d0h
                         jne     tick_5
                         inc     si
                         mov     two_values, 0
                         mov     event_ignored, 1
                         jmp     tick_18
tick_5:
                         mov     event_ignored, 0
                         cmp     ah, 0c0h
                         jne     tick_6
                         mov     two_values, 0
                         jmp     tick_7
tick_6:
                         mov     two_values, 1
tick_7:
                         mov     bl, event_channel
                         xor     bh, bh
                         mov     di, bx
                         cmp     channel_used[di], 1
                         je      tick_9
                         inc     si
                         cmp     two_values, 0
                         je      tick_8
                         inc     si
tick_8:
                         jmp     tick_18
tick_9:
                         cmp     ah, 0c0h
                         jne     tick_10
                         xchg    bl, al
                         mov     al, 0d0h
                         call    send_command
                         xchg    bl, al
                         call    send
                         mov     al, es:[si]
                         inc     si
                         xor     ah, ah
                         mov     di, ax
                         mov     al, instrument_numbers[di]
                         call    send
                         jmp     tick_18
tick_10:
                         xchg    bl, al
                         mov     al, 0d0h
                         call    send_command
                         xchg    bl, al
                         cmp     sound_is_on, 1
                         je      tick_11
                         mov     bl, al
                         and     bl, 0f0h
                         cmp     bl, 90h
                         jne     tick_11
                         and     al, 0efh
tick_11:
                         call    send
                         mov     al, es:[si]
                         inc     si
                         call    send
                         cmp     two_values, 0
                         je      tick_12
                         mov     al, es:[si]
                         inc     si
                         call    send
tick_12:
                         jmp     tick_18
tick_13:
                         cmp     event_ignored, 0
                         je      tick_14
                         jne     tick_15
tick_14:
                         xor     bx, bx
                         mov     bl, event_channel
                         mov     di, bx
                         cmp     channel_used[di], 1
                         je      tick_17
tick_15:
                         cmp     two_values, 0
                         je      tick_16
                         inc     si
tick_16:
                         jmp     tick_18
tick_17:
                         xchg    bl, al
                         mov     al, 0d0h
                         call    send_command
                         xchg    bl, al
                         call    send
                         cmp     two_values, 0
                         je      tick_18
                         mov     al, es:[si]
                         inc     si
                         call    send
tick_18:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 0
                         jne     tick_19
                         jmp     tick_2
tick_19:
                         dec     al
                         mov     ticks_to_wait, al
                         jmp     tick_20
tick_20:
                         mov     ax, si
                         mov     song_position, ax
tick_21:
                         ret
tick_22:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 80h
                         je      tick_23
                         mov     song_playing, 0
                         jmp     tick_21
tick_23:
                         mov     si, song_start
                         jmp     tick_2
tick                     endp

; roland:028c
random_number            proc    near
                         push    dx
                         mov     ax, random_seed
                         shr     ax, 1
                         jae     random_number_1
                         xor     ah, 0b4h
random_number_1:
                         mov     random_seed, ax
                         xor     dx, dx
                         div     cx
                         mov     cx, dx
                         pop     dx
                         ret
random_number            endp

; roland:02a2
send_command             proc    near
                         push    dx
                         xchg    ah, al
                         mov     dx, 331h
send_command_1:
                         in      al, dx
                         test    al, 40h
                         jne     send_command_1
                         xchg    ah, al
                         out     dx, al
send_command_2:
                         in      al, dx
                         test    al, al
                         js      send_command_2
                         mov     dx, 330h
                         in      al, dx
                         cmp     al, 0feh
                         jne     send_command_3
                         pop     dx
                         ret
send_command_3:
                         jmp     send_command_2
send_command             endp

; roland:02c1
reset                    proc    near
                         mov     al, 0ffh
                         call    send_command
                         mov     si, offset message_start
                         call    send_system_message
                         call    wait_a_moment
                         xor     cl, cl
reset_1:
                         mov     al, 0d0h
                         call    send_command
                         mov     al, 0b0h
                         add     al, cl
                         call    send
                         mov     al, 7bh
                         call    send
                         mov     al, 0
                         call    send
                         mov     al, 40h
                         call    send
                         mov     al, 0
                         call    send
                         mov     al, 0d0h
                         call    send_command
                         mov     al, 0e0h
                         add     al, cl
                         call    send
                         mov     al, 0
                         call    send
                         mov     al, 40h
                         call    send
                         inc     cl
                         cmp     cl, 0ah
                         jne     reset_1
                         mov     si, offset system_message
                         call    send_system_message
                         ret
reset                    endp

; roland:0315
send                     proc    near
                         push    dx
                         xchg    al, ah
                         mov     dx, 331h
send_1:
                         in      al, dx
                         test    al, 40h
                         jne     send_1
                         mov     dx, 330h
                         xchg    ah, al
                         out     dx, al
                         pop     dx
                         ret
send                     endp

; roland:0328
send_system_message      proc    near
                         mov     bl, 0
                         mov     al, 0dfh
                         call    send_command
                         mov     al, 0f0h
                         call    send
                         mov     al, 41h
                         call    send
                         mov     al, 10h
                         call    send
                         mov     al, 16h
                         call    send
                         mov     al, 12h
                         call    send
send_system_message_1:
                         mov     al, [si]
                         cmp     al, 0ffh
                         je      send_system_message_2
                         add     bl, al
                         call    send
                         inc     si
                         jmp     send_system_message_1
send_system_message_2:
                         mov     al, bl
                         neg     al
                         and     al, 7fh
                         call    send
                         mov     al, 0f7h
                         call    send
send_system_message      endp

; roland:0364
wait_a_moment            proc    near
                         mov     ax, moment
wait_a_moment_1:
                         push    ax
                         pop     ax
                         jmp     wait_a_moment_2
wait_a_moment_2:
                         nop
                         dec     ax
                         cmp     ax, 0
                         jne     wait_a_moment_1
                         ret
wait_a_moment            endp

_TEXT   ends
        end
