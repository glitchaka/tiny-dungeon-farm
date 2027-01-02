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
 mov eax,0084C669h
 ; DIB is 00RRGGBB, palette grass is RGB 84 C6 69.
 jmp .clear
.dark:
 mov eax,0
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
  mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 movzx eax,byte [rsi+rax]
 lea rdx,[farm_art]
 mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 movzx ecx,byte [rdx+rax]
 cmp ecx,255
 je .farm_type
 cmp ecx,254
 jne .farm_sprite
 mov ecx,264
 jmp .farm_blit
.farm_sprite:
 add ecx,132
.farm_blit:
 mov edx,r12d
 mov r8d,r13d
 call blit_tile
.farm_type:
 mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 movzx eax,byte [rsi+rax]
 cmp eax,WALL
 je .next
 cmp eax,FARM_STRUCTURE
 jne .not_structure
 lea rdx,[farm_art]
 mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 cmp byte [rdx+rax],255
 jne .next
 ; Wooden rail from the original dungeon atlas, no tree walls.
 mov ecx,65
 cmp r12d,20
 je .rail_side
 cmp r12d,26
 jne .tile
.rail_side:
 cmp r13d,2
 je .rail_corner
 cmp r13d,5
 je .rail_corner
 mov ecx,67
 jmp .tile
.rail_corner:
 mov ecx,66
 jmp .tile
.not_structure:
 cmp eax,EXIT_TILE
 je .gate
 cmp eax,SOIL
 je .next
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
 mov eax,r13d
 imul eax,MAP_W
 add eax,r12d
 lea rdx,[crop_kind]
 movzx ecx,byte [rdx+rax]
 lea rdx,[crop_age]
 movzx r8d,byte [rdx+rax]
 lea rdx,[crop_days]
 movzx edx,byte [rdx+rcx]
 imul r8d,3
 mov eax,r8d
 mov r8d,edx
 xor edx,edx
 div r8d
 shl ecx,2
 add ecx,eax
 lea rdx,[crop_sprites]
 movzx ecx,byte [rdx+rcx]
 add ecx,132
 jmp .tile
.dungeon:
 mov ecx,48
 cmp eax,WALL
 jne .floor
 mov ecx,0
 cmp r13d,MAP_H-1
 jae .tile
 mov eax,r13d
 inc eax
 imul eax,MAP_W
 add eax,r12d
 cmp byte [rsi+rax],WALL
 je .tile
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
.finish:
 add rsp,32
 pop r13
 pop r12
 pop rdi
 pop rsi
 pop rbx
 ret
