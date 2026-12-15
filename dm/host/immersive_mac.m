// The Mac host's side of the headset (immersive_mac.h): whether DM_IMMERSIVE asked for it, and its start once the window and menu are up. The drawing is immersive_render.m
#import <Cocoa/Cocoa.h>
#include "immersive_mac.h"
int dm_immersive_wanted(void) { const char *e = getenv("DM_IMMERSIVE"); return e && atoi(e); }
void dm_immersive_start(void) {
    dispatch_async(dispatch_get_main_queue(), ^{ dm_immersive_menu(); if (dm_immersive_wanted()) dm_immersive_scene_open(); });
}
