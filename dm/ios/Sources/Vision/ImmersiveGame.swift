// The game in the room: a Full Space whose layer the host draws the game into (dm/host/immersive_render.m, the code the Mac host also uses for a RemoteImmersiveSpace).
// A screen stands in front of the player with a picture for each eye made from the game's depth. The Play window stays, and the tray's Immersive button opens or closes the space
// (ModeOrnament); the Digital Crown closes it too. The Play window closes while the space is open and returns with it. Hold the Crown to recenter. DM_IMMERSIVE_SCREEN=<width m>,<distance m> sizes the screen.
import CompositorServices
import SwiftUI

@MainActor @Observable
final class ImmersiveState {
    static let shared = ImmersiveState()
    var open = false
}

private struct LayerConfiguration: CompositorLayerConfiguration {
    func makeConfiguration(capabilities: LayerRenderer.Capabilities, configuration: inout LayerRenderer.Configuration) {
        // layered: one texture of two layers, each eye's part of the lens map with it (immersive_render.m draws any of the three)
        let layouts = capabilities.supportedLayouts(options: [])
        configuration.layout = layouts.contains(.layered) ? .layered : layouts.contains(.dedicated) ? .dedicated : .shared
        configuration.isFoveationEnabled = capabilities.supportsFoveation
        configuration.depthFormat = .depth32Float
        if capabilities.supportedColorFormats(options: []).contains(.bgra8Unorm_srgb) { configuration.colorFormat = .bgra8Unorm_srgb }
    }
}

struct GameImmersiveSpace: Scene {
    @Environment(\.openWindow) private var openWindow
    @Environment(\.dismissWindow) private var dismissWindow

    var body: some Scene {
        ImmersiveSpace(id: SceneID.immersive) {
            CompositorLayer(configuration: LayerConfiguration()) { @MainActor layer in
                dm_immersive_render(layer, nil)   // the headset this app runs on: no device to name
                let state = ImmersiveState.shared
                state.open = true
                // The game is in the room, so the Play window goes: it would stand there as a second, flat copy. The game keeps its focus without it (DmVisionApp.swift
                // PlayWindow ignores the phases the window passes through while the space is open), and the window comes back when the space closes.
                dismissWindow(id: SceneID.play)
                Task { @MainActor in   // the layer is invalidated when the space closes, whoever closed it (the Digital Crown)
                    while layer.state != .invalidated { try? await Task.sleep(for: .milliseconds(250)) }
                    state.open = false
                    openWindow(id: SceneID.play)
                }
            }
        }
        .immersionStyle(selection: .constant(.full), in: .full)
    }
}
