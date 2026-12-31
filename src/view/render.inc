section .data
farm_palette: dd 00547538h,00333b2bh,00d6b45ah,00734c35h,0082bf40h
dungeon_palette: dd 00575b65h,00262b35h,00d6b45ah,00734c35h,0082bf40h
align 4
bitmap_info:
 dd 40,WIDTH,-HEIGHT
 dw 1,32
 dd 0,WIDTH*HEIGHT*4,0,0,0,0
section .bss
align 16
framebuffer: resd WIDTH*HEIGHT
section .text
; render the read-only model to a top-down 32-bit DIB
render_frame:
 push rbx
 push rsi
 push rdi
 push r12
 push r13
 mov rbx,[active_world]
 mov rsi,[rbx+World.tiles]
 lea r12,[farm_palette]
 lea rax,[farm]
 cmp rbx,rax
 je .palette
 lea r12,[dungeon_palette]
.palette:
 lea rdi,[framebuffer]
 xor r13d,r13d
.y:
 xor r10d,r10d
.x:
 mov eax,r13d
 shr eax,4
 imul eax,MAP_W
 mov ecx,r10d
 shr ecx,4
 add eax,ecx
 movzx eax,byte [rsi+rax]
 mov eax,[r12+rax*4]
 mov ecx,r10d
 shr ecx,4
 cmp ecx,[player_x]
 jne .pixel
 mov ecx,r13d
 shr ecx,4
 cmp ecx,[player_y]
 jne .pixel
 mov ecx,r10d
 and ecx,15
 cmp ecx,3
 jb .pixel
 cmp ecx,12
 ja .pixel
 mov ecx,r13d
 and ecx,15
 cmp ecx,3
 jb .pixel
 cmp ecx,12
 ja .pixel
 mov eax,00f4e6c6h
.pixel:
 stosd
 inc r10d
 cmp r10d,WIDTH
 jb .x
 inc r13d
 cmp r13d,HEIGHT
 jb .y
 pop r13
 pop r12
 pop rdi
 pop rsi
 pop rbx
 ret
