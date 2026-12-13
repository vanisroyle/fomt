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

#endif
