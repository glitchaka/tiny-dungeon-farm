%define MAP_W 30
%define MAP_H 17
%define TILE 16
%define WIDTH (MAP_W*TILE)
%define HEIGHT (MAP_H*TILE)
%define CELLS (MAP_W*MAP_H)
%define FLOOR 0
%define WALL 1
%define EXIT_TILE 2
%define SOIL 3
%define CROP 4

; Object header: first field points to a method table.
struc World
 .vtable: resq 1
 .tiles: resq 1
 .spawn_x: resd 1
 .spawn_y: resd 1
endstruc
struc WorldMethods
 .enter: resq 1
 .interact: resq 1
endstruc

%define FARM_PATH 5
%define FARM_STRUCTURE 6
%define FARM_STORE 7
%define FARM_EQUIPMENT 8
%define FARM_BED 9
%define GROW_DAYS 3
