section .text
; ecx = virtual key
controller_key:
 sub rsp,40
 cmp dword [creation_active],0
 je .normal
 cmp ecx,25h
 je .prev_class
 cmp ecx,27h
 je .next_class
 cmp ecx,13
 jne .done
 mov dword [creation_active],0
 mov dword [class_locked],1
 jmp .done
.prev_class:
 mov ecx,[class_id]
 dec ecx
 jns .select
 mov ecx,11
 jmp .select
.next_class:
 mov ecx,[class_id]
 inc ecx
 cmp ecx,12
 jb .select
 xor ecx,ecx
.select:
 call class_select
 jmp .done
.normal:
 cmp ecx,20h
 jne .movement
 call player_attack
 jmp .done
.movement:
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
