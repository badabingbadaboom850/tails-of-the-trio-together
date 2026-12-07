#include "global.h"
#include "trio_coop.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "main.h"
#include "overworld.h"
#include "pokemon.h"
#include "script.h"
#include "sprite.h"
#include "constants/event_object_movement.h"

_Static_assert(sizeof(struct TrioCoopState) == 24, "Co-op state ABI");
_Static_assert(sizeof(struct TrioCoopBridge) == 80, "Co-op bridge ABI");
_Static_assert(offsetof(struct TrioCoopBridge, incoming) == 40, "Co-op inbox ABI");

EWRAM_DATA volatile struct TrioCoopBridge gTrioCoopBridge = {};

static EWRAM_DATA u8 sPeerSprite = 0;
static EWRAM_DATA u8 sPeerGender = 0;
static EWRAM_DATA struct TrioCoopState sPeer = {};

static void PeerSpriteCallback(struct Sprite *sprite);

void TrioCoop_Init(void)
{
    memset((void *)&gTrioCoopBridge, 0, sizeof(gTrioCoopBridge));
    memset(&sPeer, 0, sizeof(sPeer));
    gTrioCoopBridge.magic = TRIO_COOP_MAGIC;
    gTrioCoopBridge.version = TRIO_COOP_VERSION;
    gTrioCoopBridge.bytes = sizeof(gTrioCoopBridge);
    gTrioCoopBridge.build = TRIO_COOP_BUILD;
    gTrioCoopBridge.spriteId = MAX_SPRITES;
    gTrioCoopBridge.age = TRIO_COOP_TIMEOUT;
    sPeerSprite = MAX_SPRITES;
    sPeerGender = 0xFF;
}

static bool32 OwnsSprite(void)
{
    return sPeerSprite < MAX_SPRITES
        && gSprites[sPeerSprite].inUse
        && gSprites[sPeerSprite].callback == PeerSpriteCallback;
}

static void RemovePeer(void)
{
    // Map loads/menus reset the sprite arena. Never destroy a reused slot.
    if (OwnsSprite())
        DestroySprite(&gSprites[sPeerSprite]);
    sPeerSprite = MAX_SPRITES;
    sPeerGender = 0xFF;
    gTrioCoopBridge.visible = FALSE;
    gTrioCoopBridge.spriteId = MAX_SPRITES;
}

bool32 TrioCoop_StateIsValid(const struct TrioCoopState *state)
{
    return state->sequence != 0
        && state->direction >= DIR_SOUTH && state->direction <= DIR_EAST
        && state->gender <= FEMALE && state->elevation <= 15
        && state->x >= 0 && state->y >= 0
        && state->x < 1024 && state->y < 1024
        && state->offsetX >= -16 && state->offsetX <= 16
        && state->offsetY >= -16 && state->offsetY <= 16
        && !(state->flags & ~(TRIO_COOP_ACTIVE | TRIO_COOP_BUSY | TRIO_COOP_MOVING));
}

static bool32 FieldIsReady(void)
{
    return gMain.callback2 == CB2_Overworld
        && gSaveBlock1Ptr != NULL && gMapHeader.mapLayout != NULL
        && gPlayerAvatar.objectEventId < OBJECT_EVENTS_COUNT
        && gPlayerAvatar.spriteId < MAX_SPRITES
        && gObjectEvents[gPlayerAvatar.objectEventId].active
        && gObjectEvents[gPlayerAvatar.objectEventId].isPlayer
        && gSprites[gPlayerAvatar.spriteId].inUse;
}

static void PublishLocal(void)
{
    struct TrioCoopState state = {};
    state.direction = DIR_SOUTH;
    state.sequence = gTrioCoopBridge.local.sequence + 1;
    if (state.sequence == 0)
        state.sequence = 1;
    if (FieldIsReady())
    {
        struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
        struct Sprite *sprite = &gSprites[gPlayerAvatar.spriteId];
        s16 tileX, tileY;
        SetSpritePosToMapCoords(player->currentCoords.x, player->currentCoords.y, &tileX, &tileY);
        state.layout = gSaveBlock1Ptr->mapLayoutId;
        state.mapGroup = gSaveBlock1Ptr->location.mapGroup;
        state.mapNum = gSaveBlock1Ptr->location.mapNum;
        state.x = player->currentCoords.x - MAP_OFFSET;
        state.y = player->currentCoords.y - MAP_OFFSET;
        state.offsetX = sprite->x - tileX - 8;
        state.offsetY = sprite->y - tileY - 16 - sprite->centerToCornerVecY;
        state.graphics = player->graphicsId;
        state.direction = player->facingDirection;
        state.elevation = player->currentElevation;
        state.gender = gPlayerAvatar.gender;
        state.flags = TRIO_COOP_ACTIVE;
        if (ScriptContext_IsEnabled() || player->invisible || sprite->invisible)
            state.flags |= TRIO_COOP_BUSY;
        if (player->singleMovementActive)
            state.flags |= TRIO_COOP_MOVING;
        if (gPlayerPartyCount)
            state.leadSpecies = GetMonData(&gPlayerParty[0], MON_DATA_SPECIES);
    }
    gTrioCoopBridge.local = state;
}

