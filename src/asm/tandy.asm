; The sound driver for the sound chip of the Tandy 1000
; original: tandy:0000-06af

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:_TEXT

        public  driver_call, play, stop
        public  turn_sound_on, turn_sound_off, tick
        public  set_period_older, set_period, set_instrument
        public  bend, change_volume

                        jmp     driver_call
                        jmp     play
                        jmp     stop
                        jmp     stop
                        jmp     stop
                        jmp     stop
song_segment            dw      3 dup (0)
note_periods            dw      3fah, 3c0h, 38ah, 358h, 328h, 2fah, 2d0h, 2a6h
                        dw      280h, 25ch, 23ch, 21ah, 1fch, 1e0h, 1c5h, 1ach
                        dw      194h, 17dh, 168h, 153h, 140h, 12eh, 11eh, 10dh
                        dw      0feh, 0f0h, 0e3h, 0d6h, 0cah, 0beh, 0b4h, 0aah
                        dw      0a0h, 97h, 8fh, 87h, 7fh, 78h, 71h, 6bh
                        dw      65h, 5fh, 5ah, 55h, 50h, 4bh, 47h, 43h
                        dw      3fh, 3ch, 38h
instrument_numbers      db      0, 0, 0, 3, 3, 3, 3, 4, 0, 0, 0, 0
                        db      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10h
instruments             label   word
                        db      0d9h, 0, 0d9h, 0, 0d9h, 0, 0c0h, 0, 0deh, 0, 0d9h, 0
                        db      0deh, 0, 0d9h, 0, 0deh, 0, 0d9h, 0, 0d9h, 0, 0deh, 0
                        db      0c0h, 0, 0deh, 0, 0d4h, 0, 0deh, 0, 0cfh, 0, 0cah, 0
                        db      0cfh, 0, 0cah, 0, 0edh, 0, 0f5h, 0, 70h, 1, 0, 62h
                        db      1, 70h, 1, 0, 41h, 1, 70h, 1, 0, 47h, 1, 70h
                        db      1, 0, 51h, 1, 89h, 1, 1eh, 0feh, 0, 65h, 1, 78h
                        db      21h, 1, 70h, 1, 0, 6, 1, 79h, 1, 5ah, 16h, 1
                        db      79h, 1, 0, 31h, 1, 70h, 1, 1, 3ah, 56h, 8, 3
                        db      4, 6, 7, 8, 9, 0ah, 0ffh, 2, 5, 6, 6, 7
                        db      7, 7, 0ffh, 2, 3, 5, 6, 7, 8, 8, 9, 9
                        db      0ah, 0bh, 0ch, 0dh, 0eh, 0fh, 0ffh, 1, 5, 7, 9, 0ah
                        db      0bh, 0ch, 0dh, 0eh, 0fh, 0ffh, 1, 5, 6, 7, 8, 9
                        db      9, 0ah, 0ah, 0bh, 0bh, 0ch, 0dh, 0eh, 0fh, 0ffh, 1, 4
                        db      0bh, 5, 0ch, 6, 0bh, 7, 0ch, 9, 0bh, 0ch, 0dh, 0eh
                        db      0fh, 0ffh, 1, 3, 6, 0fh, 0fh, 0ffh, 1, 5, 6, 7
                        db      8, 9, 0ah, 0bh, 0fh, 0ffh, 1, 3, 4, 5, 6, 7
                        db      8, 8, 9, 0ah, 0bh, 0ch, 0ch, 0dh, 0eh, 0fh, 0ffh, 1
                        db      6, 0fh, 0ffh, 0, 1, 2, 1, 1, 0, 0ffh, 0feh, 0feh
                        db      0ffh, 80h, 0, 1, 2, 1, 0, 0ffh, 0feh, 0ffh, 80h, 0
                        db      1, 1, 2, 3, 2, 2, 1, 0, 1, 0ffh, 0ffh, 0feh
                        db      0feh, 0ffh, 80h, 0feh, 0fdh, 0fch, 0fbh, 0fah, 0f9h, 0f8h, 0f7h, 0f6h
                        db      0f5h, 0f4h, 0f3h, 0f2h, 0f1h, 0f0h, 0efh, 0eeh, 0edh, 0ech, 0ebh, 0eah
                        db      80h
