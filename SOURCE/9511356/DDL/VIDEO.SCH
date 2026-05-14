; ----

; ----

#schema CBS

#dictionary
	B_NO,		N, 5, ""
	B_NAME,		A, 8, ""
	B_ADDRESS,	A, 50, ""
	B_TEL,		A, 12, ""
	V_NO,		N, 6, ""
	V_TITLE,	A, 50, ""
	V_DUEFROM,	N, 4, ""
	V_DUETO,	N, 4, ""
#end dictionary

; ---- file specifications

#file BOLLOWER
        B_NO
        B_NAME
        B_ADDRESS
        B_TEL
#end file

#file TAPE
        V_NO
        V_TITLE
        V_DUEFROM
        V_DUETO
	B_NO
#end file

; ----- index specifications

#key BOLLOWER 	B_NO
#key TAPE     V_NO
#key TAPE     V_DUEFROM
#key TAPE     V_DUETO

#end schema CBS

