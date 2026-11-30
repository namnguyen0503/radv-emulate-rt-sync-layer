# radv-emulate-rt-sync-layer (`VK_LAYER_RT_sync_fix`)

A lightweight, zero-dependency Vulkan explicit layer in C that fixes purple/magenta Ray-Traced Reflection artifacts on pre-RDNA2 AMD GPUs (tested on **Radeon Pro VII / Vega 20 / `gfx906`** with Mesa **RADV `RADV_EXPERIMENTAL=emulate_rt`**) without the severe FPS drop of `RADV_DEBUG=syncshaders`.

## Why this exists

When running DX12 ray-tracing games (e.g., **GTA V Enhanced**, and upcoming DXR titles like **GTA VI**) through **Proton + VKD3D-Proton** on non-RT AMD GPUs (`gfx906` / Vega / Polaris / RDNA1) using `RADV_EXPERIMENTAL=emulate_rt`:
- **Symptom:** Purple/magenta blocky artifacts on reflective surfaces (car paint, rims, metallic trim) where indirect sunlight / RTGI bounces into RT Reflections.
- **Root cause:** Execution hazard (missing shader execution barrier) between compute / RTGI / RT reflection passes.
- **Why `RADV_DEBUG=syncshaders` isn't ideal:** It fixes the purple artifacts completely, but inserts `PS_PARTIAL_FLUSH`/`VS_PARTIAL_FLUSH`/`CS_PARTIAL_FLUSH` after *every* graphics draw call and dispatch (thousands per frame), tanking FPS.
- **What this layer does:** Leaves graphics draw calls untouched and injects scoped `vkCmdPipelineBarrier2` synchronization only around **Compute (`vkCmdDispatch*`)**, **Ray Tracing (`vkCmdTraceRays*`)**, **BVH builds (`vkCmdBuildAccelerationStructures*`)**, **RenderPass boundaries (`vkCmdEndRenderPass*`/`vkCmdEndRendering*`)**, and optionally **Image Transfers (`Copy`/`Blit`/`Resolve`/`Clear`)**.

No external Vulkan headers (`libvulkan-dev`) are required to compile — only `gcc` and `pthreads`.

---

## Build & Install

```bash
# Build locally + run GPU smoke test
make test

# Install user-wide into ~/.local/share/vulkan/explicit_layer.d/ (no root needed)
make install
```

Once installed with `make install`, Vulkan Loader discovers `VK_LAYER_RT_sync_fix` automatically — you only need `VK_INSTANCE_LAYERS=VK_LAYER_RT_sync_fix` (no `VK_LAYER_PATH` needed).

---

## Environment Variables for GTA V Enhanced / GTA VI / Any DXR Game on `gfx906`

### Steam Launch Options (recommended after `make install`)

```bash
RADV_EXPERIMENTAL=emulate_rt \
VK_INSTANCE_LAYERS=VK_LAYER_RT_sync_fix \
RT_SYNC_MODE=compute,rp,pre \
VKD3D_CONFIG=dxr11 \
VKD3D_FEATURE_LEVEL=12_2 \
%command%
```

### Standalone Proton Script Example (e.g., non-Steam / Lutris)

```bash
#!/usr/bin/env bash
export RADV_EXPERIMENTAL=emulate_rt
export VK_INSTANCE_LAYERS="VK_LAYER_RT_sync_fix"
export RT_SYNC_MODE="compute,rp,pre"
# Optional if not installed via `make install`:
# export VK_LAYER_PATH="/path/to/radv-emulate-rt-sync-layer"
export VKD3D_CONFIG=dxr11
export VKD3D_FEATURE_LEVEL=12_2
exec "$HOME/.local/share/Steam/compatibilitytools.d/GE-Proton11-7-x86_64/proton" run "/path/to/Game.exe"
```

### Variable Reference