voice_channel           db      1, 4, 0ffh, 9
voice_shift             db      0c4h, 0c4h, 0c4h, 0
voice_on                db      4 dup (0)
voice_note              db      4 dup (0)
voice_volume_ticks      db      4 dup (0)
voice_ticks_left        db      4 dup (0)
voice_volume_changes    db      4 dup (0)
voice_first_volume      db      4 dup (0)
voice_volume            db      4 dup (0)
voice_bent              db      4 dup (0)
voice_volumes           dw      4 dup (0)
voice_volume_position   dw      4 dup (0)
voice_vibrato_divisor   db      4 dup (0)
voice_vibrato_position  dw      4 dup (0)
voice_vibrato           dw      4 dup (0)
voice_period            dw      4 dup (0)
period_commands         db      80h, 0a0h, 0c0h, 0
volume_commands         db      90h, 0b0h, 0d0h, 0f0h
voice_age               dw      4 dup (0)
song_position           dw      0
song_start              dw      0
event_kind              db      0
event_channel           db      0
ticks_to_wait           db      0
event_ignored           db      0
two_values              db      0
song_playing            db      0
unused_byte             db      0
oldest_voice            dw      0
bend_value              dw      0
sound_is_on             db      1
actions                 dw      tick
                        dw      play
                        dw      stop
                        dw      turn_sound_off
                        dw      turn_sound_on

; tandy:021d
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

; tandy:0238
play                     proc    near
                         cli
                         mov     song_segment, cx
                         push    es
                         mov     es, cx
                         mov     ax, es:[0]
                         mov     song_position, ax
                         mov     song_start, ax
                         xor     di, di
play_1:
                         mov     al, es:[di + 43h]
                         mov     voice_channel[di], al
                         inc     di
                         cmp     di, 8
                         jne     play_1
                         pop     es
                         xor     di, di
play_2:
                         mov     bx, di
                         shl     bx, 1
                         mov     voice_on[di], 0
                         mov     voice_note[di], 0
                         mov     voice_age[bx], 0
                         mov     voice_volume[di], 0fh
                         mov     voice_vibrato_divisor[di], 0
                         mov     voice_bent[di], 0
                         mov     voice_volume_changes[di], 0
                         inc     di
                         cmp     di, 4
                         jne     play_2
                         mov     al, 9fh
                         out     0c0h, al
                         mov     al, 0bfh
                         out     0c0h, al
                         mov     al, 0dfh
                         out     0c0h, al
                         mov     al, 0ffh
                         out     0c0h, al
                         mov     ticks_to_wait, 0
                         mov     unused_byte, 0
                         mov     song_playing, 1
                         sti
                         ret
play                     endp

; tandy:02ac
stop                     proc    near
                         cli
                         mov     song_playing, 0
stop_1:
                         mov     al, 9fh
                         out     0c0h, al
                         mov     al, 0bfh
                         out     0c0h, al
                         mov     al, 0dfh
                         out     0c0h, al
                         mov     al, 0ffh
                         out     0c0h, al
                         sti
                         ret
stop                     endp

; tandy:02c4
turn_sound_on            proc    near
                         cli
                         mov     sound_is_on, 1
                         sti
                         ret
turn_sound_on            endp

; tandy:02cc
turn_sound_off           proc    near
                         cli
                         mov     sound_is_on, 0
                         mov     voice_volume_changes, 0
                         mov     voice_volume_changes + 1, 0
                         mov     voice_volume_changes + 2, 0
                         mov     voice_volume_changes + 3, 0
                         jmp     stop_1
turn_sound_off           endp

