extern GetModuleHandleA, ExitProcess
extern RegisterClassExA, CreateWindowExA, ShowWindow, UpdateWindow
extern GetMessageA, TranslateMessage, DispatchMessageA, DefWindowProcA
extern PostQuitMessage, BeginPaint, EndPaint, InvalidateRect, GetClientRect
extern LoadCursorA, StretchDIBits, SetStretchBltMode, SetWindowTextA, wsprintfA
global start
section .data
class_name: db "TinyDungeonFarm",0
window_title: db "Choose class: Fighter | Left / Right | Enter to begin",0
hud_format: db "Tiny Dungeon Farm | %s | Lv %d | HP %d/%d | XP %d | Harvest %d",0
creation_format: db "Choose class: %s | Left / Right | Enter to begin",0
align 8
wc:
 dd 80,3
 dq wndproc
 dd 0,0
 dq 0,0,0,0,0,class_name,0
section .bss
align 8
msg: resb 48
paint: resb 72
rect: resd 4
hud_text: resb 256
section .text
start:
 sub rsp,104
 xor ecx,ecx
 call GetModuleHandleA
 mov [wc+24],rax
 xor ecx,ecx
 mov edx,32512
 call LoadCursorA
 mov [wc+40],rax
 lea rcx,[wc]
 call RegisterClassExA
 test ax,ax
 jz .fail
 call farm_init
 xor ecx,ecx
 lea rdx,[class_name]
 lea r8,[window_title]
 mov r9d,00CF0000h
 mov qword [rsp+32],80000000h
 mov qword [rsp+40],80000000h
 mov qword [rsp+48],980
 mov qword [rsp+56],600
 mov qword [rsp+64],0
 mov qword [rsp+72],0
 mov rax,[wc+24]
 mov [rsp+80],rax
 mov qword [rsp+88],0
 call CreateWindowExA
 test rax,rax
 jz .fail
 mov [rsp+96],rax
 mov rcx,rax
 mov edx,5
 call ShowWindow
 mov rcx,[rsp+96]
 call UpdateWindow
.loop:
 lea rcx,[msg]
 xor edx,edx
 xor r8d,r8d
 xor r9d,r9d
 call GetMessageA
 test eax,eax
 jle .exit
 lea rcx,[msg]
 call TranslateMessage
 lea rcx,[msg]
 call DispatchMessageA
 jmp .loop
.exit:
 xor ecx,ecx
 call ExitProcess
.fail:
 mov ecx,1
 call ExitProcess

wndproc:
 ; save HWND and HDC in stack locals, reserve outgoing argument space
 sub rsp,120
 mov [rsp+104],rcx
 cmp edx,2
 je .destroy
 cmp edx,100h
 je .key
 cmp edx,0Fh
 je .paint
 cmp edx,14h
 je .erase
 call DefWindowProcA
 jmp .return
.destroy:
 xor ecx,ecx
 call PostQuitMessage
 jmp .zero
.key:
 mov ecx,r8d
 call controller_key
 call class_desc
 mov r8,[rdx]
 lea rcx,[hud_text]
 lea rdx,[hud_format]
 cmp dword [creation_active],0
 je .hud
 lea rdx,[creation_format]
.hud:
 mov r9d,[player_level]
 mov eax,[player_hp]
 mov [rsp+32],rax
 mov eax,[player_max_hp]
 mov [rsp+40],rax
 mov eax,[player_xp]
 mov [rsp+48],rax
 mov eax,[harvest_count]
 mov [rsp+56],rax
 call wsprintfA
 mov rcx,[rsp+104]
 lea rdx,[hud_text]
 call SetWindowTextA
 mov rcx,[rsp+104]
 xor edx,edx
 xor r8d,r8d
 call InvalidateRect
 jmp .zero
.erase:
 mov eax,1
 jmp .return
.paint:
 mov rcx,[rsp+104]
 lea rdx,[paint]
 call BeginPaint
 mov [rsp+112],rax
 call render_frame
 mov rcx,[rsp+104]
 lea rdx,[rect]
 call GetClientRect
 mov rcx,[rsp+112]
 mov edx,3
 call SetStretchBltMode
 mov rcx,[rsp+112]
 xor edx,edx
 xor r8d,r8d
 mov r9d,[rect+8]
 mov eax,[rect+12]
 mov [rsp+32],rax
 mov qword [rsp+40],0
 mov qword [rsp+48],0
 mov qword [rsp+56],WIDTH
 mov qword [rsp+64],HEIGHT
 lea rax,[framebuffer]
 mov [rsp+72],rax
 lea rax,[bitmap_info]
 mov [rsp+80],rax
 mov qword [rsp+88],0
 mov qword [rsp+96],00CC0020h
 call StretchDIBits
 mov rcx,[rsp+104]
 lea rdx,[paint]
 call EndPaint
.zero:
 xor eax,eax
.return:
 add rsp,120
 ret
