#include "global.h"
#include "test/test.h"
#include "trio_coop.h"
#include "event_data.h"
#include "constants/vars.h"

TEST("Trio co-op bridge keeps the existing save ABI and starts disconnected")
{
    EXPECT_EQ(sizeof(struct SaveBlock1), 15444);
    EXPECT_EQ(sizeof(struct SaveBlock2), 2864);
    EXPECT_EQ(sizeof(struct TrioCoopState), 24);
    EXPECT_EQ(sizeof(struct TrioCoopBridge), 80);
    TrioCoop_Init();
    EXPECT_EQ(gTrioCoopBridge.magic, TRIO_COOP_MAGIC);
    EXPECT_EQ(gTrioCoopBridge.enabled, 0);
    EXPECT_EQ(gTrioCoopBridge.visible, 0);
}

TEST("Trio co-op rejects unsafe remote coordinates, flags and avatar enums")
{
    struct TrioCoopState state = {.sequence = 1, .direction = 1};
    EXPECT(TrioCoop_StateIsValid(&state));
    state.gender = 2;
    EXPECT(!TrioCoop_StateIsValid(&state));
    state.gender = 0;
    state.x = -1;
    EXPECT(!TrioCoop_StateIsValid(&state));
    state.x = 1024;
    EXPECT(!TrioCoop_StateIsValid(&state));
    state.x = 0;
    state.offsetY = 17;
    EXPECT(!TrioCoop_StateIsValid(&state));
    state.offsetY = 0;
    state.flags = 0x80;
    EXPECT(!TrioCoop_StateIsValid(&state));
}

TEST("Trio co-op disconnected ticks preserve personal quest and wardrobe state")
{
    VarSet(VAR_ROUTE31_BIJUU_CHASE, 2);
    VarSet(VAR_TRIO_SEASONAL_WARDROBE, 0x0555);
    TrioCoop_Init();
    for (u32 i = 0; i < 200; i++)
        TrioCoop_Tick();
    EXPECT_EQ(VarGet(VAR_ROUTE31_BIJUU_CHASE), 2);
    EXPECT_EQ(VarGet(VAR_TRIO_SEASONAL_WARDROBE), 0x0555);
    EXPECT_EQ(gTrioCoopBridge.visible, 0);
    EXPECT_EQ(gTrioCoopBridge.age, TRIO_COOP_TIMEOUT);
}