; tandy:02e8
tick                     proc    near
                         cmp     song_playing, 1
                         je      tick_1
                         jmp     tick_19
tick_1:
                         mov     es, song_segment
                         mov     si, song_position
                         xor     di, di
                         cmp     ticks_to_wait, 0
                         je      tick_2
                         dec     ticks_to_wait
                         jmp     tick_16
tick_2:
                         mov     al, es:[si]
                         inc     si
                         test    al, al
                         js      tick_4
                         mov     ah, event_kind
                         dec     si
                         cmp     event_ignored, 0
                         je      tick_6
                         inc     si
                         cmp     two_values, 0
                         je      tick_3
                         inc     si
tick_3:
                         jmp     tick_14
tick_4:
                         cmp     al, 0fch
                         jne     tick_5
                         jmp     tick_23
tick_5:
                         mov     ah, al
                         and     ah, 0fh
                         mov     event_channel, ah
                         mov     ah, al
                         and     ah, 0f0h
                         mov     event_kind, ah
tick_6:
                         cmp     ah, 0e0h
                         jne     tick_10
                         mov     two_values, 1
                         mov     dl, es:[si]
                         inc     si
                         mov     dh, es:[si]
                         inc     si
                         shr     dh, 1
                         jae     tick_7
                         or      dl, 80h
tick_7:
                         mov     bend_value, dx
                         mov     al, event_channel
                         xor     di, di
tick_8:
                         cmp     al, voice_channel[di]
                         jne     tick_9
                         cmp     voice_on[di], 1
                         jne     tick_9
                         mov     voice_bent[di], 1
                         push    di
                         call    bend
                         pop     di
tick_9:
                         inc     di
                         cmp     di, 3
                         jne     tick_8
                         jmp     tick_14
tick_10:
                         mov     event_ignored, 0
                         mov     two_values, 1
                         cmp     ah, 0c0h
                         jne     tick_11
                         mov     two_values, 0
                         jmp     tick_20
tick_11:
                         cmp     ah, 90h
                         jne     tick_12
                         jmp     tick_25
tick_12:
                         cmp     ah, 80h
                         jne     tick_13
                         jmp     tick_41
tick_13:
                         inc     si
                         inc     si
                         mov     two_values, 1
                         mov     event_ignored, 1
                         jmp     tick_14
tick_14:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 0
                         jne     tick_15
                         jmp     tick_2
tick_15:
                         dec     al
                         mov     ticks_to_wait, al
                         jmp     tick_16
tick_16:
                         mov     song_position, si
                         xor     di, di
tick_17:
                         mov     bx, di
                         shl     bx, 1
                         push    bx
                         call    change_volume
                         pop     bx
                         mov     voice_bent[di], 0
                         cmp     voice_on[di], 1
                         jne     tick_18
                         inc     voice_age[bx]
tick_18:
                         inc     di
                         cmp     di, 4
                         jne     tick_17
tick_19:
                         ret
tick_20:
                         xor     di, di
                         mov     bl, es:[si]
                         inc     si
tick_21:
                         mov     al, event_channel
                         cmp     al, 9
                         je      tick_22
                         cmp     al, voice_channel[di]
                         jne     tick_22
                         push    di
                         call    set_instrument
                         pop     di
tick_22:
                         inc     di
                         cmp     di, 4
                         jne     tick_21
                         jmp     tick_14
tick_23:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 80h
                         je      tick_24
                         mov     song_playing, 0
                         mov     al, 9fh
                         out     0c0h, al
                         mov     al, 0bfh
                         out     0c0h, al
                         mov     al, 0dfh
                         out     0c0h, al
                         mov     al, 0ffh
                         out     0c0h, al
                         jmp     tick_19
tick_24:
                         mov     si, song_start
                         jmp     tick_2
tick_25:
                         mov     bl, es:[si + 1]
                         cmp     bl, 0
                         jne     tick_26
                         jmp     tick_41
