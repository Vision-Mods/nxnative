// visionOS target only. The iOS bridging header stays free of visionOS types; this one adds the vision front.
#import "DmIOS-Bridging-Header.h"
#import "vision_front.h"
#import "immersive.h"   // dm/host: the headset's renderer, shared with the Mac host (ImmersiveGame.swift)
