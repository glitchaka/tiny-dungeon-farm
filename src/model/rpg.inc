; Class descriptors: name pointer, hit die, armor class, attack die, sprite ID.
; SRD 5.1 inspired single-character adaptation. STR/DEX/etc fixed for prototype.
section .data
%macro CLASS 5
 dq %1
 dd %2,%3,%4,%5
%endmacro
class_table:
 CLASS n_barb,12,13,12,96
 CLASS n_bard,8,13,8,85
 CLASS n_cleric,8,16,6,97
 CLASS n_druid,8,13,8,88
 CLASS n_fighter,10,17,8,96
 CLASS n_monk,8,15,4,85
 CLASS n_paladin,10,18,8,98
 CLASS n_ranger,10,14,8,98
 CLASS n_rogue,8,14,6,98
 CLASS n_sorc,6,12,10,86
 CLASS n_warlock,8,13,10,87
 CLASS n_wizard,6,12,10,84
n_barb db "Barbarian",0
n_bard db "Bard",0
n_cleric db "Cleric",0
n_druid db "Druid",0
n_fighter db "Fighter",0
n_monk db "Monk",0
n_paladin db "Paladin",0
n_ranger db "Ranger",0
n_rogue db "Rogue",0
n_sorc db "Sorcerer",0
n_warlock db "Warlock",0
n_wizard db "Wizard",0
xp_thresholds dd 0,300,900,2700,6500,14000,23000,34000,48000,64000,85000,100000,120000,140000,165000,195000,225000,265000,305000,355000
class_id dd 4
player_level dd 1
player_xp dd 0
player_hp dd 12
player_max_hp dd 12
enemy_hp dd 0
enemy_x dd 3
enemy_y dd 1
enemy_sprite dd 108
class_locked dd 0
ability_used dd 0
harvest_count dd 0
creation_active dd 0
equipped_item dd 4
enemy_ac dd 15
enemy_bonus dd 4
enemy_die dd 6
enemy_mod dd 2
enemy_xp dd 50
; sprite, HP, AC, attack bonus, die, modifier, XP, number of dice, ability scores STR DEX CON INT WIS CHA, CR*8
monster_table:
 dd 108,22,8,3,6,1,100,2,12,6,16,1,6,2,4
 dd 109,22,8,3,6,1,50,1,13,6,16,3,6,5,2
 dd 110,10,13,4,4,2,50,1,6,17,10,11,12,14,2
 dd 111,11,12,3,6,1,25,1,11,12,12,10,10,10,1
 dd 112,7,15,4,6,2,50,1,8,14,10,10,8,8,2
 dd 120,1,12,0,1,0,10,1,2,14,8,2,12,4,0
 dd 121,22,11,4,6,2,100,3,7,13,10,10,12,17,4
 dd 122,13,13,4,6,2,50,1,10,14,15,6,8,5,2
 dd 123,19,13,5,8,3,200,1,16,12,14,7,11,10,8
 dd 124,11,14,5,8,3,50,1,2,16,11,1,10,3,2
enemy_dice dd 1
enemy_kind dd 0
section .text
class_desc:
 mov eax,[class_id]
 imul eax,24
 lea rdx,[class_table]
 add rdx,rax
 ret
; Equipment rack changes the equipped loadout. Preserve level/XP and missing HP.
equip_next:
 mov ecx,[equipped_item]
 inc ecx
 cmp ecx,12
 jb equip_loadout
 xor ecx,ecx
equip_loadout:
 sub rsp,40
 mov [equipped_item],ecx
 mov [class_id],ecx
 call class_desc
 mov eax,[rdx+8]
 mov ecx,eax
 shr ecx,1
 add ecx,3
 mov r8d,[player_level]
 dec r8d
 imul ecx,r8d
 lea eax,[rax+rcx+2]
 mov ecx,[player_max_hp]
 sub ecx,[player_hp]
 mov [player_max_hp],eax
 sub eax,ecx
 cmp eax,1
 jge .hp
 mov eax,1
.hp:
 mov [player_hp],eax
 add rsp,40
 ret
proficiency:
 mov eax,[player_level]
 dec eax
 shr eax,2
 add eax,2
 ret
; ecx = die faces, eax = 1..faces
roll_die:
 sub rsp,40
 call random32
 xor edx,edx
 div ecx
 lea eax,[rdx+1]
 add rsp,40
 ret
