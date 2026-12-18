# radv-emulate-rt-sync-layer (`VK_LAYER_RT_sync_fix`)

A lightweight, zero-dependency Vulkan explicit layer in C that fixes Ray-Tracing bugs on pre-RDNA2 Wave64 AMD GPUs (tested on **Radeon Pro VII / Vega 20 / `gfx906`** with Mesa **RADV `RADV_EXPERIMENTAL=emulate_rt`**):
- **SM 6.6 `[WaveSize(32)]` rescue (`wave32`):** Allows DXR/compute shaders compiled with `[WaveSize(32)]` (e.g., 33 compute pipelines in **GTA V Enhanced** for RT Shadows, RT Reflections, and water) to compile and run on native Wave64 hardware instead of being rejected by `vkd3d-proton` (`Required WaveSize range [32, 32], but supported range is [64, 64]`).
- **Scoped execution/memory barriers:** Fixes execution-hazard purple/magenta artifacts without the severe FPS drop of `RADV_DEBUG=syncshaders`.

## Why this exists

When running DX12 ray-tracing games (e.g., **GTA V Enhanced**, and upcoming DXR titles like **GTA VI**) through **Proton + VKD3D-Proton** on non-RT AMD GPUs (`gfx906` / Vega / Polaris / RDNA1) using `RADV_EXPERIMENTAL=emulate_rt`:
- **Symptoms:**
  1. **Missing RT Shadows (while still dropping FPS), water burn-in/stuck reflections, and solid purple RT reflections:** Modern DX12/DXR games compile SM 6.6 compute shaders with `[WaveSize(32)]`. On Wave64-only GPUs (`gfx8`/`gfx9`), `vkd3d-proton` rejects those pipelines (`Required WaveSize range [32, 32], but supported range is [64, 64]`), leaving `NULL` PSOs whose `Dispatch()` calls are silently dropped tens of thousands of times per session.
  2. **Purple/magenta blocky speckles on reflective surfaces** (car paint, rims, metallic trim) under older Mesa or un-synced compute/graphics passes due to execution hazards.
- **What this layer does:**
  - **`wave32` mode:** Reports `minSubgroupSize = 32` (`[32, 64]`) and `requiredSubgroupSizeStages |= COMPUTE_BIT` via `vkGetPhysicalDeviceProperties2`, then strips `VkPipelineShaderStageRequiredSubgroupSizeCreateInfo` (`< 64`) and `REQUIRE_FULL_SUBGROUPS_BIT` in `vkCreateComputePipelines` so `[WaveSize(32)]` shaders run on native Wave64 with zero barrier overhead.
  - **Scoped barrier modes (`bvh`/`rt`/`compute`/`rp`/`pre`/`xfer`/`mem`):** Leaves graphics draw calls untouched and injects `vkCmdPipelineBarrier2` only where needed (unlike `RADV_DEBUG=syncshaders`, which stalls every draw call).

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
RT_SYNC_MODE=wave32 \
VKD3D_CONFIG=dxr11 \
VKD3D_FEATURE_LEVEL=12_2 \
%command%
```

### Standalone Proton Script Example (e.g., non-Steam / Lutris)

```bash
#!/usr/bin/env bash
export RADV_EXPERIMENTAL=emulate_rt
export VK_INSTANCE_LAYERS="VK_LAYER_RT_sync_fix"
export RT_SYNC_MODE="wave32"
# Optional if not installed via `make install`:
# export VK_ADD_LAYER_PATH="/path/to/radv-emulate-rt-sync-layer"
export VKD3D_CONFIG=dxr11
export VKD3D_FEATURE_LEVEL=12_2
exec "$HOME/.local/share/Steam/compatibilitytools.d/GE-Proton11-7-x86_64/proton" run "/path/to/Game.exe"
```

### Variable Reference

| Variable | Value | Purpose |
|---|---|---|
| `RADV_EXPERIMENTAL` | `emulate_rt` | Enables software BVH traversal & Vulkan RT extensions on pre-RDNA2 GPUs (`gfx8`/`gfx9`/`gfx10`). Replaces deprecated `RADV_PERFTEST=emulate_rt` in Mesa 26.2+. |
| `VK_INSTANCE_LAYERS` | `VK_LAYER_RT_sync_fix` | Activates this explicit layer for the target game only (zero impact on other apps). |
| `RT_SYNC_MODE` | `wave32` (or `compute,rp,pre,wave32`) | Comma-separated feature/sync scope (see table below). |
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
| `wave32` | Spoof `minSubgroupSize=32` (`[32, 64]`) + relax `requiredSubgroupSize<64` in `vkCreateComputePipelines` to native Wave64 (fixes SM 6.6 `[WaveSize(32)]` PSO rejections on `gfx8`/`gfx9`) | 0% |
| `stats` | Append call counts & rescued `wave32` pipelines to `/tmp/vk_rt_sync_stats.log` (diagnostic only — disable during normal play) | Negligible |

### Tuning Workflow for New RT Games (e.g., GTA VI)

1. Start with the known-good baseline:
   ```bash
   RT_SYNC_MODE=wave32
   ```
   (If the game shows purple/magenta execution-hazard artifacts, add barriers such as `RT_SYNC_MODE=compute,rp,pre,wave32` or `RT_SYNC_MODE=compute,rp,pre`.)
2. **To squeeze extra FPS**, try narrowing the barrier scope in order:
   - `RT_SYNC_MODE=compute,wave32` (drops renderpass and pre-barriers)
   - `RT_SYNC_MODE=rt,wave32` or `RT_SYNC_MODE=bvh,wave32` (minimal barriers if the game only hazards on BVH/TraceRays)
3. **If artifacts persist**, try expanding to:
   - `RT_SYNC_MODE=compute,rp,xfer,pre,mem,wave32`
   - As a diagnostic only: test `RADV_DEBUG=syncshaders` to confirm whether an artifact is an execution hazard, or `RADV_DEBUG=fullsync` for cache coherency.
4. **If debugging a brand-new RT title**, capture stats with `RT_SYNC_MODE=compute,rp,pre,wave32,stats` and check `/tmp/vk_rt_sync_stats.log` to see whether the game uses DXR 1.0 (`trace > 0`), DXR 1.1 Inline RayQuery (`dispatch > 0, bvh > 0, trace = 0`), or rescued `[WaveSize(32)]` compute pipelines.

---

## Tested Configuration & Notes

- **GPU:** AMD Radeon Pro VII (`RADV VEGA20`, `gfx906`, 16 GB HBM2)
- **Driver:** Mesa `26.3.2+git` (`1ac41f88981`) (also tested on Mesa `26.2.6+git`)
- **Proton / VKD3D:** `GE-Proton11-7-x86_64` (`vkd3d-proton 3.1.0`)
- **Game:** GTA V Enhanced (`2560x1440`, RTGI + RT Reflections + RT Shadows)
  - Uses 100% Inline Ray Tracing (`dispatch` + `bvh`, `trace=0`) and 33 compute pipelines requiring `[WaveSize(32)]`.
  - Clean RT Shadows, RT Reflections, RTGI, and water with `RT_SYNC_MODE=wave32` (zero extra barriers!) on Mesa `26.3.2+git`. If purple execution-hazard artifacts appear on older Mesa or other games, add `compute` or `compute,rp,pre` (e.g. `RT_SYNC_MODE=compute,wave32`).
  - **Avoid `radv_disable_tc_compat_htile_general=true`** on GTA V Enhanced: it breaks depth reads on `gfx906` (causes missing pool water and severe TAA ghosting).