| Variable | Value | Purpose |
|---|---|---|
| `RADV_EXPERIMENTAL` | `emulate_rt` | Enables software BVH traversal & Vulkan RT extensions on pre-RDNA2 GPUs (`gfx8`/`gfx9`/`gfx10`). Replaces deprecated `RADV_PERFTEST=emulate_rt` in Mesa 26.2+. |
| `VK_INSTANCE_LAYERS` | `VK_LAYER_RT_sync_fix` | Activates this explicit layer for the target game only (zero impact on other apps). |
| `RT_SYNC_MODE` | `compute,rp,pre` | Comma-separated sync scope (see table below). |
| `VKD3D_CONFIG` | `dxr11` | Exposes DXR 1.1 (Inline Ray Tracing / `RayQuery` + RT Pipelines) to D3D12 games. |
| `VKD3D_FEATURE_LEVEL` | `12_2` | Exposes Direct3D 12 Feature Level `12_2` (required by modern RT titles like GTA V Enhanced and expected for GTA VI). |

### `RT_SYNC_MODE` Options (for tuning GTA VI & future RT games)

| Token | Behavior | Overhead |
|---|---|---|
| `bvh` | Post-barrier after `vkCmdBuildAccelerationStructures*` | Near 0% |
| `rt` | Post-barrier after `vkCmdTraceRays*` + `bvh` (for DXR 1.0 RT Pipeline games) | Very low |
| `dispatch` | Post-barrier after `vkCmdDispatch*` | Low |
| `compute` | `rt` + `bvh` + `dispatch` + `dgc` (covers DXR 1.1 Inline RayQuery in compute shaders) | Low |
| `rp` | Post-barrier after `vkCmdEndRenderPass*` / `vkCmdEndRendering*` | Low |
| `pre` | Also emit pre-barrier before hooked `compute`/`rt`/`bvh`/`xfer` commands | Low |
| `xfer` | Barrier around `CopyImage`, `BlitImage`, `ResolveImage`, `ClearColorImage` | Low |
| `mem` | Add `VK_ACCESS_2_MEMORY_WRITE_BIT -> MEMORY_READ\|WRITE` (cache flush/invalidate, not just execution sync) | Medium |
| `stats` | Append call counts to `/tmp/vk_rt_sync_stats.log` every 50k barriers (diagnostic only — disable during normal play) | Negligible |

### Tuning Workflow for New RT Games (e.g., GTA VI)

1. Start with the known-good baseline:
   ```bash
   RT_SYNC_MODE=compute,rp,pre
   ```
2. **To squeeze extra FPS**, try narrowing the scope in order:
   - `RT_SYNC_MODE=compute` (drops renderpass and pre-barriers)
   - `RT_SYNC_MODE=rt` or `RT_SYNC_MODE=bvh` (minimal barriers if the game only hazards on BVH/TraceRays)
3. **If artifacts persist**, try expanding to:
   - `RT_SYNC_MODE=compute,rp,xfer,pre,mem`
   - As a diagnostic only: test `RADV_DEBUG=syncshaders` to confirm whether an artifact is an execution hazard, or `RADV_DEBUG=fullsync` for cache coherency.
4. **If debugging a brand-new RT title**, capture stats with `RT_SYNC_MODE=compute,rp,pre,stats` and check `/tmp/vk_rt_sync_stats.log` to see whether the game uses DXR 1.0 (`trace > 0`) or DXR 1.1 Inline RayQuery (`dispatch > 0, bvh > 0, trace = 0`).

---

## Tested Configuration & Notes

- **GPU:** AMD Radeon Pro VII (`RADV VEGA20`, `gfx906`, 16 GB HBM2)
- **Driver:** Mesa `26.2.6+git` (`a44c011e2d7`)
- **Proton / VKD3D:** `GE-Proton11-7-x86_64` (`vkd3d-proton 3.1.0`)
- **Game:** GTA V Enhanced (`2560x1440`, RTGI + RTAO + RT Reflections + RT Shadows)
  - Uses 100% Inline Ray Tracing (`dispatch` + `bvh`, `trace=0`).
  - Smooth & artifact-free with `RT_SYNC_MODE=compute,rp,pre` under **FSR 3 Native AA / Balanced / Performance / Ultra Performance** (note: FSR 3 Quality at `1440p` renders at an odd width `1707x960` and FSR 1 still exhibit separate upscaler-related artifacts).
  - **Avoid `radv_disable_tc_compat_htile_general=true`** on GTA V Enhanced: it breaks depth reads on `gfx906` (causes missing pool water and severe TAA ghosting).
