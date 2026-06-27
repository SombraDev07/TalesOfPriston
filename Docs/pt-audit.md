# PristonTale Architecture Audit

> Summary of findings from auditing PristonTale EU source code vs Tucano Engine capabilities.
> Full details in conversation history.

## Key Findings

### PT Architectural Problems

| Issue | Location | Impact |
|---|---|---|
| ASM hooking (IMPFNC, NAKED) | `shared/def.h:58-116` | Not portable, cannot evolve |
| 20KB monolithic UnitData | `shared/unit.h:397-930` (533 lines) | Zero encapsulation, cache-unfriendly |
| Raw Winsock SOCKET | `Server/server/netserver.h:33` | Single-threaded, no encryption |
| Hardcoded skill logic | `Server/server/Fighter.cpp` (688 lines/class) | Cannot add classes without C++ recompile |
| NPC as memory addresses | `Server/server/unitserver.h:13-22` | Addresses like 0x00551290 |

### Engine Capabilities That Solve Them

| PT Problem | Engine Solution |
|---|---|
| ASM hooks | Plugin DLL architecture, clean C++17 |
| Monolithic UnitData | ECS (EnTT archetype sparse sets) |
| Raw Winsock | Steam GameNetworkingSockets (encryption, NAT, reliability) |
| Hardcoded skills | Data-driven JSON + C# Mono scripting |
| NPC addresses | SceneObject + Component pattern |

### Migration Complexity

| Subsystem | PT Complexity | Engine Readiness | Effort |
|---|---|---|---|
| Rendering | Fixed-function D3D9 | Vulkan deferred + toon shaders | Medium |
| Networking | Raw Sockets | Steam SGS (stub Update()) | Medium |
| ECS | None (struct soup) | Full EnTT-style registry | Low |
| AI/Pathfinding | Hardcoded | Recast/Detour needed | Medium |
| Animation | Keyframe + event | Skeletal + blend + AnimationEvent | Low |
| GUI | D3D9 immediate | 122-widget GUI system | Low |
| Audio | DirectSound | FMOD / OpenAudio | Low |
| Particles | Predefined system | CPU + GPU evolvers | Low |
| Persistence | BMD files | Supabase + Redis | Medium |
