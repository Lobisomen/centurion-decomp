; The sound driver for the AdLib card
; original: adlib:0000-097a

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:_TEXT

        public  driver_call, play, stop
        public  turn_sound_on, turn_sound_off, tick
        public  set_pitch, bend, set_instrument
        public  write_register, random_number, write_value
        public  reset

                        jmp     driver_call
                        jmp     play
                        jmp     stop
                        jmp     stop
                        jmp     stop
                        jmp     stop
song_segment            dw      0
note_pitches            dw      158h, 16ch, 182h, 199h, 1b1h, 1cbh, 1e6h, 203h
                        dw      222h, 242h, 265h, 289h, 558h, 56ch, 582h, 599h
                        dw      5b1h, 5cbh, 5e6h, 603h, 622h, 642h, 665h, 689h
                        dw      958h, 96ch, 982h, 999h, 9b1h, 9cbh, 9e6h, 0a03h
                        dw      0a22h, 0a42h, 0a65h, 0a89h, 0d58h, 0d6ch, 0d82h, 0d99h
                        dw      0db1h, 0dcbh, 0de6h, 0e03h, 0e22h, 0e42h, 0e65h, 0e89h
                        dw      1158h, 116ch, 1182h, 1199h, 11b1h, 11cbh, 11e6h, 1203h
                        dw      1222h, 1242h, 1265h, 1289h, 1558h, 156ch, 1582h, 1599h
                        dw      15b1h, 15cbh, 15e6h, 1603h, 1622h, 1642h, 1665h, 1689h
                        dw      1958h, 196ch, 1982h, 1999h, 19b1h, 19cbh, 19e6h, 1a03h
                        dw      1a22h, 1a42h, 1a65h, 1a89h, 1d58h, 1d6ch, 1d82h, 1d99h
                        dw      1db1h, 1dcbh, 1de6h, 1e03h, 1e22h, 1e42h, 1e65h, 1e89h
                        dw      0
reset_registers         db      8, 0bdh, 20h, 21h, 22h, 23h, 24h, 25h, 28h, 29h, 2ah, 2bh
                        db      2ch, 2dh, 30h, 31h, 32h, 33h, 34h, 35h, 60h, 61h, 62h, 63h
                        db      64h, 65h, 68h, 69h, 6ah, 6bh, 6ch, 6dh, 70h, 71h, 72h, 73h
                        db      74h, 75h, 80h, 81h, 82h, 83h, 84h, 85h, 88h, 89h, 8ah, 8bh
                        db      8ch, 8dh, 90h, 91h, 92h, 93h, 94h, 95h, 0a0h, 0a1h, 0a2h, 0a3h
                        db      0a4h, 0a5h, 0a6h, 0a7h, 0a8h, 0b0h, 0b1h, 0b2h, 0b3h, 0b4h, 0b5h, 0b6h
                        db      0b7h, 0b8h, 0c0h, 0c1h, 0c2h, 0c3h, 0c4h, 0c5h, 0c6h, 0c7h, 0c8h, 0e0h
                        db      0e1h, 0e2h, 0e3h, 0e4h, 0e5h, 0e8h, 0e9h, 0eah, 0ebh, 0ech, 0edh, 0f0h
                        db      0f1h, 0f2h, 0f3h, 0f4h, 0f5h
reset_values            db      40h, 41h, 42h, 43h, 44h, 45h, 48h, 49h, 4ah, 4bh, 4ch, 4dh
                        db      50h, 51h, 52h, 53h, 54h, 55h
random_seed             dw      563ah
instrument_numbers      db      0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0ah, 0bh
                        db      0ch, 0dh, 0eh, 0fh, 10h, 11h, 12h, 13h, 14h, 15h, 16h, 17h
