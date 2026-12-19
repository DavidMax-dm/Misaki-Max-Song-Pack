# SubCamera PoC

Standalone x64 DIVA Mod Loader diagnostic DLL for Project DIVA Mega39's+.

This renderer-only PoC hooks MM+'s ordinary 3D pass and records a second draw
of the four base scene queues into a persistent native MM+ offscreen target.
It copies the current renderer camera and moves eye and interest two world
units along camera-local right before rebuilding the camera matrices.

The result is intentionally not routed to a stage texture. In RenderDoc, find
the extra offscreen color/depth clears and ordinary draws immediately before
the original main ordinary-scene target bind. The target uses native format
IDs `6` (color) and `0x1B` (depth) at swap-chain dimensions.