; ecx = XP reward
award_xp:
 sub rsp,40
 add [player_xp],ecx
.loop:
 mov eax,[player_level]
 cmp eax,20
 jae .done
 lea rdx,[xp_thresholds]
 mov ecx,[rdx+rax*4]
 cmp [player_xp],ecx
 jb .done
 inc dword [player_level]
 call class_desc
 mov eax,[rdx+8]
 shr eax,1
 add eax,3
 add [player_max_hp],eax
 add [player_hp],eax
 jmp .loop
.done:
 add rsp,40
 ret
enemy_spawn:
 sub rsp,40
 call random32
 xor edx,edx
 mov ecx,10
 div ecx
 mov eax,edx
 mov [enemy_kind],eax
 imul eax,60
 lea rdx,[monster_table]
 add rdx,rax
 mov eax,[rdx]
 mov [enemy_sprite],eax
 mov eax,[rdx+4]
 mov [enemy_hp],eax
 mov eax,[rdx+8]
 mov [enemy_ac],eax
 mov eax,[rdx+12]
 mov [enemy_bonus],eax
 mov eax,[rdx+16]
 mov [enemy_die],eax
 mov eax,[rdx+20]
 mov [enemy_mod],eax
 mov eax,[rdx+24]
 mov [enemy_xp],eax
 mov eax,[rdx+28]
 mov [enemy_dice],eax
 mov eax,[dungeon+World.spawn_x]
 inc eax
 mov [enemy_x],eax
 mov eax,[dungeon+World.spawn_y]
 mov [enemy_y],eax
 mov dword [ability_used],0
  add rsp,40
 ret
; enemy adjacency, eax=1 if attack possible
enemy_near:
 xor eax,eax
 cmp dword [enemy_hp],0
 jle .done
 mov ecx,[player_x]
 sub ecx,[enemy_x]
 jns .x
 neg ecx
.x:
 mov edx,[player_y]
 sub edx,[enemy_y]
 jns .y
 neg edx
.y:
 add ecx,edx
 cmp ecx,1
 seta al
 xor eax,1
.done:
 ret
; Player attacks, then surviving enemy retaliates. Simplified turn-based encounter.
player_attack:
 sub rsp,72
 lea rax,[dungeon]
 cmp [active_world],rax
 jne .done
 call enemy_near
 test eax,eax
 jz .done
 call proficiency
 add eax,3
 mov [rsp+40],eax
 mov ecx,20
 call roll_die
 cmp eax,1
 je .retaliate
 cmp eax,20
 je .crit
 add eax,[rsp+40]
 cmp eax,[enemy_ac]
 jb .retaliate
 mov dword [rsp+44],1
 jmp .damage
.crit:
 mov dword [rsp+44],2
.damage:
 call class_desc
 mov ecx,[rdx+16]
 mov [rsp+48],ecx
 call roll_die
 mov [rsp+40],eax
 cmp dword [rsp+44],2
 jne .sum
 mov ecx,[rsp+48]
 call roll_die
 add [rsp+40],eax
.sum:
 mov eax,[rsp+40]
 add eax,3
 sub [enemy_hp],eax
 jg .retaliate
 mov ecx,[enemy_xp]
 call award_xp
 add dword [gold],5
 mov eax,[selected_crop]
 lea rdx,[seed_stock]
 add dword [rdx+rax*4],2
 jmp .done
.retaliate:
 mov ecx,20
 call roll_die
 cmp eax,1
 je .done
 cmp eax,20
 je .enemycrit
 add eax,[enemy_bonus]
 mov [rsp+40],eax
 call class_desc
 mov eax,[rsp+40]
 cmp eax,[rdx+12]
 jb .done
 mov dword [rsp+44],1
 jmp .enemyhit
.enemycrit:
 mov dword [rsp+44],2
.enemyhit:
 mov eax,[enemy_dice]
 imul eax,[rsp+44]
 mov [rsp+52],eax
 mov dword [rsp+40],0
.enemy_roll:
 mov ecx,[enemy_die]
 call roll_die
 add [rsp+40],eax
 dec dword [rsp+52]
 jnz .enemy_roll
.hurt:
 mov eax,[rsp+40]
 add eax,[enemy_mod]
 sub [player_hp],eax
 jg .done
 call farm_enter
 mov eax,[player_max_hp]
 mov [player_hp],eax
.done:
 add rsp,72
 ret
