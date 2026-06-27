# ⚔️ Tales of Priston

<p align="center">
  <img src="https://img.shields.io/badge/status-active%20development-brightgreen?style=for-the-badge" alt="Status">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=cplusplus" alt="C++17">
  <img src="https://img.shields.io/badge/license-MIT-purple?style=for-the-badge" alt="MIT">
  <img src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey?style=for-the-badge" alt="Platform">
</p>

<p align="center">
  <b>Um MMORPG isométrico com visuals estilo Genshin Impact, server-authoritative, construído sobre o Tucano Engine (B3DFramework).</b><br>
  <i>Inspirado por PristonTale, arquitetado para os próximos 10 anos.</i>
</p>

---

## 📋 Visão Geral

**Tales of Priston** é um *rework* dos conceitos fundamentais de PristonTale — combate, progressão, mundo e social — reimaginados em um motor moderno com arquitetura server-authoritative, ECS-first, e rendering estilo anime.

Não é um port. Não é um emulador. É uma **reescrita completa** preservando a essência do PT enquanto elimina as amarras arquitetônicas que impediram sua evolução por duas décadas.

---

## 🎯 Filosofia

| Princípio | Descrição |
|---|---|
| **Server-Authoritative Total** | Zero client prediction. O servidor valida *tudo*: posição, dano, cooldowns, colisão. |
| **ECS-First** | Nada de monstros UnitData de 20KB. Entidades decompostas em componentes (Position, Health, AIState, Inventory). |
| **Data-Driven** | Skills, itens, NPCs, quests em JSON. Zero hardcoded C++ para conteúdo. |
| **Mature Libraries** | Nunca reinventar a roda. Jolt Physics, EnTT, SteamNetworkingSockets, Recast/Detour, Mono — bibliotecas battle-tested. |
| **Plugin Architecture** | Render, physics, audio como DLLs swapáveis. |
| **10-Year Horizon** | Arquitetura que não trava o projeto em decisões do ano 1. |

---

## ✨ Destaques

- **🎨 Visual Anime (Genshin-like)** — Toon shading com diffuse ramp, outlines, face SDF shadows, bloom + LUT color grading
- **🖱️ Click-to-Move** — Raycast via Jolt Physics para movimento preciso no cenário
- **⚡ Server-Authoritative** — Anti-cheat nato: sem speed hack, teleport, damage hack
- **🧩 ECS Desacoplado** — Iteração cache-friendly, componentes reutilizáveis, sem herança profunda
- **📜 Scripting em C#** — Gameplay lógica via Mono, hot-reload durante desenvolvimento
- **🗺️ Mapas via Blender** — FBX → Engine. O motor cuida de physics, LOD, culling
- **💾 Supabase + Redis** — Dados persistentes (contas, personagens) em Supabase; estado runtime em Redis + RAM
- **🔌 22+ Engine Systems** — Animation, Particles, GUI, Audio, Physics, Networking — tudo pronto

---

## 🏗️ Arquitetura

```
┌─────────────────────────────────────────────────────────────────┐
│                        GAME LAYER                               │
│  ┌─────────┐  ┌──────────┐  ┌────────┐  ┌───────────────────┐  │
│  │  Game   │  │  Server  │  │  UI/   │  │   Content (JSON)  │  │
│  │  Logic  │  │  Auth.   │  │  HUD   │  │ Skills/Items/NPCs  │  │
│  │  (C#)   │  │  Loop    │  │        │  │                   │  │
│  └────┬────┘  └────┬─────┘  └────────┘  └───────────────────┘  │
├───────┴────────────┴────────────────────────────────────────────┤
│                      ENGINE LAYER                               │
│  ┌──────────┐ ┌───────────┐ ┌──────────┐ ┌──────────────────┐  │
│  │   ECS    │ │  Network  │ │ Physics  │ │   Animation      │  │
│  │ (EnTT)   │ │ (SGS)     │ │ (Jolt)   │ │ (Skeletal/Blend) │  │
│  ├──────────┤ ├───────────┤ ├──────────┤ ├──────────────────┤  │
│  │  Audio   │ │  Scene    │ │  GUI     │ │   Particles      │  │
│  │ (FMOD)   │ │  Graph    │ │ (122 w.) │ │ (CPU+GPU)        │  │
│  ├──────────┤ ├───────────┤ ├──────────┤ ├──────────────────┤  │
│  │  Mono    │ │  Serial.  │ │  Thread  │ │   Resources      │  │
│  │ (Script) │ │ (Binary)  │ │ (Fiber)  │ │   (Handle/Meta)  │  │
│  └──────────┘ └───────────┘ └──────────┘ └──────────────────┘  │
├─────────────────────────────────────────────────────────────────┤
│                      RENDER LAYER                               │
│  ┌─────────────────┐ ┌─────────────────┐ ┌──────────────────┐  │
│  │   RenderBeast   │ │  BSL Shaders    │ │ Post-Processing  │  │
│  │  (Deferred)     │ │  (Toon/PBR)     │ │ Bloom/DOF/TAA    │  │
│  └─────────────────┘ └─────────────────┘ └──────────────────┘  │
│  ┌─────────────────┐ ┌─────────────────┐ ┌──────────────────┐  │
│  │    Vulkan       │ │   D3D12(WIP)    │ │   Metal(WIP)     │  │
│  └─────────────────┘ └─────────────────┘ └──────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
┌─────────────────────────────────────────────────────────────────┐
│                   BACKEND / INFRASTRUCTURE                       │
│  ┌──────────────┐ ┌──────────────┐ ┌──────────────┐           │
│  │   Supabase   │ │    Redis     │ │   Steam SGS  │           │
│  │ (Persistent) │ │  (Session)   │ │  (P2P/Relay) │           │
│  └──────────────┘ └──────────────┘ └──────────────┘           │
└─────────────────────────────────────────────────────────────────┘
```

