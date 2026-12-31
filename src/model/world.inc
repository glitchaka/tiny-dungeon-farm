section .data
align 8
farm_methods: dq farm_enter, farm_interact
dungeon_methods: dq dungeon_enter, dungeon_interact
farm: dq farm_methods, farm_tiles
 dd 2,2
dungeon: dq dungeon_methods, dungeon_tiles
 dd 2,2
active_world: dq farm
seed: dd 123456789
player_x: dd 2
player_y: dd 2
section .bss
farm_tiles: resb CELLS
crop_age: resb CELLS
dungeon_tiles: resb CELLS
section .text
; leaf functions, Windows x64 volatile registers only
random32:
 mov eax,[seed]
 mov edx,eax
 shl edx,13
 xor eax,edx
 mov edx,eax
 shr edx,17
 xor eax,edx
 mov edx,eax
 shl edx,5
 xor eax,edx
 mov [seed],eax
 ret

farm_init:
 lea r8,[farm_tiles]
 xor ecx,ecx
.loop:
 mov eax,ecx
 xor edx,edx
 mov r9d,MAP_W
 div r9d
 mov r10b,FLOOR
 test eax,eax
 jz .wall
 cmp eax,MAP_H-1
 je .wall
 test edx,edx
 jz .wall
 cmp edx,MAP_W-1
 je .wall
 cmp eax,5
 jb .store
 cmp eax,10
 ja .store
 cmp edx,5
 jb .store
 cmp edx,13
 ja .store
 test eax,1
 jz .store
 mov r10b,SOIL
 jmp .store
.wall:
 mov r10b,WALL
.store:
 mov [r8+rcx],r10b
 inc ecx
 cmp ecx,CELLS
 jb .loop
 mov byte [r8+2*MAP_W+2],EXIT_TILE
 mov byte [r8+5*MAP_W+20],WALL
 mov byte [r8+6*MAP_W+20],WALL
 mov byte [r8+7*MAP_W+20],WALL
 mov byte [r8+8*MAP_W+20],WALL
 mov byte [r8+5*MAP_W+21],WALL
 mov byte [r8+5*MAP_W+22],WALL
 mov byte [r8+5*MAP_W+23],WALL
 ret

; Six randomized rectangular rooms, one per sector (3 columns x 2 rows).
; Connect consecutive room centers with L-shaped corridors.
dungeon_generate:
 push rbx
 push rsi
 push rdi
 push r12
 push r13
 push r14
 push r15
 sub rsp,64
 lea rdi,[dungeon_tiles]
 mov ecx,CELLS
 mov al,WALL
 rep stosb
 xor ebx,ebx
.room:
 mov eax,ebx
 xor edx,edx
 mov ecx,3
 div ecx
 imul r12d,edx,9
 add r12d,2
 imul r13d,eax,7
 add r13d,2
 call random32
 and eax,1
 add r12d,eax
 call random32
 and eax,1
 add r13d,eax
 call random32
 and eax,3
 add eax,4
 mov r14d,eax
 call random32
 and eax,1
 add eax,4
 mov r15d,eax
 xor esi,esi
.ry:
 xor edi,edi
.rx:
 lea eax,[r13+rsi]
 imul eax,MAP_W
 add eax,r12d
 add eax,edi
 lea rdx,[dungeon_tiles]
 mov byte [rdx+rax],FLOOR
 inc edi
 cmp edi,r14d
 jb .rx
 inc esi
 cmp esi,r15d
 jb .ry
 mov eax,r14d
 shr eax,1
 add eax,r12d
 mov [rsp+32],eax
 mov eax,r15d
 shr eax,1
 add eax,r13d
 mov [rsp+36],eax
 test ebx,ebx
 jnz .connect
 mov eax,[rsp+32]
 mov [dungeon+World.spawn_x],eax
 mov eax,[rsp+36]
 mov [dungeon+World.spawn_y],eax
 jmp .remember
.connect:
 mov ecx,[rsp+40]
 mov edx,[rsp+44]
