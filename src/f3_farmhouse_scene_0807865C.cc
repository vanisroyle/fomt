#include "prelude.h"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

// NONMATCHING: faithful structure; matching build uses the original assembly
// in asm/code_0803EE94.s.
//
// func_0807865C constructs the farmhouse interior scene: allocates the
// 0x1ec-byte scene object, initializes its hardware context, message
// window, clock display and tile-object structures, preloads the animator
// frames and group tiles into the cache, builds the farm name strings,
// and registers the player, pet/horse, extra items, and shelf positions
// with func_080782EC.

EC void HardwareContext_Initialize(void *);
EC void TilePool_Initialize(void *);
EC void ResourcePool_Initialize(void *);
EC void TilePool_Destroy(void *, u32);
EC void ResourcePool_Destroy(void *, u32);
EC void CreateMessageWindow(void *, u32, u32, u32, u32, void *, void *);
EC void InitializeClockDisplay(void *);
EC void func_080756B0(void *);
EC void func_0805E6CC(void *, void const *);
EC void func_0805E760(void *, void *, u32);
EC void func_0805E790(void *, void *, u32);
EC void func_0805E824(void *, void *, u32, u32);
EC void func_080757E8(void *, void const *);
EC void func_080782EC(void *, u16 const *, u32);
EC void func_080D3BC0(u32);
EC void *malloc(u32);
EC void *__builtin_new(u32);
EC u32 GetName__C4Farm(void *);
EC void func_0800E924(void *, void const *);
EC u32 func_0800E934(void const *);
EC u32 func_0800E940(void const *);
EC void __5ActorRC5Actor(void *, void const *);
EC u32 func_0800F190(void const *);
EC u32 func_0800F204(void const *);
EC u32 func_0800F258(void const *);
EC void ItemCollection_GetExtraItems(void *, void const *);
EC u32 GetId__C7Article(u32);
EC i32 GetFirstSlotWithArticle__C8RucksackUi(void const *, u32);
EC void *GetShelf__C9FarmHouse(void *);
EC i32 GetFirstSlotWith__C5ShelfUi(void *, u32);

EC u8 vtable_unk_080E7BC0[];
EC u8 vtable_unk_080E7BB4[];
EC u8 gUnk_08728208[];
EC u8 gUnk_087537D0[];
EC u16 gUnk_080FC6C2[];
EC u8 gUnk_080FC6CC[];
EC u8 gUnk_080FC6D4[];
EC u8 gUnk_080FC6E8[];

static SECTION(".text.f3_0807865C") void AppendCapped0807865C(char * buffer, char const * text)
{
    u32 length = strlen(buffer);
    u32 room = 0x7f - length;
    if (room == 0)
    {
        return;
    }
    u32 copy = strlen(text);
    if (copy > room)
    {
        copy = room;
    }
    memcpy(buffer + length, text, copy);
    buffer[length + copy] = 0;
}

