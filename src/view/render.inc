section .data
align 4
bitmap_info:
 dd 40,WIDTH,-HEIGHT
 dw 1,32
 dd 0,WIDTH*HEIGHT*4,0,0,0,0
align 16
tile_pixels: incbin "build/tiles.bin"
section .bss
align 16
framebuffer: resd WIDTH*HEIGHT
section .text
; ecx tile index, edx tile x, r8d tile y. Alpha mask, native BGRA.
blit_tile:
 push rsi
 push rdi
 lea rsi,[tile_pixels]
 shl ecx,10
 add rsi,rcx
 imul eax,r8d,WIDTH*16
 shl edx,4
 add eax,edx
 lea rdi,[framebuffer]
 lea rdi,[rdi+rax*4]
 mov r9d,16
.row:
 mov r10d,16
.pixel:
 lodsd
 test eax,0FF000000h
 jz .skip
 mov [rdi],eax
.skip:
 add rdi,4
 dec r10d
 jnz .pixel
 add rdi,(WIDTH-16)*4
 dec r9d
 jnz .row
 pop rdi
 pop rsi
 ret
render_frame:
 push rbx
 push rsi
 push rdi
 push r12
 push r13
 sub rsp,32
 mov rbx,[active_world]
 mov rsi,[rbx+World.tiles]
 lea rax,[farm]
 cmp rbx,rax
 jne .dark
 mov eax,0
 jmp .clear
.dark:
 mov eax,0
.clear:
 lea rdi,[framebuffer]
 mov ecx,WIDTH*HEIGHT
 rep stosd
 cmp dword [creation_active],0
 jne .creation
 xor r13d,r13d
.y:
 xor r12d,r12d
.x:
 mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 movzx eax,byte [rsi+rax]
 lea rdx,[farm]
 cmp rbx,rdx
 jne .dungeon
 mov ecx,132+105
 mov edx,r12d
 mov r8d,r13d
 call blit_tile
 mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 movzx eax,byte [rsi+rax]
 cmp eax,WALL
 je .tree
 cmp eax,EXIT_TILE
 je .gate
 cmp eax,SOIL
 je .soil
 cmp eax,CROP
 je .crop
 jmp .next
.tree:
 mov ecx,132+15
 jmp .tile
.gate:
 mov ecx,38
 jmp .tile
.soil:
 mov ecx,132+0
 jmp .tile
.crop:
 mov ecx,132+0
 mov edx,r12d
 mov r8d,r13d
 call blit_tile
 mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 lea rdx,[crop_age]
 mov ecx,132+16
 cmp byte [rdx+rax],12
 jb .tile
 mov ecx,132+42
 jmp .tile
.dungeon:
 mov ecx,48
 cmp eax,WALL
 jne .floor
 mov ecx,14
 jmp .tile
.floor:
 cmp eax,EXIT_TILE
 jne .tile
 mov ecx,38
.tile:
 mov edx,r12d
 mov r8d,r13d
 call blit_tile
.next:
 inc r12d
 cmp r12d,MAP_W
 jb .x
 inc r13d
 cmp r13d,MAP_H
 jb .y
 lea rax,[dungeon]
 cmp rbx,rax
 jne .player
 cmp dword [enemy_hp],0
 jle .player
 mov ecx,[enemy_sprite]
 mov edx,[enemy_x]
 mov r8d,[enemy_y]
 call blit_tile
.player:
 call class_desc
 mov ecx,[rdx+20]
 mov edx,[player_x]
 mov r8d,[player_y]
 call blit_tile
 jmp .finish
.creation:
 xor r12d,r12d
.cards:
 mov eax,r12d
 imul eax,24
 lea rdx,[class_table]
 mov ecx,[rdx+rax+20]
 mov edx,r12d
 and edx,3
 imul edx,6
 add edx,5
 mov r8d,r12d
 shr r8d,2
 imul r8d,4
 add r8d,3
 call blit_tile
 cmp r12d,[class_id]
 jne .card_next
 mov ecx,60
 mov edx,r12d
 and edx,3
 imul edx,6
 add edx,5
 mov r8d,r12d
 shr r8d,2
 imul r8d,4
 add r8d,4
 call blit_tile
.card_next:
 inc r12d
 cmp r12d,12
 jb .cards
.finish:
 add rsp,32
 pop r13
 pop r12
 pop rdi
 pop rsi
 pop rbx
 ret
