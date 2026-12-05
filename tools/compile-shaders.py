#!/usr/bin/env python3
"""Compile all OpenNR2003 SM 6.0 HLSL shaders to SPIR-V (Vulkan) and DXIL (DX12).

Outputs:
  - <out-dir>/<name>.spv   (SPIR-V binary, magic 0x07230203)
  - <out-dir>/<name>.dxil  (DXIL DXBC container, magic 'DXBC')
  - src/graphics/shaders/compiled_shaders.h
  - src/graphics/shaders/compiled_shaders.cpp
"""

from __future__ import annotations

import argparse
import glob
import os
import shutil
import struct
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import List, Optional

SPIRV_MAGIC = 0x07230203
DXBC_MAGIC = b"DXBC"


@dataclass(frozen=True)
class ShaderSpec:
    id_name: str
    filename: str
    entry: str
    profile: str
    source_note: str


SHADERS: List[ShaderSpec] = [
    # Recovered NR2003 Car Mega-Shader (VS_MAIN / PS_MAIN)
    ShaderSpec("CarMegaVS", "car_mega_vs.hlsl", "VSMain", "vs_6_0", "rend_dxg.dll @ 0x10095538"),
    ShaderSpec("CarMegaPS", "car_mega_ps.hlsl", "PSMain", "ps_6_0", "rend_dxg.dll @ 0x10096d50"),
    # Recovered NR2003 FX0 Environment Map
    ShaderSpec("Fx0EnvMapOnlyVS", "fx0_envmap_vs.hlsl", "VS_EMOnly_OnePass", "vs_6_0", "rend_dxg.dll @ 0x10097e58"),
    ShaderSpec("Fx0EnvMapOnlyPS", "fx0_envmap_ps.hlsl", "PS_EMOnly_OnePass", "ps_6_0", "rend_dxg.dll @ 0x10097e58 FFP"),
    ShaderSpec("Fx0EnvMapShinyVS", "fx0_envmap_vs.hlsl", "VS_EMAndShinyMap_OnePass", "vs_6_0", "rend_dxg.dll @ 0x10097e58"),
    ShaderSpec("Fx0EnvMapShinyPS", "fx0_envmap_ps.hlsl", "PS_EMAndShinyMap_OnePass", "ps_6_0", "rend_dxg.dll @ 0x10097e58 FFP"),
    # Recovered NR2003 FX1 Bump Environment Map (Track Specular Highlights)
    ShaderSpec("Fx1BumpEnvLumVS", "fx1_bumpenv_vs.hlsl", "VS_EMBMLum_OnePass", "vs_6_0", "rend_dxg.dll @ 0x100987b8"),
    ShaderSpec("Fx1BumpEnvLumPS", "fx1_bumpenv_ps.hlsl", "PS_EMBMLum_OnePass", "ps_6_0", "rend_dxg.dll @ 0x100987b8 EMBM"),
    ShaderSpec("Fx1BumpEnvNoLumVS", "fx1_bumpenv_vs.hlsl", "VS_EMBMNoLum_OnePass", "vs_6_0", "rend_dxg.dll @ 0x100987b8"),
    ShaderSpec("Fx1BumpEnvNoLumPS", "fx1_bumpenv_ps.hlsl", "PS_EMBMNoLum_OnePass", "ps_6_0", "rend_dxg.dll @ 0x100987b8 EMBM"),
    # Recovered NR2003 FX2 Dynamic Shadow-Atlas Lightmap Projection
    ShaderSpec("Fx2DynLightVS", "fx2_dynlight_vs.hlsl", "VS_DynLight", "vs_6_0", "rend_dxg.dll @ 0x10099018"),
    ShaderSpec("Fx2DynLightPS", "fx2_dynlight_ps.hlsl", "PS_DynLight", "ps_6_0", "rend_dxg.dll @ 0x10099018 FFP"),
    # Recovered NR2003 FX3 Shiny / Non-Shiny Base Lit Pass
    ShaderSpec("Fx3WithShinyVS", "fx3_shiny_vs.hlsl", "VS_WithShiny", "vs_6_0", "rend_dxg.dll @ 0x10099608"),
    ShaderSpec("Fx3NoShinyVS", "fx3_shiny_vs.hlsl", "VS_NoShiny", "vs_6_0", "rend_dxg.dll @ 0x10099608"),
    ShaderSpec("Fx3ShinyPS", "fx3_shiny_ps.hlsl", "PS_Shiny", "ps_6_0", "rend_dxg.dll @ 0x10099608 FFP"),
    # Recovered NR2003 Auxiliary Shadow-Volume Extrusion (VS_AUX)
    ShaderSpec("ShadowVolumeVS", "shadow_volume_vs.hlsl", "VSMain", "vs_6_0", "rend_dxg.dll @ 0x10099bb0"),
    ShaderSpec("ShadowVolumePS", "shadow_volume_ps.hlsl", "PSMain", "ps_6_0", "stencil shadow resolve"),
    # Universal DX12 / Vulkan FFP Replacements
    ShaderSpec("FfpWorldVS", "ffp_world_vs.hlsl", "VSMain", "vs_6_0", "FFP world/track/cockpit/sky/mirror"),
    ShaderSpec("FfpWorldPS", "ffp_world_ps.hlsl", "PSMain", "ps_6_0", "FFP world/track/cockpit/sky/mirror"),
    ShaderSpec("Ui2dVS", "ui_2d_vs.hlsl", "VSMain", "vs_6_0", "2D UI/font/cursor/darkening quad"),
    ShaderSpec("Ui2dPS", "ui_2d_ps.hlsl", "PSMain", "ps_6_0", "2D UI/font/cursor/darkening quad"),
    ShaderSpec("ParticleVS", "particle_vs.hlsl", "VSMain", "vs_6_0", "billboard smoke/sparks/fire"),
    ShaderSpec("ParticlePS", "particle_ps.hlsl", "PSMain", "ps_6_0", "billboard smoke/sparks/fire"),
    # Modern Graphics Extensions (XeGTAO, Real-Time Reflections, Volumetric Smoke)
    ShaderSpec("FullscreenVS", "fullscreen_vs.hlsl", "VSMain", "vs_6_0", "fullscreen triangle post-process"),
    ShaderSpec("XeGtaoPS", "xegtao_ps.hlsl", "PSMain", "ps_6_0", "XeGTAO horizon-angle ambient occlusion"),
    ShaderSpec("XeGtaoDenoisePS", "xegtao_denoise_ps.hlsl", "PSMain", "ps_6_0", "XeGTAO depth-aware bilateral denoise"),
    ShaderSpec("RtReflectPrefilterPS", "rt_reflect_prefilter_ps.hlsl", "PSMain", "ps_6_0", "real-time stereographic reflection prefilter"),
    ShaderSpec("RtReflectBlurPS", "rt_reflect_blur_ps.hlsl", "PSMain", "ps_6_0", "real-time reflection separable glossy blur"),
    ShaderSpec("VolumetricSmokeVS", "volumetric_smoke_vs.hlsl", "VSMain", "vs_6_0", "volumetric raymarched smoke billboard"),
    ShaderSpec("VolumetricSmokePS", "volumetric_smoke_ps.hlsl", "PSMain", "ps_6_0", "volumetric FBM/Beer-Lambert soft smoke"),
    # SMAA T2x + Reprojection (Moving) Anti-Aliasing
    ShaderSpec("SmaaEdgePS", "smaa_edge_ps.hlsl", "PSMain", "ps_6_0", "SMAA High color edge detection"),
    ShaderSpec("SmaaWeightPS", "smaa_weight_ps.hlsl", "PSMain", "ps_6_0", "SMAA High T2x blending weight calculation"),
    ShaderSpec("SmaaBlendPS", "smaa_blend_ps.hlsl", "PSMain", "ps_6_0", "SMAA neighborhood blending + velocity encode"),
    ShaderSpec("SmaaReprojectPS", "smaa_reproject_ps.hlsl", "PSMain", "ps_6_0", "SMAA T2x temporal reprojection resolve (moving)"),
]