instruments             label   word
                        db      0f7h, 1, 0d3h, 1, 0d3h, 1, 3, 2, 0dfh, 1, 0d3h, 1
                        db      0bbh, 1, 0bbh, 1, 0afh, 1, 9dh, 2, 65h, 2, 97h, 1
                        db      0c7h, 1, 0fdh, 2, 0fh, 2, 0a3h, 1, 7bh, 2, 0fdh, 2
                        db      0bfh, 2, 0b3h, 2, 91h, 2, 2fh, 2, 45h, 2, 0ebh, 1
                        db      32h, 9ah, 51h, 1bh, 61h, 0a5h, 0a2h, 3bh, 0ch, 0, 0, 0
                        db      21h, 9ch, 73h, 5ah, 21h, 9fh, 0fah, 1ah, 0ch, 0f4h, 0, 0
                        db      23h, 2eh, 0f2h, 25h, 32h, 28h, 0f2h, 0f5h, 0, 0e8h, 0, 1
                        db      2, 2bh, 0f5h, 75h, 21h, 9ch, 0f5h, 54h, 0, 0f4h, 0, 2
                        db      31h, 16h, 6eh, 13h, 0a3h, 21h, 6bh, 19h, 0ah, 0f4h, 1, 2
                        db      70h, 1ch, 71h, 3, 20h, 1dh, 64h, 37h, 0eh, 0f4h, 2, 2
                        db      70h, 1ch, 71h, 3, 20h, 1fh, 64h, 37h, 0eh, 0f4h, 2, 2
                        db      0, 3, 0f0h, 0f0h, 0, 1fh, 0f6h, 0f7h, 0eh, 0, 0, 0
                        db      0e0h, 55h, 77h, 3, 61h, 22h, 37h, 0fh, 0ah, 0f4h, 2, 0
                        db      31h, 1ch, 51h, 3, 61h, 9bh, 54h, 67h, 0eh, 0, 0, 0
                        db      0b1h, 1ch, 61h, 1fh, 61h, 0a1h, 92h, 1bh, 0eh, 0f4h, 0, 0
                        db      0f0h, 86h, 61h, 3, 71h, 23h, 0e3h, 2ch, 0ah, 0, 30h, 15h
                        db      0d5h, 19h, 71h, 9bh, 61h, 1bh, 0ch, 0, 7, 4fh, 0f2h, 60h
                        db      12h, 2ah, 0f2h, 72h, 8, 0, 0, 0, 1, 40h, 0f4h, 53h
                        db      8, 64h, 0f3h, 53h, 0, 0eeh, 0f2h, 4bh, 31h, 3, 0f4h, 21h
                        db      53h, 2ch, 4, 0e8h, 0, 0, 0e4h, 8ah, 0ffh, 0fh, 0e1h, 0a9h
                        db      0ffh, 0fh, 1, 0e8h, 1, 4fh, 0f1h, 50h, 1, 22h, 0e4h, 7ch
                        db      6, 0, 0e2h, 11h, 0aeh, 8fh, 61h, 28h, 85h, 2ah, 0eh, 0
                        db      0, 0, 0b0h, 86h, 61h, 3, 0f3h, 1fh, 0e3h, 2ch, 8, 0
                        db      21h, 18h, 63h, 4ch, 21h, 9dh, 0c5h, 0fh, 0ch, 0f4h, 0, 0
                        db      10h, 7, 0ffh, 31h, 1, 25h, 0ffh, 4, 0ah, 0, 62h, 0
                        db      0f0h, 0f5h, 0eh, 23h, 0f6h, 0f8h, 0eh, 0dch, 0, 0, 0f2h, 2bh
                        db      41h, 1bh, 0e0h, 1dh, 52h, 1bh, 0ch, 0, 0, 0, 32h, 44h
                        db      0f8h, 0ffh, 11h, 1fh, 0f5h, 7fh, 0eh, 0e2h, 5, 4eh, 0dch, 25h
                        db      1, 29h, 0fah, 15h, 0ah, 0ch, 0, 0, 7, 53h, 0dah, 25h
                        db      1, 27h, 0f9h, 15h, 0ah, 0, 0, 0, 4eh, 0, 0fch, 5
                        db      0ch, 24h, 0f9h, 0f8h, 0, 0, 6eh, 0, 75h, 5, 1, 22h
                        db      0f6h, 0f8h, 0eh, 0, 31h, 90h, 0f1h, 11h, 18h, 0a5h, 0d4h, 43h
                        db      8, 0e8h, 0e0h, 8dh, 0f4h, 1bh, 0e0h, 20h, 0f3h, 18h, 0ah, 0
                        db      0e0h, 0e8h, 0aeh, 8fh, 61h, 21h, 85h, 0ah, 0eh, 0, 31h, 1ch
                        db      41h, 0bh, 61h, 9dh, 92h, 3bh, 0eh, 0f4h, 0, 0, 0f2h, 84h
                        db      62h, 29h, 32h, 0a2h, 53h, 2ch, 0ah, 0e8h, 0f2h, 16h, 90h, 29h
                        db      0f2h, 22h, 61h, 2ch, 0ah, 0e8h, 0e0h, 8dh, 0f4h, 2bh, 0e0h, 1fh
                        db      0f3h, 48h, 8, 0, 31h, 45h, 0f3h, 23h, 33h, 25h, 43h, 9ch
                        db      6, 0e8h, 0, 0, 0a7h, 4ch, 0, 25h, 0c6h, 4fh, 0, 0
                        db      0, 0, 0a7h, 4ch, 0, 2bh, 0c6h, 4fh, 0, 0e8h, 4, 0
                        db      0f7h, 0b5h, 0ch