tick_26:
                         xor     di, di
                         mov     bl, es:[si]
                         inc     si
                         mov     ah, es:[si]
                         inc     si
                         mov     al, event_channel
                         cmp     al, 9
                         jne     tick_27
                         jmp     tick_44
tick_27:
                         cmp     al, voice_channel[di]
                         je      tick_28
                         jmp     tick_36
tick_28:
                         cmp     voice_on[di], 1
                         jne     tick_29
                         jmp     tick_36
tick_29:
                         push    di
                         mov     voice_on[di], 1
                         mov     voice_note[di], bl
                         add     bl, voice_shift[di]
                         cmp     bl, 0
                         jge     tick_31
tick_30:
                         add     bl, 0ch
                         cmp     bl, 0
                         jl      tick_30
                         jmp     tick_32
tick_31:
                         cmp     bl, 32h
                         jle     tick_32
                         sub     bl, 0ch
                         cmp     bl, 32h
                         jg      tick_31
tick_32:
                         shl     bl, 1
                         xor     bh, bh
                         mov     bx, note_periods[bx]
                         call    set_period
tick_33:
                         mov     al, voice_volume_ticks[di]
                         mov     voice_ticks_left[di], al
                         mov     al, voice_first_volume[di]
                         mov     voice_volume[di], al
                         cmp     sound_is_on, 1
                         je      tick_34
                         mov     voice_volume_changes[di], 0
                         mov     al, 0fh
                         or      al, volume_commands[di]
                         out     0c0h, al
                         jmp     tick_35
tick_34:
                         mov     voice_volume_changes[di], 1
                         or      al, volume_commands[di]
                         out     0c0h, al
tick_35:
                         shl     di, 1
                         mov     ax, voice_volumes[di]
                         mov     voice_volume_position[di], ax
                         mov     voice_period[di], bx
                         mov     ax, voice_vibrato[di]
                         mov     voice_vibrato_position[di], ax
                         pop     di
                         jmp     tick_14
tick_36:
                         inc     di
                         cmp     di, 4
                         je      tick_37
                         jmp     tick_27
tick_37:
                         push    bx
                         xor     di, di
                         xor     dx, dx
                         mov     oldest_voice, 0ffffh
tick_38:
                         mov     bx, di
                         shl     bx, 1
                         cmp     al, voice_channel[di]
                         jne     tick_39
                         mov     cx, voice_age[bx]
                         cmp     dx, cx
                         jae     tick_39
                         mov     dx, cx
                         mov     oldest_voice, di
tick_39:
                         inc     di
                         cmp     di, 4
                         jne     tick_38
                         cmp     oldest_voice, 0ffffh
                         jne     tick_40
                         pop     bx
                         jmp     tick_14
tick_40:
                         mov     cx, oldest_voice
                         mov     di, cx
                         mov     bx, di
                         shl     bx, 1
                         mov     voice_age[bx], 0
                         pop     bx
                         jmp     tick_29
tick_41:
                         xor     di, di
                         mov     bl, es:[si]
                         inc     si
                         inc     si
                         mov     al, event_channel
tick_42:
                         cmp     al, voice_channel[di]
                         jne     tick_43
                         cmp     voice_note[di], bl
                         jne     tick_43
                         push    di
                         mov     voice_on[di], 0
                         mov     voice_note[di], 0
                         mov     al, 0fh
                         mov     voice_volume[di], al
                         or      al, volume_commands[di]
                         out     0c0h, al
                         mov     voice_volume_changes[di], 0
                         shl     di, 1
                         mov     voice_age[di], 0
                         pop     di
                         jmp     tick_14
tick_43:
                         inc     di
                         cmp     di, 4
                         jne     tick_42
                         jmp     tick_14
tick_44:
                         cmp     bl, 24h
                         je      tick_45
                         cmp     bl, 26h
                         je      tick_46
                         jmp     tick_14
