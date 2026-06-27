# 🗺️ Tales of Priston — Roadmap Completo

> **Visão:** Um MMORPG isométrico server-authoritative com visual estilo Genshin Impact, inspirado por PristonTale, arquitetado para evoluir por 10+ anos.
>
> **Filosofia:** Bibliotecas maduras > código próprio. Nunca reinventar uma roda que a indústria já resolveu bem.

---

## 📐 Decisões Arquiteturais (Base)

Estas decisões foram tomadas durante a fase de auditoria e valem para TODO o projeto:

| Decisão | Por quê |
|---|---|
| **Server-Authoritative Total** | Zero client prediction. Servidor valida posição, dano, cooldowns, colisão. Anti-cheat nato. |
| **ECS-First** | PT tem UnitData de 20KB monolithic. ECS (EnTT) dá cache-friendly, componentes reutilizáveis, sem herança. |
| **Data-Driven Content** | Skills, items, NPCs, quests em JSON. Zero lógica hardcoded de conteúdo. |
| **Gameplay Logic em C# (Mono)** | Hot-reload, produtividade, tipagem forte. C++ só para engine/infra. |
| **Mature Libraries First** | Jolt Physics, SteamNetworkingSockets, Recast/Detour, EnTT, Mono, Supabase SDK, Redis. |
| **Maps em FBX (Blender/3ds Max)** | Engine não cria mapas. Só importa e cuida de physics, LOD, culling, raycast. |
| **Plugin Architecture** | Render, physics, audio como DLLs swapáveis — permite trocar backend sem reescrever jogo. |
| **Pure C++17 (no macros/UHT)** | Compilação rápida, compatível com ferramentas de IA, sem lock-in. |

---

## ⚙️ Princípio: Mature Libraries Over Custom Code

Para cada subsistema, a **primeira** pergunta é: *"Qual biblioteca madura resolve isso?"*