---

## 🧰 Tech Stack

| Camada | Tecnologia | Justificativa |
|---|---|---|
| **Engine** | Tucano Engine (B3DFramework) | C++17, plugin-based, ECS-ready, Multi-threaded |
| **Rendering** | Vulkan (via RenderBeast) | Deferred + Toon shaders custom BSL |
| **Physics** | Jolt Physics | Battle-tested, RayCast, CharacterController |
| **ECS** | EnTT (archetype sparse sets) | Cache-friendly, zero-overhead |
| **Networking** | Steam GameNetworkingSockets | Encryption, NAT traversal, reliability layers |
| **Scripting** | Mono (C#) | Hot-reload, familiar syntax |
| **Shaders** | BSL → HLSL/GLSL/SPIR-V | Custom shader language + compiler |
| **AI/Pathfinding** | Recast/Detour | Industry standard pathfinding |
| **DB (Persistent)** | Supabase (PostgreSQL) | Accounts, characters, inventory |
| **DB (Runtime)** | Redis + Server RAM | Session state, real-time game state |
| **Audio** | FMOD / OpenAudio | Mature audio engine |
| **Build** | CMake 3.31+ | Cross-platform, widely adopted |

---

## 📂 Estrutura do Projeto

```
TalesOfPriston/
├── .github/                  # GitHub Actions, templates
├── Source/
│   ├── Game/                 # Game-specific code (C# + C++)
│   │   ├── Systems/          # ECS systems (Movement, Combat, AI)
│   │   ├── Components/       # Game-specific components
│   │   └── Scripts/          # C# gameplay scripts
│   ├── Server/               # Server-authoritative loop
│   │   ├── Auth/             # Connection, authentication
│   │   ├── World/            # World state, interest management
│   │   └── Systems/          # Server-side ECS systems
│   ├── Shared/               # Shared protocol, components
│   │   ├── Protocol/         # Packet definitions (FlatBuffers)
│   │   ├── Components/       # Shared ECS components
│   │   └── Config/           # Loaded JSON definitions
│   └── Editor/               # Editor tools (future)
├── Data/
│   ├── Shaders/              # Custom BSL shaders (Toon, Outline)
│   ├── Assets/
│   │   ├── Models/           # FBX from Blender/3ds Max
│   │   ├── Textures/         # PBR + ramp textures
│   │   └── Animations/       # Skeletal animations
│   └── Config/
│       ├── Skills.json       # Data-driven skill definitions
│       ├── Items.json        # Item database
│       └── NPCs.json         # NPC configurations
├── Tools/                    # Build/automation scripts
├── Docs/                     # Architecture documentation
├── CMakeLists.txt            # Build system
├── README.md                 # ← You are here
└── ROADMAP.md                # Development roadmap
```

---

## 🚀 Getting Started

### Pré-requisitos

- Git
- CMake 3.31+
- Visual Studio 2022 (Windows) ou GCC/Clang (Linux)
- Python 3.x (para scripts de build)

### Build

```bash
# Clone com submódulos
git clone --recursive https://github.com/SombraDev07/TalesOfPriston.git
cd TalesOfPriston

# Configure
cmake -B Build -G "Visual Studio 17 2022"

# Build
cmake --build Build --config RelWithDebInfo
```

---

## 🗺️ Roadmap

| Fase | Foco | Status |
|---|---|---|
| **0** | Foundation — tooling, CI, maturidade das libs | 🟡 Em planejamento |
| **1** | Engine Core + Network — conexão, ECS schema, physics | ⬜ Não iniciado |
| **2** | Gameplay Prototype — movimento, camera, AI basica, combate | ⬜ Não iniciado |
| **3** | Server Architecture — authoritative server, sync, anti-cheat | ⬜ Não iniciado |
| **4** | Content Systems — skills, items, quests, loot, party | ⬜ Não iniciado |
| **5** | Visual Polish — toon shading, particles, UI/HUD | ⬜ Não iniciado |
| **6** | Launch & LiveOps — teste, deploy, operação | ⬜ Não iniciado |

📖 **[Ver Roadmap Completo →](ROADMAP.md)**

---

## 📜 Licença

Este projeto está licenciado sob a licença MIT — veja o arquivo [LICENSE](LICENSE) para detalhes.

---

<p align="center">
  <i>Construído com ☕ e 💙 pela comunidade.</i><br>
  <i>"Arquitetado para os próximos 10 anos, não para os últimos 20."</i>
</p>
