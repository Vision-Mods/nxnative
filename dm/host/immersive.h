// The game on a Vision Pro, drawn by immersive_render.m: a screen in front of the player with a picture for each eye made from the game's depth (dm/gfx/msl/stereo.metal).
// The Mac host draws it for a RemoteImmersiveSpace (immersive_mac.h); the visionOS app for its own ImmersiveSpace (dm/ios/Sources/Vision/ImmersiveGame.swift)
#pragma once
#include <TargetConditionals.h>
#if TARGET_OS_OSX || TARGET_OS_VISION
#ifdef __OBJC__
#import <CompositorServices/CompositorServices.h>
#import <ARKit/ARKit.h>
NS_ASSUME_NONNULL_BEGIN
#if TARGET_OS_VISION
typedef NSObject *dm_headset_t;   // ARKit has no device object on the headset itself: always nil there
#else
typedef ar_device_t dm_headset_t;
#endif
// From the scene (main thread): the layer the system made for the space, and the headset to take the head's pose from (nil in a space on the headset itself: its own session).
// Starts the render thread, which ends when the layer is invalidated
void dm_immersive_render(cp_layer_renderer_t layer, dm_headset_t _Nullable device);
NS_ASSUME_NONNULL_END
#import <Metal/Metal.h>
#include "../gfx/nvn/mtl_stereo.h"
NS_ASSUME_NONNULL_BEGIN
id<MTLBuffer> _Nullable dm_immersive_eyes(const mtl_stereo_frame *f, int measure, NSUInteger *w, NSUInteger *h);   // see immersive_render.m
NS_ASSUME_NONNULL_END
#endif
// The scene's reports: why the space did not open, or that it closed (main thread)
void dm_immersive_note(const char *_Nonnull what);
int dm_immersive_drawing(void);   // the headset is being drawn for
#endif