| Subsistema | Biblioteca | Status | Por que esta |
|---|---|---|---|
| ECS | EnTT | ✅ Já no engine | Archetype sparse sets, zero-overhead, cache-friendly |
| Physics | Jolt Physics | ✅ Já no engine | Battle-tested (Horizon ZD, Death Stranding), RayCast, CharacterController |
| Networking | Steam GameNetworkingSockets | ✅ Já no engine | Encryption, NAT traversal, reliability layers |
| Scripting | Mono (C#) | ✅ Já no engine | Hot-reload, produtividade, familiar |
| Shaders | BSL → HLSL/GLSL/SPIR-V | ✅ Já no engine | Custom shader language with compiler |
| Pathfinding | Recast/Detour | 🔜 Integrar | Industry standard (WoW, GW2, many others) |
| Serialization (Network) | FlatBuffers / Protocol Buffers | 🔜 Avaliar | Schema evolution, zero-copy parse, multi-language |
| Serialization (Save) | Binary (engine nativo) | ✅ Já no engine | Versioned component serialization |
| Database | Supabase (PostgreSQL) | 🔜 Integrar | BaaS maduro, auto-generated API, realtime subscriptions |
| Cache | Redis | 🔜 Integrar | Session state, pub/sub, leaderboards |
| AI (Behavior Tree) | BehaviorTree.CPP / PandaBT | 🔜 Avaliar | Maduro, visual debugging, composable |
| Audio | FMOD / OpenAudio | ✅ Já no engine | Mature, multi-platform |
| Threading | Engine Fiber Scheduler | ✅ Já no engine | Task-based, fiber-aware, já testado |
| Compression | LZ4 / Zstd | 🔜 Avaliar | Streamable, decompressão rápida |

> **Regra:** Se uma biblioteca madura existe e resolve o problema com < 20% overhead vs custom, use a biblioteca. Só implemente custom se a lib for >2x mais pesada ou não atender requisito crítico.

---

## 📅 Fases do Desenvolvimento

---

### Fase 0 — 🏗️ Foundation & Tooling

**Objetivo:** Ter um repositório funcional, build funcionando, tooling configurado, e maturidade das bibliotecas avaliada.

**Tasks:**

- [ ] **0.1** Configurar repositório Git com submódulo do Tucano Engine
- [ ] **0.2** CI/CD: GitHub Actions para build Windows + Linux
- [ ] **0.3** Decidir linguagem do servidor:
  - **C++** (+17): Reuso de componentes ECS, mesmas libs, máximo performance
  - **C#** (.NET): Produtividade, GC tolerável para MMORPG, familiaridade
  - **Go**: Goroutines para concorrência,部署 simples binário único
  - **Rust**: Segurança de memória, zero-cost abstractions
- [ ] **0.4** Avaliar substitutos para sistemas do engine:
  - Steam GameNetworkingSockets vs ENet/ libuv + WebSocket
  - Serialização: FlatBuffers vs Protocol Buffers vs Cap'n Proto
  - Pathfinding: Recast/Detour integração
- [ ] **0.5** Scripts de build automatizados (Python)
- [ ] **0.6** Configurar ambiente de desenvolvimento (VS2022, VSCode, clangd)
- [ ] **0.7** Decidir estratégia de mapa:
  - Single map por servidor (WoW classic style)
  - Open world com streaming (Genshin style)
- [ ] **0.8** Setup Supabase: schema inicial (accounts, characters)

**Dependências:** Nenhuma

**Duração estimada:** 2-4 semanas

---

### Fase 1 — 🔧 Engine Core + Network

**Objetivo:** Ter o loop de rede funcionando (client ↔ server), ECS schema base, física operacional, e pipeline de assets.

**Tasks:**

- [ ] **1.1** Implementar `Network::Update()` no engine — atualmente é stub
- [ ] **1.2** Connection state machine: DISCONNECTED → CONNECTING → CONNECTED → AUTHENTICATING → IN_GAME
- [ ] **1.3** Steam GameNetworkingSockets: configurar P2P + relay para LAN/Internet
- [ ] **1.4** ECS component schema base:
  - `Position`, `Rotation`, `Velocity` (transform)
  - `Health`, `Mana`, `Stamina` (stats)
  - `PlayerTag`, `MonsterTag`, `NPCTag` (entity type)
  - `Inventory`, `Equipment` (items)
  - `AIState` (behavior)
- [ ] **1.5** Jolt Physics: CharacterController + RayCast para click-to-move
- [ ] **1.6** Pipeline de assets: Blender → FBX → TucanoFBXImporter → SceneObject
- [ ] **1.7** Câmera isométrica ajustável (PT-style com ângulo configurável)
- [ ] **1.8** Input system: mouse click → raycast → move command
- [ ] **1.9** Bootstrapper: tela de conexão + loading screen +進入 mundo vazio

**Dependências:** Fase 0

**Duração estimada:** 4-6 semanas

---

### Fase 2 — 🎮 Gameplay Prototype

**Objetivo:** Jogador anda no mapa, monstro com IA básica persegue e ataca, dano é trocado, HP sincronizado.

**Tasks:**

- [ ] **2.1** Click-to-move: servidor recebe input, valida path (Recast), move entidade, sincroniza posição
- [ ] **2.2** State sync: servidor envia posições/rotações em broadcast ou interest-management
- [ ] **2.3** Animação procedural: walk → idle → attack baseado em state
- [ ] **2.4** Monstro AI (Behavior Tree):
  - Idle (patrol radius)
  - Detect (range aggro)
  - Chase (pathfind até player)
  - Attack (melee range, cooldown)
  - Return (de-aggro, voltar à origem)
- [ ] **2.5** Combat system:
  - Auto-attack com cooldown
  - Hit/Miss baseado em stats (Accuracy/Evasion)
  - Damage calculation server-side
- [ ] **2.6** HP sync: servidor → client com barra de HP flutuante
- [ ] **2.7** Particle timing: AnimationEvent no frame específico → ParticleSystem.Spawn()
- [ ] **2.8** Morte do monstro: animação de morte, loot drop placeholder
- [ ] **2.9** Respawn do monstro após timer configurável

**Dependências:** Fase 1

**Duração estimada:** 6-8 semanas

---

### Fase 3 — 🖥️ Server Architecture

**Objetivo:** Servidor multi-instância, autoritativo em tudo, com anti-cheat, interest management, e suporte a 100-500+ jogadores.

**Tasks:**

- [ ] **3.1** Server ECS loop: `ReceiveInputs()` → `ProcessInputs()` → `UpdateSystems()` → `BroadcastState()`
- [ ] **3.2** Interest management:
  - Spatial grid / quadtree por mapa
  - Cada jogador recebe apenas entidades dentro do raio de interesse
  - Bandwidth: ~50-100 entities por update vs 1000+ sem grid
- [ ] **3.3** Anti-cheat validation layer:
  - Position validation: distância máxima por tick
  - Speed validation: não excede move_speed * deltaTime
  - Cooldown validation: skill não pode ser usada antes do CD
  - Damage validation: dano não excede skill_damage * modifiers
  - Teleport detection: deslocamento > max_move_distance = kick
- [ ] **3.4** Autoritative combat pipeline:
  - Client click → server recebe → server calcula hit/miss → server aplica dano → server broadcast resultado
  - Client nunca decide dano, nunca decide hit, nunca move sem servidor aprovar
- [ ] **3.5** Server-side pathfinding (Recast/Detour):
  - Servidor valida cada passo do movimento
  - Cliente só envia "quero ir para (x,y)" e servidor calcula path
- [ ] **3.6** Session management:
  - Redis: {sessionId → playerId, mapId, position, lastPing}
  - Timeout: disconnect se sem ping por N segundos
  - Reconnect: manter estado por janela configurável
- [ ] **3.7** Server browser / instância:
  - Multiple map instances (se single-map strategy)
  - Channel system (PT-style: channel 1, 2, 3...)
- [ ] **3.8** Latency handling:
  - Input timestamp + server reconciliation
  - Client interpolation (visual only, server state é verdade)
  - Packet loss: steam SGS já trata reliable/unreliable

**Dependências:** Fase 2, decisão linguagem servidor (Fase 0.3)

**Duração estimada:** 8-12 semanas

---

### Fase 4 — 📦 Content Systems

**Objetivo:** Skills, items, inventário, loot, quests, NPCs, party — sistemas completos de conteúdo.

**Tasks:**

- [ ] **4.1** **Skill System (Data-Driven)**:
  - JSON schema: `{id, name, cooldown, castTime, range, damageType, damageFormula, aoeRadius, effects[]}`
  - Skill handler genérico: server lê JSON → aplica lógica → broadcast resultado
  - NUNCA hardcoded como PT (Fighter.cpp:688 linhas por classe)
  - Suporte a: melee, ranged, magic, buff, debuff, dot, hot, aoe, projectile
- [ ] **4.2** **Item System**:
  - JSON schema: `{id, name, type, rarity, stats, requirements, useEffect}`
  - Consumables (HP/MP potions, scrolls)
  - Equipment (weapon, armor, accessory com slots)
  - Item generation com rarity (normal, magic, rare, unique)
- [ ] **4.3** **Inventory System**:
  - Grid-based ou slot-based
  - Server-authoritative: client manda "mover item de slot X para slot Y", server valida
  - Weight/stack limits
  - Equip/unequip
- [ ] **4.4** **Loot System**:
  - Drop table configurável por monstro (JSON)
  - Loot distribution: party share, free for all, round robin
  - Loot window UI com timer
- [ ] **4.5** **NPC System**:
  - Dialog tree (JSON)
  - Shop: buy/sell baseado em preços configuráveis
  - Quest giver: accept/turn-in
- [ ] **4.6** **Quest System**:
  - Quest types: kill, collect, escort, delivery, exploration
  - Quest progress server-side: "kill 10 wolves" → servidor incrementa ao matar
  - Rewards: XP, items, gold, reputation
- [ ] **4.7** **Party/Social**:
  - Party: invite, accept, leave, kick
  - XP share party bonus
  - Chat system (global, party, whisper)
  - Friends list
- [ ] **4.8** **Experience & Leveling**:
  - XP gain por kill/quest
  - Level-up: stats increase, new skills unlock
  - Level-based equipment requirements

**Dependências:** Fase 2 (combate), Fase 3 (server)

**Duração estimada:** 10-14 semanas

---

### Fase 5 — 🎨 Visual Polish

**Objetivo:** Alcançar visual estilo Genshin Impact — toon shading, outlines, face shadows, particles, UI refinada.

**Tasks:**

- [ ] **5.1** **Toon Shader (BSL)**:
  - Diffuse ramp: 1D texture lookup (hard/soft transition)
  - Specular ramp: stylized specular highlight
  - Rim light: fresnel-based iluminação de borda
  - Shadow tint: sombras coloridas (não pretas)
- [ ] **5.2** **Character Outlines**:
  - Inverted hull: render modelo expandido com backface culling invertido
  - Ou edge detection pós-processo (Sobel/Laplacian no depth + normal)
  - Espessura configurável por entidade
- [ ] **5.3** **Face SDF Shadow**:
  - Textura SDF (signed distance field) no material do rosto
  - Direção da luz do cenário → ângulo do SDF → sombra facial estilizada
- [ ] **5.4** **Post-Processing Chain**:
  - LUT color grading (3D LUT para paleta anime)
  - Bloom tuning (intensidade, threshold lower para aesthetic)
  - DOF tuning (Bokeh para close-ups)
  - Chromatic aberration sutil
- [ ] **5.5** **Particle System**:
  - Skill effects: projectiles, explosions, healing aura
  - Environment: weather, ambient particles
  - GPU particles para efeitos densos (chuva, fogo)
  - Eventos de animação ativando partículas (ex: "hit frame" → spark)
- [ ] **5.6** **UI/HUD**:
  - HP/MP bars estilizadas (Genshin-like design)
  - Skill hotbar com cooldown overlay
  - Minimapa
  - Inventory/Equipment screens
  - Quest tracker
  - Chat window
  - Party frames
- [ ] **5.7** **Mapa / Cenário**:
  - LOD system para objetos distantes
  - Vegetação (GPU-instanced)
  - Water shader (reflection + refraction simples)
  - Skybox dinâmico (day/night cycle opcional)
- [ ] **5.8** **Character Customization**:
  - Hair, outfit, skin color configuráveis
  - Equipment visual: weapon/shield aparece no modelo

**Dependências:** Fase 2 (gameplay funcional primeiro), shaders dependem do pipeline de assets

**Duração estimada:** 8-12 semanas

---

### Fase 6 — 🚀 Launch & LiveOps

**Objetivo:** Teste, deploy, operação, e evolução contínua.

**Tasks:**

- [ ] **6.1** **Load Testing**:
  - Simular N jogadores (bots) conectados
  - Medir CPU/RAM/bandwidth por instância
  - Identificar bottlenecks (ECS queries, pathfinding, sync)
- [ ] **6.2** **Otimização**:
  - Profiling: Tracy / Optick / custom profiler
  - ECS query tuning: component grouping, sort criteria
  - Network: delta compression, snapshot interpolation
  - Render: draw call batching, GPU instancing, occlusion culling
- [ ] **6.3** **Build & Deploy**:
  - Server build: Windows Dedicated Server ou Linux
  - Containerização (Docker) para server instances
  - Client build: distribuível (installer ou zip)
- [ ] **6.4** **Database Operations**:
  - Migrations (Supabase schema versioning)
  - Backup strategy
  - Analytics: player count, economy tracking
- [ ] **6.5** **Anticheat reforços**:
  - Server-side heuristic analysis (ex: impossível kill rate)
  - Rate limiting de ações
  - Shadowban / investigation tools
- [ ] **6.6** **Live Ops Tooling**:
  - GM commands in-game
  - Remote console
  - Config hot-reload (skills, items sem restart)
- [ ] **6.7** **Open Beta / Launch**:
  - Fechado → aberto
  - Marketing: website, discord, social
  - Monitoramento pós-lançamento
- [ ] **6.8** **Post-Launch Pipeline**:
  - New content patches (skills, items, quests via JSON)
  - New maps via FBX
  - Balance patches via config tweaks
  - Architecture improvements (evolução gradual)

**Dependências:** Fase 4 (conteúdo mínimo viável), Fase 5 (visual minimamente polido)

**Duração estimada:** 4-8 semanas + contínuo

---

## 📊 Timeline Estimada

```
Fase 0: Foundation         ████░░░░░░░░░░░░░░░░  2-4 semanas
Fase 1: Engine + Network   ████████░░░░░░░░░░░░  4-6 semanas
Fase 2: Gameplay Proto     ██████████████░░░░░░  6-8 semanas
Fase 3: Server Arch        ████████████████████░  8-12 semanas
Fase 4: Content Systems    █████████████████████  10-14 semanas
Fase 5: Visual Polish      ████████████████████░  8-12 semanas
Fase 6: Launch & LiveOps   █████████████████████  4-8 semanas + contínuo
                                          └── Total estimado: 42-64 semanas (~10-16 meses)
```

> ⚠️ Estimativas otimistas para equipe small (< 5 devs). Ajustar conforme tamanho do time e disponibilidade.

---

## 🧠 Notas Técnicas por Fase

### Fase 0 — Servidor: que linguagem?

| Critério | C++17 | C# (.NET) | Go | Rust |
|---|---|---|---|---|
| Performance | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐ | ⭐⭐⭐⭐ | ⭐⭐⭐⭐⭐ |
| Produtividade | ⭐⭐ | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐ | ⭐⭐⭐ |
| ECS reuse (engine) | ⭐⭐⭐⭐⭐ | ⭐⭐ | ⭐ | ⭐⭐⭐ |
| Biblioteca madura rede | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐ | ⭐⭐⭐⭐ | ⭐⭐⭐ |
| Concorrência nativa | ⭐⭐⭐ | ⭐⭐⭐ | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐ |
| Dificuldade equipe | Alta | Baixa | Média | Alta |

**Recomendação inicial:** C++17 para reuso máximo do engine ECS + libs, ou C# se produtividade for prioridade.

### Fase 0 — Mapa: single instance vs open world?

| Abordagem | Prós | Contras |
|---|---|---|
| **Single map por servidor** | Simples, sem streaming, sem boundary, PT-like | Player limit por mapa, sem sensação de mundo único |
| **Open world streaming** | Mundo gigante, imersivo, Genshin-like | Streaming complexo, LOD, boundary entre chunks |

**Decisão postergada:** Prototipar single-map primeiro. Open world streaming pode ser adicionado depois.

### Fase 3 — Por que server-authoritative?

PristonTale sofre de hacks porque o cliente confiava nele mesmo:
- **Speed hack**: cliente move e servidor aceita
- **Teleport hack**: cliente define posição e servidor aceita
- **Damage hack**: cliente envia dano e servidor aplica
- **Item hack**: cliente cria item e servidor aceita

Nosso servidor **nunca confia no cliente**. O cliente é apenas um terminal de input (clicks) + render. Toda lógica roda no servidor.

### Fase 5 — Pipeline de Toon Shading

```
Artista (Blender)
    ↓
Textura Diffuse (albedo) + Ramp Texture (1D gradient)
    ↓
FBX Export
    ↓
TucanoFBXImporter → Mesh + Material
    ↓
Material custom (Toon.bsl)
    ├── DiffuseRamp.bslsi (include)
    ├── SpecularRamp.bslsi
    ├── RimLight.bslsi
    └── FaceSDF.bslsi (se personagem)
    ↓
RenderBeast → Deferred Toon Shading → Bloom → LUT → Output
```

---

## 🔗 Dependências Entre Fases

```
Fase 0 (Foundation)
    ↓
Fase 1 (Engine Core)
    ↓
Fase 2 (Gameplay Proto)  ───→  Fase 3 (Server Arch)
    ↓                              ↓
Fase 5 (Visual Polish)      Fase 4 (Content Systems)
    ↓                              ↓
    └────────→  Fase 6 (Launch) ←───┘
```

- Fase 5 (Visual) e Fase 4 (Content) podem rodar **em paralelo** após Fase 2
- Fase 6 depende de ambas

---

## 📌 Próximos Passos Imediatos

 1. **Decidir linguagem do servidor** (C++ vs C# vs Go vs Rust)
 2. **Decidir estratégia de mapa** (single-map vs open world)
 3. **Avaliar Steam GameNetworkingSockets** vs alternativa (ENet/libuv)
 4. **Avaliar FlatBuffers vs Protobuf** para protocolo de rede
 5. **Integrar Recast/Detour** para pathfinding
 6. **Setup Supabase** (schema contas + personagens)
 7. **Implementar Network::Update()** + connection state machine
 8. **Build prototype**: player move + monster AI + combat

---

## 📚 Referências

- [Tucano Engine Docs](Docs/)
- [PristonTale Architecture Audit](Docs/pt-audit.md)
- [ECS Design](Docs/ecs-design.md)
- [Network Protocol](Docs/network-protocol.md)
- [Content Schema](Docs/content-schema.md)

---

<p align="center">
  <i>Este roadmap é um documento vivo. Atualizado conforme o projeto evolui.</i><br>
  <i>Última atualização: Junho 2026</i>
</p>