wave_1                  db      0, 1, 2, 8, 9, 0ah, 10h, 11h, 12h
wave_2                  db      3, 4, 5, 0bh, 0ch, 0dh, 13h, 14h, 15h
voice_channel           db      2, 2, 5, 1, 3, 2, 9, 9, 9
voice_on                db      9 dup (0)
voice_note              db      9 dup (0)
voice_shift             db      9 dup (0)
drum_notes              db      0, 0, 0, 0, 0, 36h, 2ah, 24h, 26h
drum_instruments        db      0, 0, 0, 0, 0, 49h, 17h, 0ch, 26h
first_instruments       db      0, 0, 0, 0, 0, 0ah, 12h, 10h, 17h
voice_level             db      9 dup (0)
voice_pitch_low         db      9 dup (0)
voice_pitch_high        db      9 dup (0)
voice_age               dw      9 dup (0)
song_position           dw      0
song_start              dw      0
event_kind              db      0
event_channel           db      0
ticks_to_wait           db      0
event_ignored           db      0
two_values              db      0
song_playing            db      0
key_down                db      0
oldest_voice            dw      0
bend_value              dw      0
octave_bits             db      0
unused_byte             db      5 dup (0)
sound_is_on             db      1
actions                 dw      tick
                        dw      play
                        dw      stop
                        dw      turn_sound_off
                        dw      turn_sound_on

; adlib:03e8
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

; adlib:0403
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
                         mov     al, es:[di + 22h]
                         mov     voice_channel[di], al
                         inc     di
                         cmp     di, 9
                         jne     play_1
                         pop     es
                         call    reset
                         xor     di, di
play_2:
                         mov     bx, di
                         shl     bx, 1
                         mov     voice_on[di], 0
                         mov     voice_note[di], 0
                         mov     voice_age[bx], 0
                         inc     di
                         cmp     di, 9
                         jne     play_2
                         xor     di, di
play_3:
                         cmp     voice_channel[di], 9
                         jne     play_4
                         mov     bl, first_instruments[di]
                         mov     cx, di
                         push    di
                         call    set_instrument
                         pop     di
play_4:
                         inc     di
                         cmp     di, 9
                         jne     play_3
                         mov     ticks_to_wait, 0
                         mov     unused_byte, 0
                         mov     song_playing, 1
                         sti
                         ret
play                     endp

; adlib:0470
stop                     proc    near
                         cli
                         mov     song_playing, 0
                         call    reset
                         sti
                         ret
stop                     endp

; adlib:047b
turn_sound_on            proc    near
                         cli
                         mov     sound_is_on, 1
                         sti
                         ret
turn_sound_on            endp

; adlib:0483
turn_sound_off           proc    near
                         cli
                         mov     sound_is_on, 0
                         xor     di, di
                         xor     cl, cl
turn_sound_off_1:
                         mov     dx, 388h
                         mov     al, 0b0h
                         add     al, cl
                         out     dx, al
                         call    write_value
                         inc     dx
                         xor     al, al
                         out     dx, al
                         call    write_value
                         inc     cl
                         inc     di
                         cmp     di, 9
                         jne     turn_sound_off_1
                         sti
                         ret
