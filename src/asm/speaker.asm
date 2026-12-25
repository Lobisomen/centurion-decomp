; The sound driver for the PC speaker
; original: speaker:0000-02da

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:_TEXT

        public  driver_call, play, stop
        public  turn_sound_on, turn_sound_off, tick

                        jmp     driver_call
                        jmp     play
                        jmp     stop
                        jmp     stop
                        jmp     stop
                        jmp     stop
song_segment            dw      0
note_counts             dw      5300h, 3ff0h, 2e00h, 1d10h, 0d10h, 0fdf0h, 0efb0h, 0e240h
                        dw      0d580h, 0c990h, 0be40h, 0b390h, 0a980h, 9ff8h, 9700h, 8e88h
                        dw      8688h, 7ef8h, 77d8h, 7120h, 6ac0h, 64c8h, 5f20h, 59c8h
                        dw      54c0h, 4ffch, 4b80h, 4744h, 4344h, 3f7ch, 3bech, 3890h
                        dw      3560h, 3264h, 2f90h, 2ce4h, 2a60h, 27feh, 25c0h, 23a2h
                        dw      21a2h, 1fbeh, 1df6h, 1c48h, 1ab0h, 1932h, 17c8h, 1672h
                        dw      1530h, 13ffh, 12e0h, 11d1h, 10d1h, 0fdfh, 0efbh, 0e24h
                        dw      0d58h, 0c99h, 0be4h, 0b39h, 0a98h, 9ffh, 970h, 8e8h
                        dw      868h, 7efh, 77dh, 712h, 6ach, 64ch, 5f2h, 59ch
                        dw      54ch, 4ffh, 4b8h, 474h, 434h, 3f7h, 3beh, 389h
                        dw      356h, 326h, 2f9h, 2ceh, 2a6h, 27fh, 25ch, 23ah
                        dw      21ah, 1fbh, 1dfh, 1c4h, 1abh, 193h, 17ch, 167h
played_channel          db      1
note_shift              db      0
note_on                 db      0
note                    db      0
note_count              dw      0
unused_word             dw      0
song_position           dw      0
song_start              dw      0
event_kind              db      0
event_channel           db      0
ticks_to_wait           db      0
event_ignored           db      0
two_values              db      0
song_playing            db      3 dup (0)
sound_is_on             db      1
actions                 dw      tick
                        dw      play
                        dw      stop
                        dw      turn_sound_off
                        dw      turn_sound_on

; speaker:00f3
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

; speaker:010e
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
                         mov     al, es:[di + 4bh]
                         mov     played_channel[di], al
                         inc     di
                         cmp     di, 2
                         jne     play_1
                         pop     es
                         mov     note_on, 0
                         mov     note, 0
                         mov     unused_word, 0
                         mov     ticks_to_wait, 0
                         in      al, 61h
                         or      al, 3
                         out     61h, al
                         in      al, 61h
                         and     al, 0fch
                         out     61h, al
                         mov     al, 0b6h
                         out     43h, al
                         mov     ax, 2
                         out     42h, al
                         mov     al, ah
                         out     42h, al
                         mov     song_playing, 1
                         sti
                         ret
play                     endp

; speaker:0166
stop                     proc    near
                         cli
                         mov     song_playing, 0
                         in      al, 61h
                         and     al, 0fch
                         out     61h, al
                         sti
                         ret
stop                     endp

; speaker:0174
turn_sound_on            proc    near
                         cli
                         mov     sound_is_on, 1
                         sti
                         ret
turn_sound_on            endp

; speaker:017c
turn_sound_off           proc    near
                         cli
                         mov     sound_is_on, 0
                         in      al, 61h
                         and     al, 0fch
                         out     61h, al
                         sti
                         ret
turn_sound_off           endp

; speaker:018a
tick                     proc    near
                         cmp     song_playing, 1
                         je      tick_1
                         jmp     tick_14
tick_1:
                         mov     es, song_segment
                         mov     si, song_position
                         cmp     ticks_to_wait, 0
                         je      tick_2
                         dec     ticks_to_wait
                         jmp     tick_13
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
                         jmp     tick_11
tick_4:
                         cmp     al, 0fch
                         jne     tick_5
                         jmp     tick_15
tick_5:
                         mov     ah, al
                         and     ah, 0fh
                         mov     event_channel, ah
                         mov     ah, al
                         and     ah, 0f0h
                         mov     event_kind, ah
tick_6:
                         cmp     ah, 0e0h
                         jne     tick_7
                         mov     two_values, 1
                         mov     event_ignored, 1
                         inc     si
                         inc     si
                         jmp     tick_11
tick_7:
                         mov     event_ignored, 0
                         mov     two_values, 1
                         cmp     ah, 0c0h
                         jne     tick_8
                         mov     two_values, 0
                         inc     si
                         jmp     tick_11
tick_8:
                         cmp     ah, 90h
                         jne     tick_9
                         jmp     tick_17
tick_9:
                         cmp     ah, 80h
                         jne     tick_10
                         jmp     tick_21
tick_10:
                         inc     si
                         inc     si
                         mov     two_values, 1
                         mov     event_ignored, 1
                         jmp     tick_11
tick_11:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 0
                         jne     tick_12
                         jmp     tick_2
tick_12:
                         dec     al
                         mov     ticks_to_wait, al
                         jmp     tick_13
tick_13:
                         mov     song_position, si
tick_14:
                         ret
tick_15:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 80h
                         je      tick_16
                         mov     song_playing, 0
                         in      al, 61h
                         and     al, 0fch
                         out     61h, al
                         jmp     tick_14
tick_16:
                         mov     si, song_start
                         jmp     tick_2
tick_17:
                         mov     bl, es:[si + 1]
                         cmp     bl, 0
                         jne     tick_18
                         jmp     tick_21
tick_18:
                         xor     di, di
                         xor     cx, cx
                         mov     bl, es:[si]
                         inc     si
                         inc     si
                         mov     al, event_channel
                         cmp     al, played_channel
                         jne     tick_20
                         mov     note_on, 1
                         mov     note, bl
                         add     bl, note_shift
                         shl     bl, 1
                         xor     bh, bh
                         mov     bx, note_counts[bx]
                         mov     note_count, bx
                         cmp     sound_is_on, 1
                         je      tick_19
                         in      al, 61h
                         and     al, 0fch
                         out     61h, al
                         jmp     tick_11
tick_19:
                         in      al, 61h
                         or      al, 3
                         out     61h, al
                         mov     ax, bx
                         out     42h, al
                         mov     al, ah
                         out     42h, al
tick_20:
                         jmp     tick_11
tick_21:
                         xor     di, di
                         xor     cx, cx
                         mov     bl, es:[si]
                         inc     si
                         inc     si
                         mov     al, event_channel
                         cmp     al, played_channel
                         jne     tick_22
                         mov     note_on[di], 0
                         in      al, 61h
                         and     al, 0fch
                         out     61h, al
tick_22:
                         jmp     tick_11
                         ret
tick                     endp

_TEXT   ends
        end
