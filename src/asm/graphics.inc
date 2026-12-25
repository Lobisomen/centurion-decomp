; Records of the graphics files, as in c/game.h: DrawTarget, Sprite and Font.

DrawTarget              struc
rows                    dw      ?               ; offsets of the rows
pixels                  dw      ?
pixels_at               dw      ?               ; their segment
across                  dw      ?
down                    dw      ?
clip_left               dw      ?
clip_top                dw      ?
clip_right              dw      ?
clip_bottom             dw      ?
DrawTarget              ends

Font_record             struc
letter_widths           dw      ?
letter_tops             dw      ?
letter_pixels           dw      ?
letter_height           db      ?
line_space              db      ?
letter_space            db      ?
letter_wide             db      ?
Font_record             ends
