// The game on a Vision Pro, drawn by this Mac (immersive_render.m, immersive_mac.swift): a screen in front of the player in a RemoteImmersiveSpace, with a picture for each eye made from
// the game's depth (dm/gfx/msl/stereo.metal). Window › Show on Apple Vision Pro opens and closes it (DM_IMMERSIVE=1: at launch); the Mac's window goes on showing the game
#pragma once
#include "immersive.h"
// The scene (immersive_mac.swift): adds the space to the app and asks the system to open it on a Vision Pro; the Window menu's item that opens or closes it. Main thread
void dm_immersive_scene_open(void);
void dm_immersive_menu(void);
// front_mac.m: start (the menu item, DM_IMMERSIVE) once the window and menu are up; whether DM_IMMERSIVE asked for the headset
void dm_immersive_start(void);
int dm_immersive_wanted(void);
