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
 ret

; Generate connected maze using a randomized binary-tree algorithm.
; Odd coordinates are rooms; connect each to north or west.
dungeon_generate:
 sub rsp,40
 lea r8,[dungeon_tiles]
 xor ecx,ecx
.fill:
 mov byte [r8+rcx],WALL
 inc ecx
 cmp ecx,CELLS
 jb .fill
 mov r10d,1
.row:
 mov r11d,1
.col:
 imul r9d,r10d,MAP_W
 add r9d,r11d
 mov byte [r8+r9],FLOOR
 cmp r10d,1
 jne .not_top
 cmp r11d,1
 je .next
 jmp .west
.not_top:
 cmp r11d,1
 je .north
 ; random32 clobbers eax,edx only.
 call random32
 test eax,1
 jz .north
.west:
 mov byte [r8+r9-1],FLOOR
 jmp .next
.north:
 mov byte [r8+r9-MAP_W],FLOOR
.next:
 add r11d,2
 cmp r11d,MAP_W-1
 jb .col
 add r10d,2
 cmp r10d,MAP_H-1
 jb .row
 mov byte [r8+MAP_W+1],EXIT_TILE
 add rsp,40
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
 mov dword [player_x],1
 mov dword [player_y],1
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
.done:
 ret