EC SECTION(".text.f3_0807865C") void * func_0807865C(void * object, void * arg1, void ** slot, void * arg3)
{
    u8 * self = static_cast<u8 *>(object);

    *reinterpret_cast<void **>(self) = vtable_unk_080E7BC0;

    u8 * scene = static_cast<u8 *>(__builtin_new(0x1ec));
    void * stolen = *slot;
    *slot = 0;

    HardwareContext_Initialize(scene);
    *reinterpret_cast<void **>(scene + 4) = vtable_unk_080E7BB4;
    *reinterpret_cast<void **>(scene + 8) = arg1;
    *reinterpret_cast<void **>(scene + 0xc) = stolen;
    *reinterpret_cast<void **>(scene + 0x10) = arg3;
    scene[0x14] = 0;

    u8 tilePool[4];
    u8 resourcePool[4];
    TilePool_Initialize(tilePool);
    ResourcePool_Initialize(resourcePool);
    CreateMessageWindow(scene + 0x18, 0, 0x1f, 0xf, 0, tilePool, resourcePool);
    ResourcePool_Destroy(resourcePool, 2);
    TilePool_Destroy(tilePool, 2);

    InitializeClockDisplay(scene + 0x1c);
    func_080756B0(scene + 0x20);
    func_0805E6CC(scene + 0x28, gUnk_08728208);
    func_0805E790(scene + 0x58, scene + 0x28, 0);
    func_0805E824(scene + 0x78, scene + 0x28, 0, 0x100);

    *reinterpret_cast<u32 *>(scene + 0x8c) = 0;
    *reinterpret_cast<u32 *>(scene + 0x90) = 0;
    *reinterpret_cast<u32 *>(scene + 0x94) = 0x28;
    scene[0x98] = 0;
    scene[0x118] = 0;
    *reinterpret_cast<u32 *>(scene + 0x198) = 0;

    func_0805E6CC(scene + 0x19c, gUnk_087537D0);
    *reinterpret_cast<u32 *>(scene + 0x1cc) = 0;
    *reinterpret_cast<u32 *>(scene + 0x1d0) = 0;
    *reinterpret_cast<u32 *>(scene + 0x1d8) = 0;

    // Sorted tree header at scene+0x1dc with one self-linked node.
    u8 * treeNode = static_cast<u8 *>(malloc(0x18));
    if (treeNode == 0)
    {
        func_080D3BC0(0x18);
    }
    *reinterpret_cast<u8 **>(scene + 0x1e0) = treeNode;
    *reinterpret_cast<u32 *>(scene + 0x1e4) = 0;
    *reinterpret_cast<u32 *>(scene + 0x1e8) = 0;
    treeNode[0] = 0;
    *reinterpret_cast<u32 *>(treeNode + 4) = 0;
    *reinterpret_cast<u8 **>(treeNode + 8) = treeNode;
    *reinterpret_cast<u8 **>(treeNode + 0xc) = treeNode;

    // Preload every animator frame into the tile cache.
    u32 frameCount = *reinterpret_cast<u16 *>(scene + 0x28 + 0x22);
    for (u32 i = 0; i < frameCount; i++)
    {
        u8 rendered[0x20] = {};
        func_0805E790(rendered, scene + 0x28, i);
        func_080757E8(scene + 0x20, rendered);
    }

    // Preload the shared group tiles.
    u16 groups[4];
    memcpy(groups, gUnk_080FC6C2, sizeof(groups));
    for (u32 group = 0; group <= 3; group++)
    {
        u32 pair[2] = {};
        func_0805E760(pair, scene + 0x19c, groups[group]);
        u32 data = pair[0];
        u32 count = 0;
        if (data != 0)
        {
            count = static_cast<u16>(pair[1]);
        }
        for (u32 i = 0; i < count; i++)
        {
            u8 rendered[0x20] = {};
            func_0805E790(rendered, scene + 0x19c, reinterpret_cast<u16 *>(data)[i]);
            func_080757E8(scene + 0x20, rendered);
        }
    }

    // Build the farm name strings in the two line buffers.
    u8 * gameState = *reinterpret_cast<u8 **>(scene + 8);
    char const * farmName = reinterpret_cast<char const *>(GetName__C4Farm(gameState + 0x14));
    AppendCapped0807865C(reinterpret_cast<char *>(scene + 0x98), farmName);
    AppendCapped0807865C(reinterpret_cast<char *>(scene + 0x98), reinterpret_cast<char const *>(gUnk_080FC6CC));
    AppendCapped0807865C(reinterpret_cast<char *>(scene + 0x98), reinterpret_cast<char const *>(gUnk_080FC6D4));
    farmName = reinterpret_cast<char const *>(GetName__C4Farm(gameState + 0x14));
    AppendCapped0807865C(reinterpret_cast<char *>(scene + 0x118), farmName);
    AppendCapped0807865C(reinterpret_cast<char *>(scene + 0x118), reinterpret_cast<char const *>(gUnk_080FC6E8));

    // Register the interactive tile objects.
    u16 position[8] = {};
    func_0800E924(position, gameState + 0x1bd8);
    func_080782EC(scene, position, 0);

    if ((gameState[0x219c] & 0x10) == 0)
    {
        __5ActorRC5Actor(position, gameState + 0x1c70);
        func_080782EC(scene, position, 1);
    }

    if (func_0800E934(gameState + 0x1bd8) != 0)
    {
        if (func_0800F190(gameState + 0x1c2c) != 0 || func_0800F204(gameState + 0x1c2c) != 4)
        {
            ItemCollection_GetExtraItems(position, gameState + 0x1ca0);
            func_080782EC(scene, position, 3);
        }
    }

    if (func_0800E940(gameState + 0x1bd8) != 0)
    {
        bool check = func_0800F190(gameState + 0x1c2c) != 0;
        if (!check && func_0800F204(gameState + 0x1c2c) == 1)
        {
            if (GetId__C7Article(func_0800F258(gameState + 0x1c2c)) != 0x35)
            {
                check = true;
            }
        }
        if (check && GetFirstSlotWithArticle__C8RucksackUi(gameState + 0x1c38, 0x35) < 0)
        {
            void * shelf = GetShelf__C9FarmHouse(gameState + 0x1f4);
            if (shelf == 0 || GetFirstSlotWith__C5ShelfUi(shelf, 0x35) < 0)
            {
                func_080782EC(scene, reinterpret_cast<u16 const *>(gameState + 0x1ccc), 2);
            }
            else
            {
                position[0] = (position[0] & 0xfc00) | 0x1d;
                reinterpret_cast<u8 *>(position)[1] &= 3;
                position[1] &= 0xfc00;
                reinterpret_cast<u8 *>(position)[3] &= 3;
                position[2] &= 0xfc00;
                func_080782EC(scene, position, 2);
            }
        }
    }

    if (stolen != 0)
    {
        void ** vtable = *reinterpret_cast<void ***>(stolen);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(stolen, 3);
    }
    *reinterpret_cast<u8 **>(self + 4) = scene;
    if (*slot != 0)
    {
        void * remaining = *slot;
        void ** vtable = *reinterpret_cast<void ***>(remaining);
        (*reinterpret_cast<void (**)(void *, u32)>(vtable + 2))(remaining, 3);
    }

    return object;
}

#endif
