; Snapshot of the installed FNT files used by the GeoWrite-style font picker.
; Record: FontID word, 20-byte name, 1-byte special-preview flag, 9-byte padding.
; Momentaufnahme der installierten Schriftdateien (FONT und FONT_EURO)
; der verwendeten GeoWorks-Installation: je Schrift FontID, Name und
; Spezial-Flag fuer unlesbare Vorschau. Erzeugte Daten, von Hand nicht
; pflegen; bei anderer Installation neu erzeugen.
font_count equ 105
font_records:
 dw 0x1202
 db "Aero Extended       "
 db 0
 times 9 db 0
 dw 0x1609
 db "Alfredo Heavy       "
 db 0
 times 9 db 0
 dw 0xD00C
 db "Andromeda           "
 db 0
 times 9 db 0
 dw 0xCFD8
 db "Animals             "
 db 1
 times 9 db 0
 dw 0xCFDB
 db "ArchitextOneTyp     "
 db 0
 times 9 db 0
 dw 0x1602
 db "Army                "
 db 0
 times 9 db 0
 dw 0x160F
 db "Art Nouveau         "
 db 0
 times 9 db 0
 dw 0x120C
 db "Aubade              "
 db 0
 times 9 db 0
 dw 0x123D
 db "Aven                "
 db 0
 times 9 db 0
 dw 0x107E
 db "Barde               "
 db 0
 times 9 db 0
 dw 0xD016
 db "Bauhaus-Heavy-B     "
 db 0
 times 9 db 0
 dw 0xD017
 db "Bauhaus-Light-L     "
 db 0
 times 9 db 0
 dw 0xD018
 db "Bauhaus-Thin        "
 db 0
 times 9 db 0
 dw 0xD019
 db "Becker-Medium       "
 db 0
 times 9 db 0
 dw 0x0202
 db "Berkeley            "
 db 0
 times 9 db 0
 dw 0x0A00
 db "Bison               "
 db 0
 times 9 db 0
 dw 0xD01C
 db "BlackChancery       "
 db 0
 times 9 db 0
 dw 0xD01F
 db "Bodoni-Bold         "
 db 0
 times 9 db 0
 dw 0xD020
 db "Bodoni-Normal       "
 db 0
 times 9 db 0
 dw 0xD021
 db "Bodoni-Normal-I     "
 db 0
 times 9 db 0
 dw 0xD023
 db "Brush-Script-No     "
 db 0
 times 9 db 0
 dw 0xD001
 db "Cairo               "
 db 0
 times 9 db 0
 dw 0x1401
 db "Callalily           "
 db 0
 times 9 db 0
 dw 0x1601
 db "Canterbury          "
 db 0
 times 9 db 0
 dw 0xD028
 db "Carta-Thin          "
 db 0
 times 9 db 0
 dw 0x1606
 db "Cartoon             "
 db 0
 times 9 db 0
 dw 0xD024
 db "CASLONOPENFACE-     "
 db 0
 times 9 db 0
 dw 0xD02B
 db "Cavemann            "
 db 0
 times 9 db 0
 dw 0x1603
 db "Cimier              "
 db 0
 times 9 db 0
 dw 0x1605
 db "Circle Black        "
 db 0
 times 9 db 0
 dw 0xD02F
 db "Cloister_Black-     "
 db 0
 times 9 db 0
 dw 0xD102
 db "CocaCola            "
 db 0
 times 9 db 0
 dw 0x1604
 db "Cooperstown         "
 db 0
 times 9 db 0
 dw 0xD032
 db "Cottonwood-Thin     "
 db 0
 times 9 db 0
 dw 0x1001
 db "Cranbrook           "
 db 0
 times 9 db 0
 dw 0x1404
 db "Cursive             "
 db 0
 times 9 db 0
 dw 0xD09A
 db "dingbats-Thin       "
 db 0
 times 9 db 0
 dw 0x160B
 db "Dodge City          "
 db 0
 times 9 db 0
 dw 0xD00E
 db "EddaCaps            "
 db 0
 times 9 db 0
 dw 0x102B
 db "Elizabethian        "
 db 0
 times 9 db 0
 dw 0xD039
 db "Engraver-Light      "
 db 0
 times 9 db 0
 dw 0xD042
 db "FetteFraktur-Se     "
 db 0
 times 9 db 0
 dw 0x1637
 db "Flick Bold          "
 db 0
 times 9 db 0
 dw 0x1402
 db "Fuller Script       "
 db 0
 times 9 db 0
 dw 0x1419
 db "Funte               "
 db 0
 times 9 db 0
 dw 0x1657
 db "Galleria            "
 db 0
 times 9 db 0
 dw 0x1009
 db "Galopin             "
 db 0
 times 9 db 0
 dw 0x1033
 db "Greenville          "
 db 0
 times 9 db 0
 dw 0x1611
 db "Guinevere           "
 db 0
 times 9 db 0
 dw 0x1008
 db "Hastings            "
 db 0
 times 9 db 0
 dw 0x1017
 db "Holmes              "
 db 0
 times 9 db 0
 dw 0x1405
 db "Lara                "
 db 0
 times 9 db 0
 dw 0x0600
 db "LED                 "
 db 1
 times 9 db 0
 dw 0x1211
 db "Lewellyn            "
 db 0
 times 9 db 0
 dw 0xD061
 db "LibbyScript2        "
 db 0
 times 9 db 0
 dw 0x164A
 db "Liberty             "
 db 0
 times 9 db 0
 dw 0x160C
 db "Marquis             "
 db 0
 times 9 db 0
 dw 0x164C
 db "Matchbook           "
 db 0
 times 9 db 0
 dw 0xD06A
 db "Mystical-Thin       "
 db 0
 times 9 db 0
 dw 0x1006
 db "Occidental          "
 db 0
 times 9 db 0
 dw 0xD06F
 db "OldeWorld-Bold      "
 db 0
 times 9 db 0
 dw 0xD002
 db "OregonWet           "
 db 0
 times 9 db 0
 dw 0xD004
 db "Paganini            "
 db 0
 times 9 db 0
 dw 0xD071
 db "PCEire              "
 db 0
 times 9 db 0
 dw 0xD003
 db "PCRounders          "
 db 0
 times 9 db 0
 dw 0x1230
 db "Pedigree            "
 db 0
 times 9 db 0
 dw 0x1801
 db "Ping Pong           "
 db 0
 times 9 db 0
 dw 0x1235
 db "Pondeur             "
 db 0
 times 9 db 0
 dw 0xE147
 db "Postcrypt           "
 db 1
 times 9 db 0
 dw 0xFA00
 db "Printer 10cpi       "
 db 0
 times 9 db 0
 dw 0xFA01
 db "Printer 12cpi       "
 db 0
 times 9 db 0
 dw 0xFA03
 db "Printer 12cpi       "
 db 0
 times 9 db 0
 dw 0xFA02
 db "Printer 15cpi       "
 db 0
 times 9 db 0
 dw 0xFA04
 db "Printer 17cpi       "
 db 0
 times 9 db 0
 dw 0xFA05
 db "Printer 20cpi       "
 db 0
 times 9 db 0
 dw 0xF000
 db "Printr Serif        "
 db 0
 times 9 db 0
 dw 0xD012
 db "RansomNote          "
 db 0
 times 9 db 0
 dw 0xD072
 db "ReedFont            "
 db 0
 times 9 db 0
 dw 0xD04C
 db "ReliefDeco          "
 db 0
 times 9 db 0
 dw 0xD083
 db "Rothman             "
 db 0
 times 9 db 0
 dw 0xD080
 db "RSOswaldGrey        "
 db 0
 times 9 db 0
 dw 0xD011
 db "RSPhoenix           "
 db 0
 times 9 db 0
 dw 0xD081
 db "RSSlabface          "
 db 0
 times 9 db 0
 dw 0xD084
 db "SaintFrancis        "
 db 0
 times 9 db 0
 dw 0xD085
 db "Salter              "
 db 0
 times 9 db 0
 dw 0x1204
 db "Sather Gothic       "
 db 0
 times 9 db 0
 dw 0x1403
 db "Shattuck Avenue     "
 db 0
 times 9 db 0
 dw 0xE168
 db "Slogan              "
 db 0
 times 9 db 0
 dw 0xD08B
 db "SteelplateGothi     "
 db 0
 times 9 db 0
 dw 0xD00A
 db "Studio              "
 db 0
 times 9 db 0
 dw 0x1600
 db "Superb              "
 db 0
 times 9 db 0
 dw 0xD08C
 db "Tekton              "
 db 0
 times 9 db 0
 dw 0xD091
 db "ToulouseLautrec     "
 db 0
 times 9 db 0
 dw 0x1675
 db "Tubular             "
 db 0
 times 9 db 0
 dw 0xD093
 db "Umbra-Thin          "
 db 0
 times 9 db 0
 dw 0x0201
 db "University          "
 db 0
 times 9 db 0
 dw 0x1A00
 db "URW Mono            "
 db 0
 times 9 db 0
 dw 0x1000
 db "URW Roman           "
 db 0
 times 9 db 0
 dw 0x1200
 db "URW Sans            "
 db 0
 times 9 db 0
 dw 0x1800
 db "URW SymbolPS        "
 db 1
 times 9 db 0
 dw 0x160A
 db "Vagabond            "
 db 0
 times 9 db 0
 dw 0x1613
 db "Van der Rohe        "
 db 0
 times 9 db 0
 dw 0xD006
 db "Venus-Normal        "
 db 0
 times 9 db 0
 dw 0xD099
 db "ZaleskiCaps         "
 db 0
 times 9 db 0
 dw 0xD00F
 db "Zarrow              "
 db 0
 times 9 db 0

