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
player_x: dd 9
player_y: dd 7
farm_day: dd 1
seed_stock: dd 12
produce_stock: dd 0
gold: dd 20
farm_feedback: dq farm_msg_ready
farm_msg_ready: db "E: interact with tile",0
farm_msg_planted: db "Seed planted. E again to water.",0
farm_msg_water: db "Watered. Rest to advance the day.",0
farm_msg_harvest: db "Harvest collected in inventory.",0
farm_msg_empty: db "No seeds. Buy seeds at the store.",0
farm_msg_day: db "New day. Water crops again.",0
farm_layout:
 db 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
 db 1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1
 db 1,1,1,0,0,0,0,0,6,6,6,0,0,1,0,2,0,0,0,0,1,1,1,1,1,1,0,1,1,1
 db 1,1,1,0,1,0,0,0,6,6,6,0,0,0,0,5,0,0,0,0,1,0,6,0,0,1,0,1,1,1
 db 1,1,1,0,0,0,0,0,6,6,6,0,0,0,0,5,0,0,0,0,1,0,0,0,6,1,0,1,1,1
 db 1,1,1,0,0,1,0,0,6,6,6,0,0,0,0,5,0,0,0,0,1,1,0,0,1,1,0,1,1,1
 db 1,1,1,0,0,0,0,0,0,9,0,0,0,0,0,5,0,0,0,7,0,0,8,0,0,0,0,0,0,1
 db 1,0,0,0,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,0,0,1
 db 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,1
 db 1,0,0,0,0,3,3,3,3,3,3,3,0,0,0,5,0,0,0,0,0,0,0,0,0,0,1,0,0,1
 db 1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,5,0,0,0,3,3,3,3,3,3,0,0,0,0,1
 db 1,0,0,0,0,3,3,3,3,3,3,3,0,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,1
 db 1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,0,0,0,3,3,3,3,3,3,0,0,0,0,1
 db 1,1,1,1,0,3,3,3,3,3,3,3,0,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,1
 db 1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,5,0,1,0,3,3,3,3,3,3,0,1,0,0,1
 db 1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
 db 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
farm_art:
 db 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255
 db 255,15,15,255,255,255,4,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,15,15,255
 db 255,15,15,255,255,255,255,255,93,94,95,255,4,15,255,255,255,255,255,255,15,15,15,15,15,15,255,15,15,255
 db 255,15,15,255,15,255,255,255,105,106,107,255,255,255,255,254,255,255,4,255,15,255,120,255,255,15,255,15,15,255
 db 255,15,15,255,255,255,255,255,117,118,119,255,255,255,255,254,255,255,255,255,15,255,255,255,120,15,255,15,15,255
 db 255,15,15,255,255,15,255,4,114,127,116,255,255,255,255,254,255,255,255,255,15,15,255,255,15,15,255,15,15,255
 db 255,15,15,255,255,255,255,255,255,254,255,255,255,4,255,254,255,255,255,78,255,255,72,255,255,255,255,255,255,255
 db 255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255
 db 255,255,4,255,255,255,255,255,255,255,255,255,255,255,255,254,255,255,255,255,255,255,255,255,255,4,255,255,255,255
 db 255,255,255,255,255,48,49,49,49,49,49,50,255,255,255,254,255,255,255,255,255,255,255,255,255,255,15,255,255,255
 db 255,255,255,15,255,255,255,255,255,255,255,255,255,255,4,254,255,255,255,48,49,49,49,49,50,255,255,255,255,255
 db 255,255,255,255,255,48,49,49,49,49,49,50,255,255,255,254,255,255,255,255,4,255,255,255,255,255,255,255,255,255
 db 255,255,255,4,255,255,255,255,255,255,255,255,255,255,255,254,255,255,255,48,49,49,49,49,50,255,4,255,255,255
 db 255,15,15,15,255,48,49,49,49,49,49,50,255,255,255,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255
 db 255,15,15,15,255,255,255,255,255,255,255,255,255,255,255,254,255,15,255,48,49,49,49,49,50,255,15,255,255,255
 db 255,15,15,15,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,4,255,255,255,255,255,255,255,255
 db 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255
section .bss
farm_tiles: resb CELLS
crop_age: resb CELLS
crop_water: resb CELLS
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
 push rsi
 push rdi
 lea rsi,[farm_layout]
 lea rdi,[farm_tiles]
 mov ecx,CELLS
 rep movsb
 pop rdi
 pop rsi
 ret

