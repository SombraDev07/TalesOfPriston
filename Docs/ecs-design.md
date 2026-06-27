# ECS Design

> Entity-Component-System architecture for Tales of Priston.
> Based on EnTT archetype sparse sets (B3DRegistry from Tucano Engine).

## Component Schema

### Transform
```
Position     : Vector3
Rotation     : Quaternion
Scale        : Vector3 (default 1)
PreviousPos  : Vector3 (for interpolation)
```

### Stats
```
Health       : float
MaxHealth    : float
Mana         : float
MaxMana      : float
Stamina      : float
Strength     : int
Dexterity    : int
Intelligence : int
Accuracy     : int
Evasion      : int
Speed        : float
```

### Combat
```
BaseDamage      : int
AttackRange     : float
AttackCooldown  : float
LastAttackTime  : float
TargetEntity    : EntityHandle (optional)
CombatState     : enum (Idle, Attacking, Casting, Hit, Dead)
```

### AI
```
AIState         : enum (Idle, Patrol, Chase, Attack, Return, Flee)
PatrolCenter    : Vector3
PatrolRadius    : float
AggroRange      : float
DeaggroRange    : float
BehaviorTree    : string (path to BT JSON)
Blackboard      : Map<string, Variant>
```

### Inventory
```
Slots           : array<ItemSlot, MAX_INVENTORY>
Gold            : int
Weight          : float
MaxWeight       : float
```

### Equipment
```
Weapon          : ItemHandle (optional)
Armor           : ItemHandle (optional)
Accessory1      : ItemHandle (optional)
Accessory2      : ItemHandle (optional)
```

### Player
```
AccountId       : string
CharacterName   : string
Level           : int
Experience      : int
PartyId         : int (optional)
```

### Monster
```
MonsterId       : string (JSON config key)
SpawnPosition   : Vector3
RespawnTimer    : float
LootTable       : string (JSON key)
```

### Network
```
OwnerConnection : int (connection ID, -1 for server-only)
LastSyncTime    : float
DirtyFlags      : bitmask
```

## System Pipeline

### Client
```
1. NetworkSystem     : Receive server state → update local ECS
2. InputSystem       : Poll input → send commands to server
3. InterpolationSystem: Smooth visual positions
4. AnimationSystem   : Update animation states
5. ParticleSystem    : Simulate particles
6. RenderSystem      : Draw scene
```

### Server
```
1. NetworkReceive   : Collect client inputs
2. MovementSystem   : Validate + apply movement
3. AISystem         : Update monster behavior trees
4. CombatSystem     : Process attacks, calculate damage
5. SkillSystem      : Process skill activations
6. LootSystem       : Generate drops
7. QuestSystem      : Track quest progress
8. NetworkSend      : Broadcast state to relevant clients
```
