#pragma once

#include <cstdint>

namespace nr::graphics::ogl_smaa {

// Called when the first OpenGL drawable context is initialized and made current.
void on_context_init();

// Called when the last OpenGL drawable context is about to be destroyed.
void on_context_shutdown();

// Marks whether the primary 3D scene pass is active (excludes shadow/depth atlas, mirrors, and 2D UI).
void set_primary_scene_active(bool active);

// Captures the unjittered primary 3D viewport and column-major projection/modelview matrices.
void record_primary_camera(
    std::int32_t vp_x,
    std::int32_t vp_y,
    std::int32_t vp_w,
    std::int32_t vp_h,
    const float* unjittered_projection_col16,
    const float* unjittered_modelview_col16);

// Applies the current frame's SMAA T2x subpixel NDC jitter to the active GL_PROJECTION matrix.
// Caller must have GL_PROJECTION selected as the current matrix mode.
void apply_active_jitter_to_current_projection();

// Runs the 4-pass SMAA T2x + Reprojection pipeline on the primary 3D viewport and blits
// the resolved RGB result back to the default framebuffer (FBO 0).
void execute_postfx();

// Called right before SwapBuffers. Invalidates temporal history when a frame has no 3D scene pass.
void on_present();

} // namespace nr::graphics::ogl_smaa