def find_dxc(explicit: Optional[str], repo_root: Path) -> Path:
    if explicit:
        p = Path(explicit)
        if p.is_file():
            return p
        raise FileNotFoundError(f"Specified --dxc not found: {explicit}")

    env_dxc = os.environ.get("DXC_EXECUTABLE")
    if env_dxc and Path(env_dxc).is_file():
        return Path(env_dxc)

    # Prefer the repo-built DXC (compiled with -DENABLE_SPIRV_CODEGEN=ON)
    for local_dxc in (
        repo_root / "third_party" / "DirectXShaderCompiler" / "build" / "Release" / "bin" / "dxc.exe",
        repo_root / "third_party" / "DirectXShaderCompiler" / "build" / "bin" / "dxc.exe",
        repo_root / ".local" / "dxc-build" / "build" / "Release" / "bin" / "dxc.exe",
    ):
        if local_dxc.is_file():
            return local_dxc

    which_dxc = shutil.which("dxc")
    if which_dxc:
        return Path(which_dxc)

    # Search Vulkan SDK (ships DXC with SPIR-V enabled)
    for sdk_dxc in sorted(glob.glob(r"C:\VulkanSDK\*\Bin\dxc.exe"), reverse=True):
        return Path(sdk_dxc)

    # Fallback: Windows Kits 10 (note: may lack SPIR-V CodeGen)
    kits_root = Path(r"C:\Program Files (x86)\Windows Kits\10\bin")
    if kits_root.is_dir():
        candidates = sorted(
            kits_root.glob("10.*/x64/dxc.exe"),
            key=lambda p: [int(x) for x in p.parts[-3].split(".") if x.isdigit()],
            reverse=True,
        )
        if candidates:
            return candidates[0]

    raise FileNotFoundError(
        "Could not locate dxc executable with SPIR-V support. Build .local/dxc-build "
        "target 'dxc', install Vulkan SDK, or pass --dxc /path/to/dxc."
    )


