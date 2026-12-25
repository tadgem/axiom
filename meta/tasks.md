# Axiom and vku Cleanup Tasks

_Snapshot: latest codebase as of 2026-12-24._

## Current State

- `axiom/src` is organized into `Assets`, `Core`, `ECS`, and `Render`.
- Third-party dependencies and submodules live under `external/`.
- The Im3d position conversion, chunk-buffer overwrite, and `Material` per-frame descriptor indexing bugs are fixed.
- GPU ownership is deterministic: `vku::init::CreateOwned` provides a stable `VkState` context, `GPU::~GPU()` releases its subsystems and device, and `AxiomEngine::Quit()` runs once from the engine destructor or explicitly.
- GPU resource wrappers (`Material`, `ShaderProgram`, `VkPipelineData`, `Framebuffer`, `Texture`, `Buffer`, and Im3d state) are move-only RAII; legacy `Free()` shims assert against double/mismatched frees.
- The new ECS layer (`ECSDispatcher`, `ISystem`, `Scene`) is an unfinished skeleton and is not yet integrated into the engine frame loop.
- The ECS files are formatted to the project style, though the ECS skeleton is still not integrated.
- Public `vku` headers are split into focused modules (`VkCommon`, `Device`, `DeviceInit`, `Swapchain`, `Frame`, `PipelineState`, `Descriptors`, `Renderers`, `UI`) and keep VMA, volk implementation, shaderc, ImGui backends, and SPIR-V reflection out of the public API.
- `vku::Material` exposes typed buffer/sampler bindings and explicit per-frame descriptor updates; Im3d uses runtime-compiled GLSL with an unsized SSBO; `Im3dRenderer`, `NanoVGRenderer`, and `ImGuiRenderer` wrap engine UI/Im3d lifecycle.
- `AxiomEngine::Init` is split into renderer, window, UI, filesystem, and default-registration phases; `Profile`, `Model`, and the Space Invaders scene/loop are split into focused modules; games/examples use the `Renderer()`/`GPU()` facade.
- Formatting checks and warnings-as-errors are enforced for `axiom`, `vku`, tests, games, and examples; CI includes Linux build/test and a validation-layer smoke run.

## Phase 0 — Immediate Guardrails

- [x] Apply formatting consistently to the newest ECS files; make `clang-format` check part of the normal workflow.
- [x] Enable `set_warnings_as_errors()` or a warning baseline on `axiom`, `vku`, tests, and games.
- [x] Add a CI build/test workflow and a validation-layer smoke run.
- [ ] Add tests for bugs already encountered:
  - [ ] moved-from `VkState`/resource use,
  - [ ] Im3d multi-chunk rendering and chunk cleanup,
  - [ ] `Material` per-frame descriptor indexing,
  - [ ] Im3d `Vec3` position conversion,
  - [ ] profiler comparator strict weak ordering.
- [ ] Add a short `ARCHITECTURE.md` covering frame flow, render passes, coordinate conventions, ownership, `MAX_FRAMES_IN_FLIGHT`, and ImGui/NanoVG/Im3d lifecycle.

## Phase 1 — Consistency and Readability Quick Wins

- [x] Normalize `ECSDispatcher`, `ECS.hpp`, and system files to the project's tab/brace/formatting style.
- [x] Standardize error/logging names across `axiom` and `vku`, ideally through one shared logging facade.
- [x] Replace hand-written `virtual ~Type() {}` with `= default` and use `[[nodiscard]]`, `std::span`, `std::string_view`, and `const` consistently.
- [x] Remove the duplicate `VKU_RT_SHADER_COMPILATION` CMake line.
- [x] Use `GLOB_RECURSE ... CONFIGURE_DEPENDS` for source registration everywhere.
- [x] Make `add_axiom_*` helpers accept multiple source arguments cleanly (variadic/`ARGN` or keyword-based).
- [x] Keep generated build trees out of the source tree; standardize build directory naming and ignore rules.

## Phase 3 — Ownership and Resource Lifetime

- [x] Define one consistent ownership policy:
  - [x] `VkState`/device context owns raw Vulkan handles,
  - [x] `GPU` owns engine-level GPU subsystems,
  - [x] resource wrappers own individual Vulkan objects,
  - [x] `AxiomEngine` owns `GPU` and shuts everything down exactly once.
- [x] Make `GPU` cleanup deterministic:
  - [x] either a full destructor/RAII cleanup,
  - [x] or one explicit `AxiomEngine::Quit()` path that calls all subsystem cleanup in the right order,
  - [x] do not require individual games to call `GPU::Free()` manually.
