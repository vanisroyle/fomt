#include "saved_script_events.hh"
#include <string.h>

#if defined(NONMATCHING) && NONMATCHING != 0

EC u8 * CopyFarmSavePayload(u8 *, u8 const *);
EC u8 * CopySavedActorSlotCollections(u8 *, u8 const *);
EC u8 * CopySavedFarmer(u8 *, u8 const *);
EC u8 * CopyAnimalSaveFields(u8 *, u8 const *);

EC SavedScriptEvents * CopySavedScriptEvents(SavedScriptEvents *, SavedScriptEvents const *)
    asm("func_080D44D4") SECTION(".text.linkonce.before_animal_assignment.080D44D4");

EC SavedScriptEvents * CopySavedScriptEvents(SavedScriptEvents * events, SavedScriptEvents const * saved)
{
    events->pendingCount = 0;
    u32 pendingCount = saved->pendingCount;
    if (pendingCount != 0)
        memmove(events->pendingIds, saved->pendingIds, pendingCount * sizeof(events->pendingIds[0]));
    events->pendingCount = pendingCount;
    events->selectedId = saved->selectedId;

    u8 * progress = reinterpret_cast<u8 *>(&events->packedProgress);
    u8 const * savedProgress = reinterpret_cast<u8 const *>(&saved->packedProgress);
    enum { PreserveHighBit = 0x22 - 0x0E, PreserveLowNibble = 0x23 - 0x0E };
    memcpy(progress, savedProgress, PreserveHighBit);
    progress[PreserveHighBit] = (progress[PreserveHighBit] & 0x80) | (savedProgress[PreserveHighBit] & 0x7F);
    progress[PreserveLowNibble] = (progress[PreserveLowNibble] & 0x0F) | (savedProgress[PreserveLowNibble] & 0xF0);
    memcpy(progress + PreserveLowNibble + 1, savedProgress + PreserveLowNibble + 1,
           sizeof(events->packedProgress) - PreserveLowNibble - 1);
    return events;
}

EC u8 * CopySavedNpcRoster(u8 *, u8 const *)
    asm("func_080D60B0") SECTION(".text.linkonce.before_animal_assignment.080D60B0");

EC u8 * CopySavedNpcRoster(u8 * roster, u8 const * saved)
{
    memcpy(roster, saved, 3);
    roster[3] = (roster[3] & 0xE0) | (saved[3] & 0x1F);
    memcpy(roster + 4, saved + 4, 0x14);
    strcpy(reinterpret_cast<char *>(roster + 0x18), reinterpret_cast<char const *>(saved + 0x18));
    roster[0x28] = saved[0x28];
    roster[0x29] = saved[0x29];
    roster[0x2A] = (roster[0x2A] & 0xFE) | (saved[0x2A] & 1);
    memcpy(roster + 0x2C, saved + 0x2C, 0x475 - 0x2C);
    return roster;
}

EC u8 * RestoreSaveData(u8 *, u8 const *)
    asm("func_080D4178") SECTION(".text.linkonce.before_animal_assignment.080D4178");

EC u8 * RestoreSaveData(u8 * save, u8 const * saved)
{
    memcpy(save, saved, 4);
    save[4] = (save[4] & 0xFE) | (saved[4] & 1);
    memcpy(save + 8, saved + 8, 0xC);
    CopyFarmSavePayload(save + 0x14, saved + 0x14);
    CopySavedActorSlotCollections(save + 0x1AA8, saved + 0x1AA8);
    CopySavedFarmer(save + 0x1BD8, saved + 0x1BD8);
    CopyAnimalSaveFields(save + 0x1C70, saved + 0x1C70);

    u32 & visitedCount = *reinterpret_cast<u32 *>(save + 0x1CA0);
    visitedCount = 0;
    u32 savedVisitedCount = *reinterpret_cast<u32 const *>(saved + 0x1CA0);
    for (u32 index = 0; index < savedVisitedCount; ++index)
        save[0x1CA4 + index] = saved[0x1CA4 + index];
    visitedCount = savedVisitedCount;
    memcpy(save + 0x1CC4, saved + 0x1CC4, 6);
    memcpy(save + 0x1CCC, saved + 0x1CCC, 6);
    CopySavedNpcRoster(save + 0x1CD4, saved + 0x1CD4);
    CopySavedScriptEvents(reinterpret_cast<SavedScriptEvents *>(save + 0x214C),
                          reinterpret_cast<SavedScriptEvents const *>(saved + 0x214C));

    enum { NamedRecords = 0x21CC, FirstName = 0x14, NameStride = 0x10, NameCount = 3 };
    memcpy(save + NamedRecords, saved + NamedRecords, FirstName);
    for (u32 name = 0; name < NameCount; ++name)
    {
        u32 offset = NamedRecords + FirstName + name * NameStride;
        strcpy(reinterpret_cast<char *>(save + offset), reinterpret_cast<char const *>(saved + offset));
    }

    memcpy(save + 0x2210, saved + 0x2210, 0x34C6 - 0x2210);
    memcpy(save + 0x34C8, saved + 0x34C8, 0x34F4 - 0x34C8);
    return save;
}

#endif