def run_dxc(dxc: Path, args: List[str]) -> None:
    cmd = [str(dxc)] + args
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode != 0:
        sys.stderr.write(f"DXC failed ({proc.returncode}): {' '.join(cmd)}\n")
        if proc.stdout:
            sys.stderr.write(proc.stdout + "\n")
        if proc.stderr:
            sys.stderr.write(proc.stderr + "\n")
        raise RuntimeError(f"Shader compilation failed: {' '.join(cmd)}")


def format_u32_array(data: bytes) -> str:
    if len(data) % 4 != 0:
        raise ValueError(f"SPIR-V byte length {len(data)} is not a multiple of 4")
    words = struct.unpack(f"<{len(data) // 4}I", data)
    lines = []
    for i in range(0, len(words), 8):
        chunk = ", ".join(f"0x{w:08x}u" for w in words[i : i + 8])
        lines.append(f"    {chunk},")
    return "\n".join(lines)


def format_u8_array(data: bytes) -> str:
    lines = []
    for i in range(0, len(data), 16):
        chunk = ", ".join(f"0x{b:02x}" for b in data[i : i + 16])
        lines.append(f"    {chunk},")
    return "\n".join(lines)


def generate_cpp(
    shader_dir: Path,
    compiled: List[tuple[ShaderSpec, bytes, bytes]],
    header_path: Path,
    source_path: Path,
) -> None:
    enum_entries = "\n".join(
        f"    {spec.id_name}, // {spec.filename}::{spec.entry} ({spec.source_note})"
        for spec, _, _ in compiled
    )

    header_text = f"""// Auto-generated by tools/compile-shaders.py — DO NOT EDIT MANUALLY.
// Contains embedded SM 6.0 SPIR-V (Vulkan 1.2) and DXIL (Direct3D 12) shader blobs.
//
// Vulkan note: Shaders use standard D3D clip-space Y; configure Vulkan viewports
// with negative height (VK_KHR_maintenance1 / Vulkan 1.1+) so DX12 and Vulkan
// share identical NDC and triangle winding order.

#pragma once

#include <cstddef>
#include <cstdint>

namespace nr::graphics::shaders {{

enum class ShaderId : std::uint32_t {{
{enum_entries}
    Count
}};

struct CompiledShaderBlob {{
    ShaderId id;
    const char* name;
    const char* entry_point;
    bool is_vertex;
    const std::uint32_t* spirv_words;
    std::size_t spirv_word_count;
    const std::uint8_t* dxil_bytes;
    std::size_t dxil_byte_count;
}};

const CompiledShaderBlob& get_compiled_shader(ShaderId id) noexcept;
const CompiledShaderBlob* find_compiled_shader(const char* name) noexcept;
std::size_t get_compiled_shader_count() noexcept;

}} // namespace nr::graphics::shaders
"""

    arrays_code: List[str] = []
    table_entries: List[str] = []
    for spec, spv_bytes, dxil_bytes in compiled:
        sym = spec.id_name
        is_vs = "true" if spec.profile.startswith("vs_") else "false"
        arrays_code.append(
            f"static const std::uint32_t k_{sym}_spirv[{len(spv_bytes) // 4}] = {{\n"
            f"{format_u32_array(spv_bytes)}\n"
            f"}};\n"
        )
        arrays_code.append(
            f"static const std::uint8_t k_{sym}_dxil[{len(dxil_bytes)}] = {{\n"
            f"{format_u8_array(dxil_bytes)}\n"
            f"}};\n"
        )
        table_entries.append(
            f'    {{ ShaderId::{sym}, "{sym}", "{spec.entry}", {is_vs}, '
            f"k_{sym}_spirv, {len(spv_bytes) // 4}u, k_{sym}_dxil, {len(dxil_bytes)}u }},"
        )

    source_text = f"""// Auto-generated by tools/compile-shaders.py — DO NOT EDIT MANUALLY.

#include "compiled_shaders.h"

#include <cstring>

namespace nr::graphics::shaders {{

namespace {{

{chr(10).join(arrays_code)}
static const CompiledShaderBlob k_shader_table[static_cast<std::size_t>(ShaderId::Count)] = {{
{chr(10).join(table_entries)}
}};

}} // namespace

const CompiledShaderBlob& get_compiled_shader(ShaderId id) noexcept {{
    const auto idx = static_cast<std::size_t>(id);
    if (idx < static_cast<std::size_t>(ShaderId::Count)) {{
        return k_shader_table[idx];
    }}
    return k_shader_table[0];
}}

const CompiledShaderBlob* find_compiled_shader(const char* name) noexcept {{
    if (!name) return nullptr;
    for (std::size_t i = 0; i < static_cast<std::size_t>(ShaderId::Count); ++i) {{
        if (std::strcmp(k_shader_table[i].name, name) == 0) {{
            return &k_shader_table[i];
        }}
    }}
    return nullptr;
}}

std::size_t get_compiled_shader_count() noexcept {{
    return static_cast<std::size_t>(ShaderId::Count);
}}

}} // namespace nr::graphics::shaders
"""

    header_path.write_text(header_text, encoding="utf-8", newline="\n")
    source_path.write_text(source_text, encoding="utf-8", newline="\n")