turn_sound_off           endp

; adlib:04a9
tick                     proc    near
                         cmp     song_playing, 1
                         je      tick_1
                         jmp     tick_19
tick_1:
                         mov     es, song_segment
                         mov     si, song_position
                         xor     di, di
tick_2:
                         mov     bx, di
                         shl     bx, 1
                         cmp     voice_on[di], 1
                         jne     tick_3
                         inc     voice_age[bx]
tick_3:
                         inc     di
                         cmp     di, 9
                         jne     tick_2
                         cmp     ticks_to_wait, 0
                         je      tick_4
                         dec     ticks_to_wait
                         jmp     tick_18
tick_4:
                         mov     al, es:[si]
                         inc     si
                         test    al, al
                         js      tick_6
                         mov     ah, event_kind
                         dec     si
                         cmp     event_ignored, 0
                         je      tick_8
                         inc     si
                         cmp     two_values, 0
                         je      tick_5
                         inc     si
tick_5:
                         jmp     tick_16
tick_6:
                         cmp     al, 0fch
                         jne     tick_7
                         jmp     tick_23
tick_7:
                         mov     ah, al
                         and     ah, 0fh
                         mov     event_channel, ah
                         mov     ah, al
                         and     ah, 0f0h
                         mov     event_kind, ah
tick_8:
                         cmp     ah, 0e0h
                         jne     tick_12
                         mov     two_values, 1
                         mov     dl, es:[si]
                         inc     si
                         mov     dh, es:[si]
                         inc     si
                         shr     dh, 1
                         jae     tick_9
                         or      dl, 80h
tick_9:
                         mov     bend_value, dx
                         mov     al, event_channel
                         xor     di, di
tick_10:
                         cmp     al, voice_channel[di]
                         jne     tick_11
                         cmp     voice_on[di], 1
                         jne     tick_11
                         mov     cx, di
                         push    di
                         call    bend
                         pop     di
tick_11:
                         inc     di
                         cmp     di, 9
                         jne     tick_10
                         jmp     tick_16
tick_12:
                         mov     event_ignored, 0
                         mov     two_values, 1
                         cmp     ah, 0c0h
                         jne     tick_13
                         mov     two_values, 0
                         jmp     tick_20
tick_13:
                         cmp     ah, 90h
                         jne     tick_14
                         jmp     tick_25
tick_14:
                         cmp     ah, 80h
                         jne     tick_15
                         jmp     tick_32
tick_15:
                         inc     si
                         inc     si
                         mov     two_values, 1
                         mov     event_ignored, 1
                         jmp     tick_16
tick_16:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 0
                         jne     tick_17
                         jmp     tick_4
tick_17:
                         dec     al
                         mov     ticks_to_wait, al
                         jmp     tick_18
tick_18:
                         mov     song_position, si
tick_19:
                         ret
tick_20:
                         xor     di, di
                         xor     cx, cx
                         mov     bl, es:[si]
                         inc     si
tick_21:
                         mov     al, event_channel
                         cmp     al, 9
                         je      tick_22
                         cmp     al, voice_channel[di]
                         jne     tick_22
                         mov     cx, di
                         push    di
                         push    bx
                         call    set_instrument
                         pop     bx
                         pop     di
tick_22:
                         inc     di
                         cmp     di, 9
                         jne     tick_21
                         jmp     tick_16
tick_23:
                         mov     al, es:[si]
                         inc     si
                         cmp     al, 80h
                         je      tick_24
                         mov     song_playing, 0
                         jmp     tick_19
tick_24:
                         mov     si, song_start
                         jmp     tick_4
tick_25:
                         mov     bl, es:[si + 1]
                         cmp     bl, 0
                         jne     tick_26
                         jmp     tick_32
tick_26:
                         xor     di, di
                         xor     cx, cx
                         mov     bl, es:[si]
                         inc     si
                         mov     ah, es:[si]
                         inc     si
                         mov     al, event_channel
                         cmp     al, 9
                         jne     tick_27
                         jmp     tick_37
