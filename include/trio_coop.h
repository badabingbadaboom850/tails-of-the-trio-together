#ifndef GUARD_TRIO_COOP_H
#define GUARD_TRIO_COOP_H

// Transport ABI only. Nothing in this file is stored in a save block.
#define TRIO_COOP_MAGIC 0x504F4354 // "TCOP", little endian
#define TRIO_COOP_VERSION 1
#define TRIO_COOP_BUILD 0x08007203
#define TRIO_COOP_ACTIVE (1 << 0)
#define TRIO_COOP_BUSY (1 << 1)
#define TRIO_COOP_MOVING (1 << 2)
#define TRIO_COOP_TIMEOUT 180

struct TrioCoopState
{
    u32 sequence;
    u16 layout;
    s16 x;
    s16 y;
    s8 offsetX;
    s8 offsetY;
    u16 graphics;
    u8 mapGroup;
    u8 mapNum;
    u8 direction;
    u8 elevation;
    u8 gender;
    u8 flags;
    u16 leadSpecies;
    u16 reserved;
};

struct TrioCoopBridge
{
    u32 magic;
    u16 version;
    u16 bytes;
    u32 build;
    u32 enabled;
    struct TrioCoopState local;
    struct TrioCoopState incoming;
    u32 receivedSequence;
    u32 renderedSequence;
    u16 age;
    u8 visible;
    u8 spriteId;
    u32 rejected;
};

extern volatile struct TrioCoopBridge gTrioCoopBridge;
void TrioCoop_Init(void);
void TrioCoop_Tick(void);
void TrioCoop_BeforeCallbacks(void);
bool32 TrioCoop_StateIsValid(const struct TrioCoopState *state);

#endif
