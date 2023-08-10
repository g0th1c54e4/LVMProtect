APIInit proto C
Call_Entry proto C
share_info proto C
VMEntry proto C
VMDispatcher proto C
VMExit proto C
VMBegin proto C
VMCheckESP proto C

.CODE
StubEntry PROC

sub rsp, 28h
call APIInit
call CALL_ENTRY
add rsp, 28h
push qword ptr[share_info]
ret

StubEntry ENDP

VMEntry PROC
add rsp, 4h
ret
VMEntry ENDP

VMDispatcher PROC
add rsp, 4h
ret
VMDispatcher ENDP

VMExit PROC
add rsp, 4h
ret
VMExit ENDP


VMBegin PROC
add rsp, 4h
ret
VMBegin ENDP

VMCheckESP PROC
add rsp, 4h
ret
VMCheckESP ENDP

END