tick_27:
                         cmp     al, voice_channel[di]
                         jne     tick_28
                         cmp     voice_on[di], 1
                         je      tick_28
                         mov     cx, di
                         push    di
                         mov     key_down, 20h
                         mov     voice_on[di], 1
                         mov     voice_note[di], bl
                         add     bl, voice_shift[di]
                         shl     bl, 1
                         xor     bh, bh
                         mov     bx, note_pitches[bx]
                         call    set_pitch
                         pop     di
                         jmp     tick_16
tick_28:
                         inc     di
                         cmp     di, 9
                         jne     tick_27
                         push    bx
                         xor     di, di
                         xor     dx, dx
                         mov     oldest_voice, 0ffffh
tick_29:
                         mov     bx, di
                         shl     bx, 1
                         cmp     al, voice_channel[di]
                         jne     tick_30
                         mov     cx, voice_age[bx]
                         cmp     dx, cx
                         jae     tick_30
                         mov     dx, cx
                         mov     oldest_voice, di
tick_30:
                         inc     di
                         cmp     di, 9
                         jne     tick_29
                         cmp     oldest_voice, 0ffffh
                         jne     tick_31
                         pop     bx
                         jmp     tick_16
tick_31:
                         mov     cx, oldest_voice
                         mov     di, cx
                         mov     bx, 0
                         mov     key_down, 0
                         call    set_pitch
                         mov     bx, di
                         shl     bx, 1
                         mov     voice_age[bx], 0
                         pop     bx
                         mov     key_down, 20h
                         mov     voice_on[di], 1
                         mov     voice_note[di], bl
                         add     bl, voice_shift[di]
                         shl     bl, 1
                         xor     bh, bh
                         mov     bx, note_pitches[bx]
                         call    set_pitch
                         jmp     tick_16
tick_32:
                         xor     di, di
                         xor     cx, cx
                         mov     bl, es:[si]
                         inc     si
                         inc     si
                         mov     al, event_channel
tick_33:
                         cmp     al, voice_channel[di]
                         jne     tick_36
                         cmp     voice_note[di], bl
                         jne     tick_36
                         mov     cx, di
                         push    di
                         mov     key_down, 0
                         mov     voice_on[di], 0
                         cmp     al, 9
                         jne     tick_34
                         mov     bl, drum_instruments[di]
                         jmp     tick_35
tick_34:
                         mov     bl, voice_note[di]
tick_35:
                         mov     voice_note[di], 0
                         add     bl, voice_shift[di]
                         shl     bl, 1
                         xor     bh, bh
                         mov     bx, note_pitches[bx]
                         shl     di, 1
                         mov     voice_age[di], 0
                         call    set_pitch
                         pop     di
                         jmp     tick_16
tick_36:
                         inc     di
                         cmp     di, 9
                         jne     tick_33
                         jmp     tick_16
tick_37:
                         cmp     al, voice_channel[di]
                         jne     tick_38
                         cmp     bl, drum_notes[di]
                         jne     tick_38
                         mov     cx, di
                         mov     key_down, 20h
                         mov     voice_on[di], 1
                         mov     voice_note[di], bl
                         mov     bl, drum_instruments[di]
                         shl     bl, 1
                         xor     bh, bh
                         mov     bx, note_pitches[bx]
                         call    set_pitch
                         jmp     tick_16
tick_38:
                         inc     di
                         cmp     di, 9
                         jne     tick_37
                         jmp     tick_16
tick                     endp

; adlib:073f
set_pitch                proc    near
                         cmp     sound_is_on, 1
                         je      set_pitch_1
                         mov     key_down, 0
set_pitch_1:
                         push    si
                         mov     si, cx
                         cmp     key_down, 0
                         je      set_pitch_2
                         mov     dx, 388h
                         mov     al, wave_2[si]
                         add     al, 40h
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, voice_level[si]
                         shr     ah, 1
                         shr     ah, 1
                         sub     al, ah
                         out     dx, al
                         call    write_register
