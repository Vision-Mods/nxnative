// The harness exposes only the visionOS front's interface to Swift, as the app's bridging header does for those sources.
#import "vision_front.h"
#import <CompositorServices/CompositorServices.h>
void dm_immersive_render(cp_layer_renderer_t layer, NSObject *_Nullable device);   // dm/host/immersive.h; the harness has no headset to draw for