static bool32 PeerCanBeShown(void)
{
    return FieldIsReady()
        && !ScriptContext_IsEnabled()
        && gTrioCoopBridge.age < TRIO_COOP_TIMEOUT
        && (sPeer.flags & (TRIO_COOP_ACTIVE | TRIO_COOP_BUSY)) == TRIO_COOP_ACTIVE
        && sPeer.mapGroup == gSaveBlock1Ptr->location.mapGroup
        && sPeer.mapNum == gSaveBlock1Ptr->location.mapNum
        && sPeer.layout == gSaveBlock1Ptr->mapLayoutId
        && sPeer.x < gMapHeader.mapLayout->width
        && sPeer.y < gMapHeader.mapLayout->height;
}

static void PeerSpriteCallback(struct Sprite *sprite)
{
    s16 x, y;
    if (!gTrioCoopBridge.enabled || !PeerCanBeShown())
    {
        sprite->invisible = TRUE;
        return;
    }
    SetSpritePosToMapCoords(sPeer.x + MAP_OFFSET, sPeer.y + MAP_OFFSET, &x, &y);
    sprite->x = x + 8 + sPeer.offsetX;
    sprite->y = y + 16 + sprite->centerToCornerVecY + sPeer.offsetY;
    sprite->oam.priority = ElevationToPriority(sPeer.elevation);
    SetObjectSubpriorityByElevation(sPeer.elevation, sprite, 1);
    sprite->invisible = FALSE;
    StartSpriteAnimIfDifferent(sprite, (sPeer.flags & TRIO_COOP_MOVING)
        ? GetMoveDirectionAnimNum(sPeer.direction) : GetFaceDirectionAnimNum(sPeer.direction));
}

void TrioCoop_BeforeCallbacks(void)
{
    // Free graphics while the old field arena still exists (e.g. opening Bag).
    if (gMain.callback2 != CB2_Overworld)
        RemovePeer();
}

void TrioCoop_Tick(void)
{
    struct TrioCoopState incoming;
    PublishLocal();
    if (!gTrioCoopBridge.enabled)
    {
        RemovePeer();
        gTrioCoopBridge.age = TRIO_COOP_TIMEOUT;
        gTrioCoopBridge.receivedSequence = 0;
        sPeer.flags = 0;
        return;
    }
    if (gTrioCoopBridge.age < TRIO_COOP_TIMEOUT)
        gTrioCoopBridge.age++;
    // Transport writes payload first, sequence last, between emulated frames.
    incoming = gTrioCoopBridge.incoming;
    if (incoming.sequence != gTrioCoopBridge.receivedSequence)
    {
        gTrioCoopBridge.receivedSequence = incoming.sequence;
        if (TrioCoop_StateIsValid(&incoming))
        {
            sPeer = incoming;
            gTrioCoopBridge.age = 0;
        }
        else
        {
            sPeer.flags = 0;
            gTrioCoopBridge.rejected++;
        }
    }
    if (!PeerCanBeShown())
    {
        RemovePeer();
        return;
    }
    if (!OwnsSprite() || sPeerGender != sPeer.gender)
    {
        RemovePeer();
        // Use registered rival art. Never dereference a remote graphics ID.
        sPeerSprite = CreateObjectGraphicsSprite(
            GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, sPeer.gender),
            PeerSpriteCallback, 0, 0, 0);
        sPeerGender = sPeer.gender;
        if (sPeerSprite == MAX_SPRITES)
            return;
        gSprites[sPeerSprite].coordOffsetEnabled = TRUE;
    }
    PeerSpriteCallback(&gSprites[sPeerSprite]);
    gTrioCoopBridge.visible = TRUE;
    gTrioCoopBridge.spriteId = sPeerSprite;
    gTrioCoopBridge.renderedSequence = sPeer.sequence;
}