tick_45:
                         mov     di, 3
                         mov     bl, 11h
                         call    set_instrument
                         mov     di, 3
                         mov     al, 0e6h
                         out     0c0h, al
                         push    di
                         jmp     tick_33
tick_46:
                         mov     di, 3
                         mov     bl, 17h
                         call    set_instrument
                         mov     di, 3
                         mov     al, 0e4h
                         out     0c0h, al
                         push    di
                         jmp     tick_33
tick                     endp

; tandy:05ba
set_period_older         proc    near
                         push    dx
                         mov     dx, ax
                         and     al, 0fh
                         shl     dx, 1
                         shl     dx, 1
                         shl     dx, 1
                         shl     dx, 1
                         mov     ah, dh
                         and     ah, 3fh
                         pop     dx
                         ret
set_period_older         endp

; tandy:05ce
set_period               proc    near
                         mov     ax, bx
                         mov     dx, ax
                         and     al, 0fh
                         shl     dx, 1
                         shl     dx, 1
                         shl     dx, 1
                         shl     dx, 1
                         mov     ah, dh
                         and     ah, 3fh
                         or      al, period_commands[di]
                         out     0c0h, al
                         mov     al, ah
                         out     0c0h, al
                         ret
set_period               endp

; tandy:05ec
set_instrument           proc    near
                         push    bx
                         push    si
                         xor     bh, bh
                         mov     bl, instrument_numbers[bx]
                         shl     bl, 1
                         mov     bx, instruments[bx]
                         mov     si, [bx]
                         mov     cl, [si - 1]
                         mov     voice_volume_ticks[di], cl
                         mov     cl, [si]
                         mov     voice_first_volume[di], cl
                         shl     di, 1
                         mov     voice_volumes[di], si
                         mov     si, [bx + 2]
                         mov     voice_vibrato[di], si
                         shr     di, 1
                         mov     cl, [bx + 4]
                         mov     voice_vibrato_divisor[di], cl
                         pop     si
                         pop     bx
                         ret
set_instrument           endp

; tandy:0622
bend                     proc    near
                         push    ax
                         mov     bx, di
                         shl     bx, 1
                         mov     ax, voice_period[bx]
                         mov     dx, 2000h
                         mul     dx
                         div     bend_value
                         mov     bx, ax
                         push    ax
                         call    set_period
                         pop     ax
                         pop     ax
                         ret
bend                     endp

; tandy:063d
change_volume            proc    near
                         xor     ah, ah
                         cmp     voice_volume_changes[di], 0
                         je      change_volume_1
                         dec     voice_ticks_left[di]
                         jne     change_volume_1
                         mov     al, voice_volume_ticks[di]
                         mov     voice_ticks_left[di], al
                         mov     si, voice_volume_position[bx]
                         mov     al, [si]
                         cmp     al, 0ffh
                         je      change_volume_1
                         inc     voice_volume_position[bx]
                         mov     voice_volume[di], al
                         or      al, volume_commands[di]
                         out     0c0h, al
change_volume_1:
                         mov     dl, voice_vibrato_divisor[di]
                         cmp     dl, 0
                         je      change_volume_4
                         cmp     voice_bent[di], 1
                         je      change_volume_4
                         mov     ax, voice_period[bx]
                         mov     cx, ax
                         div     dl
                         mov     si, voice_vibrato_position[bx]
                         mov     dl, [si]
                         cmp     dl, 80h
                         jne     change_volume_2
                         mov     si, voice_vibrato[bx]
                         mov     dl, [si]
change_volume_2:
                         xor     ah, ah
                         imul    dl
                         add     ax, cx
                         inc     si
                         mov     voice_vibrato_position[bx], si
                         mov     bx, ax
                         cmp     bx, 3ffh
                         jb      change_volume_3
                         mov     bx, 3ffh
change_volume_3:
                         call    set_period
change_volume_4:
                         ret
change_volume            endp

_TEXT   ends
        end
