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
 mov eax,005d8642h
 jmp .clear
.dark:
 mov eax,00252329h
.clear:
 lea rdi,[framebuffer]
 mov ecx,WIDTH*HEIGHT
 rep stosd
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
 mov ecx,31
 jmp .tile
.soil:
 mov ecx,132+51
 jmp .tile
.crop:
 mov ecx,132+51
 mov edx,r12d
 mov r8d,r13d
 call blit_tile
 mov ecx,132+42
 jmp .tile
.dungeon:
 mov ecx,38
 cmp eax,WALL
 jne .floor
 mov ecx,13
 jmp .tile
.floor:
 cmp eax,EXIT_TILE
 jne .tile
 mov ecx,31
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
 add rsp,32
 pop r13
 pop r12
 pop rdi
 pop rsi
 pop rbx
 ret