; Exact DOS .FNT filenames from this installation, in font_records order.
font_dos_names:
 db "AERO1202.FNT", "ALFR1609.FNT", "ANDROMED.FNT", "ANIMALS.FNT ", "ARCHITEX.FNT", "ARMY1602.FNT", "ART_160F.FNT", "AUBA120C.FNT"
 db "AVEN123D.FNT", "BARD107E.FNT", "BAUHAUS-.FNT", "BAUHAUS1.FNT", "BAUHAUS2.FNT", "BECKER-M.FNT", "BERKELEY.FNT", "BISON.FNT   "
 db "BLACKCHA.FNT", "BODONI-B.FNT", "BODONI-N.FNT", "BODONI-1.FNT", "BRUSH-SC.FNT", "CAIRO.FNT   ", "CALL1401.FNT", "CANT1601.FNT"
 db "CARTA-TH.FNT", "CART1606.FNT", "CASLONOP.FNT", "CAVEMANN.FNT", "CIMI1603.FNT", "CIRC1605.FNT", "CLOISTER.FNT", "COCACOLA.FNT"
 db "COOPER.FNT  ", "COTTONWO.FNT", "CENTURY_.FNT", "CURS1404.FNT", "DINGBATS.FNT", "DODG160B.FNT", "EDDACAPS.FNT", "ELIZ102B.FNT"
 db "ENGRAVER.FNT", "FETTEFRA.FNT", "FLIC1637.FNT", "FULL1402.FNT", "FUNT1419.FNT", "GALL1657.FNT", "GALO1009.FNT", "GREE1033.FNT"
 db "GUIN1611.FNT", "HAST1008.FNT", "HOLM1017.FNT", "LARA1405.FNT", "LED.FNT     ", "LEWE1211.FNT", "LIBBYSCR.FNT", "LIBE164A.FNT"
 db "MARQ160C.FNT", "MATC164C.FNT", "MYSTICAL.FNT", "OCCI1006.FNT", "OLDEWORL.FNT", "OREGONWE.FNT", "PAGANINI.FNT", "PCEIRE.FNT  "
 db "PCROUNDE.FNT", "PEDI1230.FNT", "PING1801.FNT", "POND1235.FNT", "POSTCRPP.FNT", "PR_10CPI.FNT", "PR_12CPI.FNT", "PR_16CPI.FNT"
 db "PR_15CPI.FNT", "PR_17CPI.FNT", "PR_20CPI.FNT", "PR_SERIF.FNT", "RANSOMNO.FNT", "REEDFONT.FNT", "RELIEFDE.FNT", "ROTHMAN.FNT "
 db "RSOSWALD.FNT", "RSPHOENI.FNT", "RSSLABFA.FNT", "SAINTFRA.FNT", "SALTER.FNT  ", "FGOTHIC.FNT ", "PARK_AVE.FNT", "SLOGAN.FNT  "
 db "STEELPLA.FNT", "STUDIO.FNT  ", "BROADWAY.FNT", "TEKTON.FNT  ", "TOULOUSE.FNT", "TUBU1675.FNT", "UMBRA-TH.FNT", "UNIVERSI.FNT"
 db "MONO.FNT    ", "ROMAN.FNT   ", "SANS.FNT    ", "SYMBOLPS.FNT", "VAGA160A.FNT", "VAN_1613.FNT", "VENUS-NO.FNT", "ZALESKIC.FNT"
 db "ZARROW.FNT  "