def main() -> int:
    repo_root = Path(__file__).resolve().parent.parent
    parser = argparse.ArgumentParser(description="Compile OpenNR2003 HLSL shaders to SPIR-V and DXIL.")
    parser.add_argument("--dxc", default=None, help="Path to dxc executable")
    parser.add_argument(
        "--shader-dir",
        default=str(repo_root / "src" / "graphics" / "shaders"),
        help="Directory containing .hlsl sources",
    )
    parser.add_argument(
        "--out-dir",
        default=str(repo_root / "src" / "graphics" / "shaders" / "bin"),
        help="Output directory for .spv and .dxil binaries",
    )
    parser.add_argument(
        "--emit-cpp",
        action="store_true",
        default=True,
        help="Emit compiled_shaders.h and compiled_shaders.cpp",
    )
    args = parser.parse_args()

    dxc = find_dxc(args.dxc, repo_root)
    shader_dir = Path(args.shader_dir)
    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    print(f"Using DXC: {dxc}")
    print(f"Compiling {len(SHADERS)} shaders from {shader_dir} -> {out_dir}")
    print(f"{'Shader':<20} {'Profile':<8} {'SPIR-V (B)':>10} {'DXIL (B)':>10}  Status")
    print("-" * 66)

    compiled: List[tuple[ShaderSpec, bytes, bytes]] = []
    total_spv = 0
    total_dxil = 0

    for spec in SHADERS:
        src_path = shader_dir / spec.filename
        if not src_path.is_file():
            raise FileNotFoundError(f"Missing shader source: {src_path}")

        spv_path = out_dir / f"{spec.id_name}.spv"
        dxil_path = out_dir / f"{spec.id_name}.dxil"

        # 1. Compile to SPIR-V (Vulkan 1.2)
        run_dxc(
            dxc,
            [
                "-spirv",
                "-fspv-target-env=vulkan1.2",
                "-T",
                spec.profile,
                "-E",
                spec.entry,
                "-O3",
                "-I",
                str(shader_dir),
                "-Fo",
                str(spv_path),
                str(src_path),
            ],
        )

        # 2. Compile to DXIL (Direct3D 12 SM 6.0)
        run_dxc(
            dxc,
            [
                "-T",
                spec.profile,
                "-E",
                spec.entry,
                "-O3",
                "-I",
                str(shader_dir),
                "-Fo",
                str(dxil_path),
                str(src_path),
            ],
        )

        spv_bytes = spv_path.read_bytes()
        dxil_bytes = dxil_path.read_bytes()

        # Verify SPIR-V magic (0x07230203) and 4-byte alignment
        if len(spv_bytes) < 20 or len(spv_bytes) % 4 != 0:
            raise RuntimeError(f"Invalid SPIR-V size for {spec.id_name}: {len(spv_bytes)}")
        spv_magic = struct.unpack_from("<I", spv_bytes, 0)[0]
        if spv_magic != SPIRV_MAGIC:
            raise RuntimeError(
                f"Invalid SPIR-V magic for {spec.id_name}: 0x{spv_magic:08x} != 0x{SPIRV_MAGIC:08x}"
            )

        # Verify DXIL DXBC magic ('DXBC')
        if len(dxil_bytes) < 32 or dxil_bytes[:4] != DXBC_MAGIC:
            raise RuntimeError(f"Invalid DXIL magic for {spec.id_name}: {dxil_bytes[:4]!r}")

        total_spv += len(spv_bytes)
        total_dxil += len(dxil_bytes)
        compiled.append((spec, spv_bytes, dxil_bytes))
        print(f"{spec.id_name:<20} {spec.profile:<8} {len(spv_bytes):>10} {len(dxil_bytes):>10}  OK (SPIR-V + DXBC)")

    print("-" * 66)
    print(f"{'TOTAL':<20} {len(compiled):<8} {total_spv:>10} {total_dxil:>10}  ALL VERIFIED")

    if args.emit_cpp:
        header_path = shader_dir / "compiled_shaders.h"
        source_path = shader_dir / "compiled_shaders.cpp"
        generate_cpp(shader_dir, compiled, header_path, source_path)
        print(f"Generated C++ shader bundle:\n  {header_path}\n  {source_path}")

    return 0


if __name__ == "__main__":
    sys.exit(main())
