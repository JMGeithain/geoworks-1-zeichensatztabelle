; SPDX-License-Identifier: Apache-2.0
; info.inc - "Info ueber Zeichensatz Tabelle", taken over from BeispielApp 2.4.
;
; The dialog is a real GenSummons (built by tools/postbuild.pl) that GeoWorks
; centres on the screen. It holds a GenView of fixed size INFO_W x INFO_H whose
; output is the process: name, version, JME logo, copyright and notes are
; painted here, every line centred with the Berkeley widths (berkwidth.inc).
; Below it the reply bar with "OK" (state 0x80 closes it, message 0x0C04).
; Closing: OK, Enter, space or ESC (OK moniker byte 0xFE = cancel button, as
; the Resource Editor sets it; plus MSG_META_KBD_CHAR below).
; The main view's output is the VisContent (vis_*), so every MSG_META_EXPOSED
; reaching the process comes from the info view.
;
; Kernel calls: GeodeGetResourceHandle 150, ObjMessage 169, GrCreateState 211,
;   GrDestroyState 212, GrApplyTranslation 310, GrDrawBitmap 326,
;   GrDrawText 330, GrFillRect 336, GrSetAreaColor 355, GrSetTextColor 359,
;   GrSetTextStyle 362, GrSetFont 366, GrGetWinBounds 440,
;   GrBeginUpdate 446, GrEndUpdate 447, ObjCallSuperNoLock 489

; Datei > Info ueber Zeichensatz Tabelle
; Info-Menuepunkt: echten GeoWorks-Dialog per Nachricht oeffnen lassen.
; GeoWorks zentriert ihn selbst; gemalt wird nur sein Inhalt hier.
menu_info:
 mov word [V_INFO],1
 mov ax,0x4197                    ; MSG_GEN_INTERACTION_INITIATE
 mov si,D_DLG
 call ui_call
 retf

; OK in the info dialog (closes itself via state 0x80)
; OK im Info-Dialog: der Dialog schliesst sich ueber seinen Zustand
; selbst, hier wird nur das Merkzeichen geloescht.
info_ok:
 mov word [V_INFO],0
 retf

; ESC closes the open info dialog
; Tastatur im Info-Dialog: ESC schliesst, alles andere geht an die
; Oberflaeche weiter (Enter fuer OK).
info_kbd_char:
 test dl,0x81                     ; release / shift keys: pass on
 jnz .pass
 cmp cl,0x1b                      ; ESC
 jne .pass
 cmp word [V_INFO],1
 jne .pass
 mov word [V_INFO],0
 mov ax,0x419a                    ; MSG_GEN_INTERACTION_DISMISS
 mov si,D_DLG
 call ui_call
 retf
.pass:
 mov di,PROCESS_CLASS
 KCALL 489
 retf

; AX message, SI chunk in the interface block
; Nachricht an ein Oberflaechen-Objekt senden: Handle holen, ObjMessage
; rufen, Register der Aufrufer retten.
ui_call:
 push bx
 push di
 push ax
 mov bx,UI_RES
 KCALL 150                        ; GeodeGetResourceHandle
 pop ax
 mov di,0x80c0
 KCALL 169                        ; ObjMessage (call)
 pop di
 pop bx
 ret

; Info-Ansicht neu zeichnen: Grafikzustand anlegen, Update beginnen,
; paint_info, Zustand freigeben. Jede Expose-Nachricht an den Prozess
; kommt von hier, weil die Hauptansicht der Oberflaeche gehoert.
info_exposed:
 mov di,cx
 KCALL 211                        ; GrCreateState
 KCALL 446                        ; GrBeginUpdate
 call info_bounds
 call paint_info
 KCALL 447                        ; GrEndUpdate
 KCALL 212                        ; GrDestroyState
 retf

; DI = gstate: size to V_FW/V_FH, origin on the visible corner
; Groesse der Info-Ansicht merken und den Ursprung auf die sichtbare
; Ecke legen, damit alle Zeilen relativ dazu zentriert werden koennen.
info_bounds:
 push di
 KCALL 440                        ; GrGetWinBounds
 pop di
 push ax
 push bx
 push cx
 push dx
 mov si,ax
 or si,bx
 jz .not
 mov dx,ax
 xor cx,cx
 xor ax,ax
 push di
 KCALL 310                        ; GrApplyTranslation
 pop di
.not:
 pop dx
 pop cx
 pop bx
 pop ax
 sub cx,ax
 sub dx,bx
 inc cx
 inc dx
 mov [V_FW],cx
 mov [V_FH],dx
 ret