- [x] Change `GPU` construction from an lvalue `VkState&` move to a clear factory or rvalue/owned context API.
- [x] Convert GPU resource types to move-only RAII:
  - [x] `Material`,
  - [x] `ShaderProgram`,
  - [x] `VkPipelineData`,
  - [x] `Framebuffer`,
  - [x] `Texture`,
  - [x] `Buffer`,
  - [x] `Im3d` view state.
- [x] Add assertions/static checks that destroyed resources are not freed twice and no moved-from state is dereferenced.
- [x] Ensure examples, tests, and games all use the same shutdown path.

## Phase 4 — Modularity and API Boundaries

### vku

- [x] Split `Structs.h` and `Init.cpp` into focused modules:
  - [x] device/instance/queues,
  - [x] swapchain/framebuffers,
  - [x] render passes,
  - [x] command recording/frame state,
  - [x] descriptors/materials,
  - [x] UI backends.
- [x] Make `Material` expose typed bindings instead of name/string reflection lookups where practical.
- [x] Improve `Material` and descriptor APIs so per-frame resources, offsets, and updates are explicit and hard to misuse.
- [x] Replace the Im3d chunk-material workaround with a dedicated per-frame chunk buffer/descriptor pool, or a dynamically sized SSBO path.
- [x] Add small `Im3dRenderer`, `NanoVGRenderer`, and `ImGuiRenderer` wrappers instead of raw contexts/callbacks spread across engine code.
- [x] Unify shader source/binary handling; prefer runtime compilation from GLSL consistently and remove checked-in SPV headers where possible.
- [x] Remove duplicated vendored third-party copies where possible; isolate third-party headers from the public `vku` API.

### axiom

- [x] Split `AxiomEngine::Init` into:
  - [x] renderer/GPU creation,
  - [x] window setup,
  - [x] filesystem setup,
  - [x] UI font/backend setup,
  - [x] default asset/ECS registration.
- [x] Hide `vku/vku.h` from public Axiom headers using forward declarations/PIMPL or narrower render headers.
- [x] Introduce an engine-level rendering facade so game code uses `engine.Renderer()`/`engine.GPU()` instead of member-chain access.
- [x] Split `Profile.cpp` into profiler collection and ImGui presentation.
- [x] Split `Model.cpp` into mesh conversion, material/texture extraction, and asset lifecycle code.
- [x] Keep game scene setup in game modules rather than large `main.cpp` loops.
- [x] Consolidate logging, allocator, and container conventions shared by axiom and vku.

## Phase 5 — Rendering Architecture and Extensibility

- [ ] Define a clear frame lifecycle in one place:
  - [ ] acquire/begin frame,
  - [ ] update/ECS,
  - [ ] record scene passes,
  - [ ] flush ImGui/NanoVG/Im3d,
  - [ ] submit/present,
  - [ ] end frame.
- [ ] Decide explicit ownership and ordering for NanoVG and ImGui:
  - [ ] begin at frame start,
  - [ ] draw anywhere in update,
  - [ ] flush only in the compatible render pass,
  - [ ] cancel on invalid/skipped frames.
- [ ] Remove hardcoded 64 KiB Im3d assumptions from user-visible code; document or encapsulate the limit.
- [ ] Standardize render-pass compatibility checks and pipeline creation helpers.
- [ ] Reduce the number of duplicated attachment state/pipeline setup helpers in `Pipeline.cpp` and `vku`.

## Phase 6 — Documentation and Verification

- [ ] Write README sections for:
  - [ ] directory layout,
  - [ ] frame lifecycle,
  - [ ] rendering backends,
  - [ ] asset pipeline,
  - [ ] ECS usage,
  - [ ] ownership and shutdown,
  - [ ] coordinate systems and projection conventions.
- [ ] Add tests for:
  - [ ] ECS systems and scene lifecycle,
  - [ ] camera/projection math,
  - [ ] vertex layouts and shader bindings,
  - [ ] Im3d chunk boundaries and cleanup,
  - [ ] NanoVG/ImGui frame sequencing,
  - [ ] multi-frame resource reuse with `MAX_FRAMES_IN_FLIGHT`,
  - [ ] descriptor/material lifetime.
- [ ] Add optional headless/validation CI coverage.
- [ ] Add sanitizer and clean-shutdown checks to prevent regressions such as moving from `vk`, stale descriptor bindings, and partial cleanup.