set_pitch_2:
                         mov     dx, 388h
                         mov     al, 0a0h
                         add     al, cl
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, bl
                         out     dx, al
                         mov     voice_pitch_low[si], al
                         call    write_register
                         mov     dx, 388h
                         mov     al, 0b0h
                         add     al, cl
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, bh
                         or      al, key_down
                         out     dx, al
                         mov     voice_pitch_high[si], al
                         call    write_value
                         pop     si
                         ret
set_pitch                endp

; adlib:07a3
bend                     proc    near
                         push    ax
                         mov     al, voice_pitch_low[di]
                         mov     ah, voice_pitch_high[di]
                         mov     bl, ah
                         and     bl, 0fch
                         mov     octave_bits, bl
                         and     ah, 3
                         mov     dx, bend_value
                         mul     dx
                         mov     al, ah
                         mov     ah, dl
                         mov     dl, dh
                         push    cx
                         mov     cx, 5
bend_1:
                         shr     dl, 1
                         rcr     ax, 1
                         loop    bend_1
                         pop     cx
                         mov     bx, ax
                         mov     dx, 388h
                         mov     al, 0a0h
                         add     al, cl
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, bl
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, 0b0h
                         add     al, cl
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, bh
                         or      al, octave_bits
                         out     dx, al
                         call    write_value
                         pop     ax
                         ret
bend                     endp

; adlib:07fb
set_instrument           proc    near
                         xor     bh, bh
                         mov     di, bx
                         mov     bl, instrument_numbers[di]
                         shl     bl, 1
                         mov     di, bx
                         mov     di, instruments[di]
                         push    si
                         mov     si, cx
                         mov     dx, 388h
                         mov     al, wave_1[si]
                         add     al, 20h
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, wave_1[si]
                         add     al, 40h
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, wave_1[si]
                         add     al, 60h
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, wave_1[si]
                         add     al, 80h
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, wave_2[si]
                         add     al, 20h
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, wave_2[si]
                         add     al, 40h
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         mov     voice_level[si], al
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, wave_2[si]
                         add     al, 60h
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, wave_2[si]
                         add     al, 80h
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, 0c0h
                         add     al, cl
                         out     dx, al
                         call    write_value
                         inc     dx
                         inc     di
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         inc     di
                         mov     al, [di]
                         push    di
                         mov     di, cx
                         mov     voice_shift[di], al
                         pop     di
                         inc     di
                         mov     dx, 388h
                         mov     al, wave_1[si]
                         add     al, 0e0h
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         inc     di
                         mov     dx, 388h
                         mov     al, wave_2[si]
                         add     al, 0e0h
                         out     dx, al
                         call    write_value
                         inc     dx
                         mov     al, [di]
                         out     dx, al
                         call    write_register
                         pop     si
                         ret
set_instrument           endp

; adlib:0903
write_register           proc    near
                         mov     al, 20h
write_register_1:
                         dec     al
                         nop
                         jne     write_register_1
                         ret
write_register           endp

; adlib:090b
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

; adlib:0921
write_value              proc    near
                         mov     al, 0ch
write_value_1:
                         dec     al
                         nop
                         jne     write_value_1
                         ret
write_value              endp

; adlib:0929
reset                    proc    near
                         mov     dx, 388h
                         mov     al, 1
                         out     dx, al
                         call    write_register
                         inc     dx
                         mov     al, 20h
                         out     dx, al
                         call    write_register
                         mov     dx, 388h
                         mov     al, 4
                         out     dx, al
                         call    write_register
                         inc     dx
                         mov     al, 0e0h
                         out     dx, al
                         call    write_register
                         mov     si, 64h
reset_1:
                         mov     al, reset_registers[si]
                         mov     dx, 388h
                         out     dx, al
                         call    write_register
                         mov     al, 0
                         inc     dx
                         out     dx, al
                         call    write_register
                         dec     si
                         jns     reset_1
                         mov     si, 11h
reset_2:
                         mov     al, reset_values[si]
                         mov     dx, 388h
                         out     dx, al
                         call    write_register
                         mov     al, 3fh
                         inc     dx
                         out     dx, al
                         call    write_register
                         dec     si
                         jns     reset_2
                         ret
reset                    endp

_TEXT   ends
        end