.h:
 mov eax,edx
 imul eax,MAP_W
 add eax,ecx
 lea r8,[dungeon_tiles]
 mov byte [r8+rax],FLOOR
 cmp ecx,[rsp+32]
 je .v
 jl .hr
 dec ecx
 jmp .h
.hr:
 inc ecx
 jmp .h
.v:
 mov eax,edx
 imul eax,MAP_W
 add eax,ecx
 mov byte [r8+rax],FLOOR
 cmp edx,[rsp+36]
 je .remember
 jl .vd
 dec edx
 jmp .v
.vd:
 inc edx
 jmp .v
.remember:
 mov eax,[rsp+32]
 mov [rsp+40],eax
 mov eax,[rsp+36]
 mov [rsp+44],eax
 inc ebx
 cmp ebx,6
 jb .room
 mov eax,[dungeon+World.spawn_y]
 imul eax,MAP_W
 add eax,[dungeon+World.spawn_x]
 lea rdx,[dungeon_tiles]
 mov byte [rdx+rax],EXIT_TILE
 add rsp,64
 pop r15
 pop r14
 pop r13
 pop r12
 pop rdi
 pop rsi
 pop rbx
 ret

farm_enter:
 lea rax,[farm]
 mov [active_world],rax
 mov dword [player_x],2
 mov dword [player_y],2
 ret
dungeon_enter:
 sub rsp,40
 call dungeon_generate
 call enemy_spawn
 lea rax,[dungeon]
 mov [active_world],rax
 mov eax,[dungeon+World.spawn_x]
 mov [player_x],eax
 mov eax,[dungeon+World.spawn_y]
 mov [player_y],eax
 add rsp,40
 ret

; eax = tile at current player position; rdx = address.
player_tile:
 mov eax,[player_y]
 imul eax,MAP_W
 add eax,[player_x]
 mov rdx,[active_world]
 mov rdx,[rdx+World.tiles]
 add rdx,rax
 movzx eax,byte [rdx]
 ret

farm_interact:
 sub rsp,40
 call player_tile
 cmp eax,EXIT_TILE
 je .enter
 cmp eax,SOIL
 je .plant
 cmp eax,CROP
 jne .done
 lea r8,[farm_tiles]
 mov r9,rdx
 sub r9,r8
 lea r8,[crop_age]
 cmp byte [r8+r9],12
 jb .done
 mov byte [r8+r9],0
 inc dword [harvest_count]
 mov byte [rdx],SOIL
 jmp .done
.plant:
 mov byte [rdx],CROP
 jmp .done
.enter:
 call dungeon_enter
.done:
 add rsp,40
 ret

dungeon_interact:
 sub rsp,40
 call player_tile
 cmp eax,EXIT_TILE
 jne .done
 call farm_enter
.done:
 add rsp,40
 ret

; ecx,edx = signed delta x,y. Reject wall/out of bounds.
player_move:
 add ecx,[player_x]
 add edx,[player_y]
 cmp ecx,MAP_W
 jae .done
 cmp edx,MAP_H
 jae .done
 imul eax,edx,MAP_W
 add eax,ecx
 mov r8,[active_world]
 mov r8,[r8+World.tiles]
 cmp byte [r8+rax],WALL
 je .done
 lea r9,[dungeon]
 cmp [active_world],r9
 jne .move_ok
 cmp dword [enemy_hp],0
 jle .move_ok
 cmp ecx,[enemy_x]
 jne .move_ok
 cmp edx,[enemy_y]
 je .done
.move_ok:
 mov [player_x],ecx
 mov [player_y],edx
 lea r8,[crop_age]
 lea r9,[farm_tiles]
 xor eax,eax
.grow:
 cmp byte [r9+rax],CROP
 jne .next_age
 cmp byte [r8+rax],12
 jae .next_age
 inc byte [r8+rax]
.next_age:
 inc eax
 cmp eax,CELLS
 jb .grow
.done:
 ret
