extern GetModuleHandleA, ExitProcess, GetTickCount
extern GetSystemMetrics, ReleaseCapture, SendMessageA, FillRect, GetStockObject
extern RegisterClassExA, CreateWindowExA, ShowWindow, UpdateWindow
extern GetMessageA, TranslateMessage, DispatchMessageA, DefWindowProcA
extern PostQuitMessage, BeginPaint, EndPaint, InvalidateRect, GetClientRect
extern LoadCursorA, StretchDIBits, SetStretchBltMode, SetWindowTextA, wsprintfA, TextOutA, SetTextColor, SetBkMode, SetBkColor, lstrlenA
global start
section .data
class_name: db "TinyDungeonFarm",0
window_x: dd 0
menu_active: dd 1
menu_title: db "TINY DUNGEON FARM",0
menu_start: db "ENTER - Start game",0
menu_exit: db "ESC - Exit",0
menu_drag: db "Drag anywhere with the left mouse button",0
window_title: db "Tiny Dungeon Farm",0
hud_format: db "%s | Lv %d | HP %d/%d | XP %d | Day %d | Seeds %d | Produce %d | Gold %d",0
crop_format: db "%s: %d/%d days | Watered: %d | Q seed / E interact / R sell",0
help_text: db "WASD / arrows: move   E: interact   Space: attack   Esc: exit",0
help_len equ $-help_text-1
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
crop_text: resb 256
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
 call GetTickCount
 or eax,1
 mov [seed],eax
 call farm_init
 xor ecx,ecx
 call GetSystemMetrics
 sub eax,960
 sar eax,1
 mov [window_x],eax
 mov ecx,1
 call GetSystemMetrics
 sub eax,616
 sar eax,1
 mov [rsp+40],rax
 movsxd rax,dword [window_x]
 mov [rsp+32],rax
 xor ecx,ecx
 lea rdx,[class_name]
 lea r8,[window_title]
 mov r9d,80000000h
 mov qword [rsp+48],960
 mov qword [rsp+56],616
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
 cmp edx,201h
 je .drag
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
.drag:
 call ReleaseCapture
 mov rcx,[rsp+104]
 mov edx,0A1h
 mov r8d,2
 xor r9d,r9d
 call SendMessageA
 jmp .zero
.key:
 cmp r8d,27
 je .destroy
 cmp dword [menu_active],0
 je .game_key
 cmp r8d,13
 jne .zero
 mov dword [menu_active],0
 jmp .refresh
.game_key:
 mov ecx,r8d
 call controller_key
.refresh:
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
 mov rcx,[rsp+104]
 lea rdx,[rect]
 call GetClientRect
 mov ecx,4
 call GetStockObject
 mov r8,rax
 mov rcx,[rsp+112]
 lea rdx,[rect]
 call FillRect
 cmp dword [menu_active],0
 jne .menu
 call render_frame
 mov rcx,[rsp+112]
 mov edx,3
 call SetStretchBltMode
 mov rcx,[rsp+112]
 xor edx,edx
 xor r8d,r8d
 mov r9d,[rect+8]
 mov eax,[rect+12]
 sub eax,72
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
 call class_desc
 mov r8,[rdx]
 lea rcx,[hud_text]
 lea rdx,[hud_format]
 mov r9d,[player_level]
 mov eax,[player_hp]
 mov [rsp+32],rax
 mov eax,[player_max_hp]
 mov [rsp+40],rax
 mov eax,[player_xp]
 mov [rsp+48],rax
 mov eax,[farm_day]
 mov [rsp+56],rax
 mov r10d,[selected_crop]
 lea rax,[seed_stock]
 mov eax,[rax+r10*4]
 mov [rsp+64],rax
 lea rax,[produce_stock]
 mov eax,[rax+r10*4]
 mov [rsp+72],rax
 mov eax,[gold]
 mov [rsp+80],rax
 call wsprintfA
 mov [rsp+100],eax
 mov rcx,[rsp+112]
 mov edx,2
 call SetBkMode
 mov rcx,[rsp+112]
 xor edx,edx
 call SetBkColor
 mov rcx,[rsp+112]
 mov edx,00ffffffh
 call SetTextColor
 mov rcx,[rsp+112]
 mov edx,4
 mov r8d,[rect+12]
 sub r8d,72
 lea r9,[hud_text]
 mov eax,[rsp+100]
 mov [rsp+32],rax
 call TextOutA
 mov rcx,[rsp+112]
 mov edx,4
 mov r8d,[rect+12]
 sub r8d,54
 call crop_inspect
 mov [rsp+40],r9
 mov [rsp+32],r8
 mov r9d,edx
 lea rax,[crop_names]
 mov r8,[rax+rcx*8]
 lea rcx,[crop_text]
 lea rdx,[crop_format]
 call wsprintfA
 mov [rsp+32],rax
 mov rcx,[rsp+112]
 mov edx,4
 mov r8d,[rect+12]
 sub r8d,54
 lea r9,[crop_text]
 call TextOutA
 mov rcx,[farm_feedback]
 call lstrlenA
 mov [rsp+32],rax
 mov rcx,[rsp+112]
 mov edx,4
 mov r8d,[rect+12]
 sub r8d,36
 mov r9,[farm_feedback]
 call TextOutA
 lea rcx,[help_text]
 call lstrlenA
 mov [rsp+32],rax
 mov rcx,[rsp+112]
 mov edx,4
 mov r8d,[rect+12]
 sub r8d,18
 lea r9,[help_text]
 call TextOutA
 jmp .endpaint
.menu:
 mov rcx,[rsp+112]
 mov edx,1
 call SetBkMode
 mov rcx,[rsp+112]
 mov edx,00ffffffh
 call SetTextColor
 %macro MENU_LINE 2
 lea rcx,[%1]
 call lstrlenA
 mov [rsp+32],rax
 mov rcx,[rsp+112]
 mov edx,360
 mov r8d,%2
 lea r9,[%1]
 call TextOutA
 %endmacro
 MENU_LINE menu_title,220
 MENU_LINE menu_start,270
 MENU_LINE menu_exit,300
 MENU_LINE menu_drag,350
.endpaint:
 mov rcx,[rsp+104]
 lea rdx,[paint]
 call EndPaint
.zero:
 xor eax,eax
.return:
 add rsp,120
 ret
