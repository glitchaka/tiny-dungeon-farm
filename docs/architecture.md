# Architecture
- Model owns tilemaps, player state, rules, and virtual world methods.
- Controller translates keyboard input to model commands.
- View reads model state and draws a software framebuffer.
- Platform owns window, message loop and GDI presentation.
- World objects use explicit method tables and shared layout. No C/C++ runtime.

Prototype: in-memory farm with soil and plant toggle, connected binary-tree maze regenerated on entry. No disk save, crop growth, combat, or asset loading yet.