; Everything centred, like "Info ueber FreeGEOS Test" / BeispielApp
; Info-Inhalt malen: graue Flaeche, Logo und alle Zeilen zentriert.
; Die Zentrierung rechnet mit den Berkeley-Breiten, weil Berkeley
; keine gleich breiten Zeichen hat.
paint_info:
 mov al,C_DLG
 call info_fill
 mov al,0
 call info_tcol
 mov ax,18
 call info_font
 mov si,s_name
 mov bx,8
 call center_cs
 mov ax,12
 call info_font
 mov si,s_ver
 mov bx,34
 call center_cs
 mov si,s_for
 mov bx,52
 call center_cs
 ; logo 72x72 centred
 mov ax,[V_FW]
 sub ax,72
 sar ax,1
 mov bx,76
 push di
 push ds
 push cs
 pop ds
 mov si,logo_bmp
 xor dx,dx                        ; no callback
 xor cx,cx
 KCALL 326                        ; GrDrawBitmap
 pop ds
 pop di
 mov si,s_copy
 mov bx,158
 call center_cs
 mov si,s_auth
 mov bx,176
 call center_cs
 mov si,s_lic
 mov bx,200
 call center_cs
 mov si,s_codes
 mov bx,218
 call center_cs
 mov ax,10
 call info_font
 mov si,s_build
 mov bx,242
 jmp center_cs

; AL = colour: fill the whole view
; Ganze Info-Flaeche in einer Farbe fuellen, als Grund fuer Logo und Text.
info_fill:
 push di
 xor ah,ah
 KCALL 355                        ; GrSetAreaColor
 pop di
 xor ax,ax
 xor bx,bx
 mov cx,[V_FW]
 mov dx,[V_FH]
 push di
 KCALL 336                        ; GrFillRect
 pop di
 ret

; Textfarbe fuer die Info-Zeilen setzen.
info_tcol:
 push di
 xor ah,ah
 KCALL 359                        ; GrSetTextColor
 pop di
 ret

; AX = point size (9, 10, 12, 14, 18), Berkeley, plain
; Berkeley in der verlangten Groesse einstellen und die passende
; Breitentabelle merken, damit center_cs richtig zentriert.
info_font:
 push di
 mov bx,bw9
 cmp ax,10
 jb .t
 mov bx,bw10
 cmp ax,12
 jb .t
 mov bx,bw12
 cmp ax,14
 jb .t
 mov bx,bw14
 cmp ax,18
 jb .t
 mov bx,bw18
.t:
 mov [V_WTAB],bx
 mov dx,ax
 mov cx,FONT_DEFAULT
 xor ah,ah
 KCALL 366                        ; GrSetFont
 pop di
 push di
 xor al,al
 mov ah,0xff
 KCALL 362                        ; GrSetTextStyle: all styles off
 pop di
 ret

; CS:SI NUL text, centred horizontally at line BX
; Nullterminierten Text mittig in der Info-Flaeche ausgeben: Breite aus
; der Tabelle summieren und um die halbe Breite versetzt starten.
center_cs:
 push bx
 xor dx,dx                        ; width in pixels
 push si
.w:
 mov al,[cs:si]
 or al,al
 jz .e
 inc si
 sub al,0x20
 jb .w
 xor ah,ah
 mov bx,ax
 add bx,[V_WTAB]
 mov al,[cs:bx]
 add dx,ax
 jmp .w
.e:
 pop si
 pop bx
 mov ax,[V_FW]
 sub ax,dx
 sar ax,1
 jns .x
 xor ax,ax
.x:
 push di
 push si
 push ds
 push cs
 pop ds
 xor cx,cx
 KCALL 330                        ; GrDrawText (NUL-terminated)
 pop ds
 pop si
 pop di
 ret

; Texts in the GEOS character set: 0x9A o-umlaut, 0x9F u-umlaut, 0xA9 (c)
; Texte des Info-Fensters im GEOS-Zeichensatz (0x9A oe, 0x9F ue,
; 0xA9 Copyright); die Buildkennung steht nur hier, nicht im Hauptfenster.
s_name:  db 'Zeichensatz Tabelle',0
s_ver:   db 'Version 1.0',0
s_for:   db 'f',0x9F,'r GeoWorks 1.*',0
s_copy:  db '2026 ',0xA9,' by M',0x9A,'llerjaner',0
s_auth:  db 'Johannes M',0x9A,'ller, Syhra',0
s_lic:   db 'Apache-Lizenz 2.0',0
s_codes: db 'GEOS-Zeichencodes 00 bis FF (kein Unicode)',0
s_build: db 'Build: 20261207-INFODLG7',0