; One day passes only by resting at the farmhouse doorstep.
farm_next_day:
 lea rax,[farm_msg_day]
 mov [farm_feedback],rax
 inc dword [farm_day]
 lea r8,[crop_age]
 lea r9,[crop_water]
 lea r10,[farm_tiles]
 xor eax,eax
.loop:
 cmp byte [r10+rax],CROP
 jne .next
 cmp byte [r9+rax],0
 je .next
 mov byte [r9+rax],0
 cmp byte [r8+rax],GROW_DAYS
 jae .next
 inc byte [r8+rax]
.next:
 inc eax
 cmp eax,CELLS
 jb .loop
 mov eax,[player_max_hp]
 mov [player_hp],eax
 ret

; Sample rectangular rooms anywhere on the map, reject overlap with existing
; floors, and connect accepted rooms. No predefined sectors.
; Each accepted room is connected to the preceding one, so all are reachable.
dungeon_generate:
 push rbx
 push rsi
 push rdi
 push r12
 push r13
 push r14
 push r15
 sub rsp,80
 lea rdi,[dungeon_tiles]
 mov ecx,CELLS
 mov al,WALL
 rep stosb
 xor ebx,ebx
 mov dword [rsp+48],120
 call random32
 and eax,3
 add eax,4
 mov [rsp+52],eax
.try:
 call random32
 and eax,3
 add eax,4
 mov r14d,eax
 call random32
 and eax,3
 add eax,4
 mov r15d,eax
 call random32
 xor edx,edx
 mov ecx,MAP_W-9
 div ecx
 lea r12d,[rdx+1]
 call random32
 xor edx,edx
 mov ecx,MAP_H-9
 div ecx
 lea r13d,[rdx+1]
 ; Test room and one-tile margin. Corridors also count as occupied.
 mov esi,-1
.check_y:
 mov edi,-1
.check_x:
 lea eax,[r13+rsi]
 imul eax,MAP_W
 add eax,r12d
 add eax,edi
 lea rdx,[dungeon_tiles]
 cmp byte [rdx+rax],WALL
 jne .reject
 inc edi
 cmp edi,r14d
 jle .check_x
 inc esi
 cmp esi,r15d
 jle .check_y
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
 lea r8,[dungeon_tiles]
.h:
 mov eax,edx
 imul eax,MAP_W
 add eax,ecx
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
 cmp ebx,[rsp+52]
 jae .finish
.reject:
 dec dword [rsp+48]
 jnz .try
.finish:
 mov eax,[dungeon+World.spawn_y]
 imul eax,MAP_W
 add eax,[dungeon+World.spawn_x]
 lea rdx,[dungeon_tiles]
 mov byte [rdx+rax],EXIT_TILE
 add rsp,80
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
 mov dword [player_x],15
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
 cmp eax,FARM_BED
 je .rest
 cmp eax,FARM_STORE
 je .buy
 cmp eax,FARM_EQUIPMENT
 je .equip
 cmp eax,SOIL
 je .plant
 cmp eax,CROP
 jne .done
 lea r8,[farm_tiles]
 mov r9,rdx
 sub r9,r8
 lea r8,[crop_age]
 cmp byte [r8+r9],GROW_DAYS
 jb .water
 mov byte [r8+r9],0
 lea r8,[crop_water]
 mov byte [r8+r9],0
 lea rax,[farm_msg_harvest]
 mov [farm_feedback],rax
 inc dword [harvest_count]
 inc dword [produce_stock]
 mov byte [rdx],SOIL
 jmp .done
.water:
 lea r8,[crop_water]
 mov byte [r8+r9],1
 lea rax,[farm_msg_water]
 mov [farm_feedback],rax
 jmp .done
.plant:
 cmp dword [seed_stock],0
 jne .has_seed
 lea rax,[farm_msg_empty]
 mov [farm_feedback],rax
 jmp .done
.has_seed:
 dec dword [seed_stock]
 lea rax,[farm_msg_planted]
 mov [farm_feedback],rax
 mov byte [rdx],CROP
 jmp .done
.buy:
 cmp dword [produce_stock],0
 je .seed
 dec dword [produce_stock]
 add dword [gold],5
 jmp .done
.seed:
 cmp dword [gold],2
 jb .done
 sub dword [gold],2
 inc dword [seed_stock]
 jmp .done
.equip:
 call equip_next
 jmp .done
.rest:
 call farm_next_day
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
 cmp byte [r8+rax],FARM_STRUCTURE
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
.done:
 ret
