; Calls to the sound driver
; original: 0:072e-0759

DGROUP  group   _DATA
_DATA   segment word public 'DATA'
        assume  ds:DGROUP
        extrn   sound_present:word
        public  sound_driver, sound_driver_at
sound_driver            label   dword
                        dw      0
sound_driver_at         dw      0
_DATA   ends

_TEXT   segment word public 'CODE'
        assume  cs:_TEXT, ds:DGROUP, ss:DGROUP

        public  sound_start, sound_silence

; 0:072e - Start a sound that has been loaded; NULL = none.
sound                    = 4
sound_start              proc    near
                         push    bp
                         mov     bp, sp
                         push    cx
                         mov     ax, sound_present
                         or      ax, ax
                         je      sound_start_1
                         mov     cx, [bp + sound]
                         or      cx, cx
                         je      sound_start_1
                         mov     ah, 1
                         call    sound_driver
sound_start_1:
                         pop     cx
                         pop     bp
                         ret     2
sound_start              endp

; 0:074b
sound_silence            proc    near
                         mov     ax, sound_present
                         or      ax, ax
                         je      sound_silence_1
                         mov     ah, 2
                         call    sound_driver
sound_silence_1:
                         ret
sound_silence            endp

_TEXT   ends
        end
