section .text
; ecx = virtual key
controller_key:
 sub rsp,40
 cmp ecx,51h
 jne .not_q
 call crop_cycle
 jmp .done
.not_q:
 cmp ecx,52h
 jne .not_r
 call farm_sell
 jmp .done
.not_r:
 cmp ecx,20h
 jne .movement
 call player_attack
 jmp .done
.movement:
 cmp ecx,41h
 je .left
 cmp ecx,57h
 je .up
 cmp ecx,44h
 je .right
 cmp ecx,53h
 je .down
 cmp ecx,25h
 je .left
 cmp ecx,26h
 je .up
 cmp ecx,27h
 je .right
 cmp ecx,28h
 je .down
 cmp ecx,45h
 jne .done
 mov rcx,[active_world]
 mov rax,[rcx+World.vtable]
 call [rax+WorldMethods.interact]
 jmp .done
.left:
 mov ecx,-1
 xor edx,edx
 jmp .move
.right:
 mov ecx,1
 xor edx,edx
 jmp .move
.up:
 xor ecx,ecx
 mov edx,-1
 jmp .move
.down:
 xor ecx,ecx
 mov edx,1
.move:
 call player_move
.done:
 add rsp,40
 ret
