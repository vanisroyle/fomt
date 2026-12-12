#include "new_game.hh"

#include "dma_queue.hh"

#include <stdlib.h>
#include <string.h>

extern char gNewGameMenuSceneVtable[] __asm__("vtable_unk_080E5A68");
extern char gNewGameSetupSceneVtable[] __asm__("vtable_unk_080E5A88");
extern char gNewGameChoiceDialogSceneVtable[] __asm__("vtable_unk_080E5AA4");
extern char gNameEntrySceneVtable[] __asm__("vtable_unk_080E5AC0");
extern char gNewGameSetupTransitionVtable[] __asm__("vtable_unk_080E5A3C");
extern char gNewGameChoiceDialogTaskVtable[] __asm__("vtable_unk_080E5A98");
extern char gNameEntrySceneTaskVtable[] __asm__("vtable_unk_080E5AB4");

EC void * __builtin_new(size_t size);
EC NewGameRenderTask * NameEntryScene_CreateTask(void * storage, void * promptText, u32 initialNameAddress);
EC void Scene_DestroyBase(void * self, int destructorFlags);
EC NewGameRenderTask * NewGameMenu_CreateTask(void * storage, void * gameData, void * transitionOwner);
EC NewGameRenderTask * NewGameChoiceDialog_CreateTask(void * storage, char const * farmerName, u32 birthday, char const * farmName, char const * dogName);
EC void DestroyMessageWindow(void * self, int destructorFlags);
EC void HardwareContext_Destroy(void * self, int destructorFlags);
EC void * HardwareContext_GetState(void * self);
EC void * HardwareContext_GetOamBuffer(void * self);
EC void * HardwareContext_GetDisplayRegisters(void * self);
EC void * HardwareContext_GetFrameTasks(void * self);
EC void * HardwareContext_GetVBlankTasks(void * self);
EC unsigned int UpdateMessageWindow(void * dialog, void * renderContext, void * oamBuffer, void * displayRegisters, void * renderJobs, void * frameJobs, void * textSound);
EC int GetMessageWindowPhase(void * self);
EC void OpenMessageWindow(void * self);
EC void CloseMessageWindow(void * self);
EC unsigned int GetMessageWindowSelection(void * self);
EC void ConfigureMessageWindowPromptChoices(void * dialog, char const * promptText, char const * firstChoice, char const * secondChoice, u32 promptParameter, u32 firstChoiceParameter, u32 secondChoiceParameter);
extern char gNewGameChoiceConfirmationPrompt[] __asm__("gUnk_080E8998");
extern char gNewGameChoiceConfirmationYes[] __asm__("gUnk_080E89A4");
extern char gNewGameChoiceConfirmationNo[] __asm__("gUnk_080E89A8");
extern char gNameEntrySceneConfirmationPrompt[] __asm__("gUnk_080E8C2C");
extern char gNameEntrySceneConfirmationYes[] __asm__("gUnk_080E8C44");
extern char gNameEntrySceneConfirmationNo[] __asm__("gUnk_080E8C48");

struct ALIGN(4) NameEntrySceneKeySnapshot
{
    enum { FACE_BANK, SHOULDER_BANK };
    enum { A_BUTTON = 1, B_BUTTON = 2, START_BUTTON = 8, L_BUTTON = 2, R_BUTTON = 1 };
    u8 bytes[4];
    NameEntrySceneKeySnapshot(u32 bits) { *reinterpret_cast<u32 *>(bytes) = bits; }
    NameEntrySceneKeySnapshot(NameEntrySceneKeySnapshot const & source)
    {
        memcpy(bytes, source.bytes, sizeof(bytes));
    }
};

EC u32 NameEntryScene_GetRepeatedKeyBits(void * self) __asm__("HardwareContext_GetRepeatedKeys");
EC void AudioPlayer_StartSong(void * player, u16 song);
EC void NameEntryScene_MoveCursor(NameEntrySceneTask * self);
EC void NameEntryScene_InsertCharacter(NameEntrySceneTask * self);

EC void NameEntryScene_HandleInput(NameEntrySceneTask * self) SECTION(".text.func_08006CDC");
EC void NameEntryScene_HandleInput(NameEntrySceneTask * self)
{
    if (self->confirmationMode != 0)
        return;
    NameEntryScene_MoveCursor(self);
    NameEntrySceneKeySnapshot keys(NameEntryScene_GetRepeatedKeyBits(self));
    if ((keys.bytes[NameEntrySceneKeySnapshot::FACE_BANK] & NameEntrySceneKeySnapshot::A_BUTTON) != 0)
    {
        if (self->cursorRow <= 5)
        {
            AudioPlayer_StartSong(&self->inputSound, 0x6A);
            NameEntryScene_InsertCharacter(self);
        }
        else
        {
            // Bottom-row groups select next page, previous page, or confirmation.
            u8 column = self->cursorColumn;
            if (self->cursorColumn <= 4)
            {
                if (self->keyboardPage == 2)
                    self->keyboardPage = 0;
                else
                    ++self->keyboardPage;
                self->keyboardDirty = 1;
                AudioPlayer_StartSong(&self->inputSound, 0xCA);
            }
            else if (static_cast<u8>(column - 5) <= 4)
            {
                if (self->keyboardPage == 0)
                    self->keyboardPage = 2;
                else
                    --self->keyboardPage;
                self->keyboardDirty = 1;
                AudioPlayer_StartSong(&self->inputSound, 0xCA);
            }
            else if (NameEntryScene_PrepareConfirmedName(self))
            {
                self->confirmationMode = 1;
                AudioPlayer_StartSong(&self->inputSound, 0xC5);
            }
            else
                AudioPlayer_StartSong(&self->inputSound, 0xC7);
        }
    }
    else if ((keys.bytes[NameEntrySceneKeySnapshot::FACE_BANK] & NameEntrySceneKeySnapshot::B_BUTTON) != 0)
    {
        if (self->charIndex != 0)
        {
            --self->charIndex;
            NameEntryScene_DeleteCharacter(self, self->charIndex);
            AudioPlayer_StartSong(&self->inputSound, 0x6C);
        }
        else
        {
            u8 emptySlots = 0;
            for (int index = 0; index <= 11; ++index)
                if (self->enteredName[index] == '_')
                    ++emptySlots;
            if (emptySlots == 12)
                AudioPlayer_StartSong(&self->inputSound, 0xC7);
            else
            {
                NameEntryScene_DeleteCharacter(self, 0);
                AudioPlayer_StartSong(&self->inputSound, 0x6C);
            }
        }
    }
    else if ((keys.bytes[NameEntrySceneKeySnapshot::FACE_BANK] & NameEntrySceneKeySnapshot::START_BUTTON) != 0)
    {
        if (self->cursorRow == 6 && self->cursorColumn > 9 && self->cursorColumn <= 14)
        {
            if (NameEntryScene_PrepareConfirmedName(self))
                self->confirmationMode = 1;
            AudioPlayer_StartSong(&self->inputSound, 0xC5);
        }
        else
        {
            self->cursorColumn = 12;
            self->cursorRow = 6;
            AudioPlayer_StartSong(&self->inputSound, 0xCB);
        }
    }
    else if ((keys.bytes[NameEntrySceneKeySnapshot::SHOULDER_BANK] & NameEntrySceneKeySnapshot::L_BUTTON) != 0)
    {
        if (self->charIndex != 0)
            --self->charIndex;
        AudioPlayer_StartSong(&self->inputSound, 0xCB);
    }
    else if ((keys.bytes[NameEntrySceneKeySnapshot::SHOULDER_BANK] & NameEntrySceneKeySnapshot::R_BUTTON) != 0)
    {
        if (self->charIndex != 11)
            ++self->charIndex;
        AudioPlayer_StartSong(&self->inputSound, 0xCB);
    }
}


EC void func_08006CDC(NameEntrySceneTask * self) ALIAS(NameEntryScene_HandleInput);

EC void NameEntryScene_UpdateCursor(NameEntrySceneTask * self) SECTION(".text.func_080068CC");
EC void NameEntryScene_UpdateCursor(NameEntrySceneTask * self)
{
    self->caretAttributes.x = 0x90 + self->charIndex * 8;
    self->caretAttributes.y = 8;
    if (self->cursorRow <= 5)
    {
        self->cursorAttributes.x = self->cursorColumn * 16;
        self->cursorAttributes.y = self->cursorRow * 16 + 32;
        self->cursorAttributes.size = 0;
        self->cursorAttributes.shape = 2;
    }
    else
    {
        // Five logical columns share each wide action-button cursor.
        u8 group = 0;
        u8 column = self->cursorColumn;
        while (column > 4)
        {
            column -= 5;
            ++group;
        }
        self->cursorAttributes.x = group * 80 + 24;
        self->cursorAttributes.y = 136;
        self->cursorAttributes.size = 2;
        self->cursorAttributes.shape = 1;
    }
}

EC void func_080068CC(NameEntrySceneTask * self) ALIAS(NameEntryScene_UpdateCursor);

EC void NewGameMenu_PositionCursorSprite(NewGameMenuTask * self, int option, NewGameOamSprite source) SECTION(".text.func_08003E88");
EC void NewGameMenu_PositionCursorSprite(NewGameMenuTask * self, int option, NewGameOamSprite source)
{
    // Options 0 and 1 share the cursor's first visual row.
    if (option == 1)
        option = 0;
    NewGameOamSprite sprite = source;
    sprite.attributes.y += 8 + (option * 2 + 1) * 8;
    sprite.attributes.x += 16;
    static_cast<NewGameOamSpriteBuffer *>(HardwareContext_GetOamBuffer(self))->WriteSprite(6, sprite);
}

EC void func_08003E88(NewGameMenuTask * self, int option, NewGameOamSprite source) ALIAS(NewGameMenu_PositionCursorSprite);

EC void NewGameMenu_PositionOptionSprite(NewGameMenuTask * self, int option, NewGameOamSprite sprite) SECTION(".text.func_08003DF0");
EC void NewGameMenu_PositionOptionSprite(NewGameMenuTask * self, int option, NewGameOamSprite sprite)
{
    sprite.attributes.y += 8 + (option * 2 + 1) * 8;
    sprite.attributes.x += 128 + (self->optionValues[option] != 0 ? 64 : 0);
    // OBJ mode 2 hides the inactive second option.
    if (option == 1 && self->selectedItem != 1)
        sprite.attributes.objectMode = 2;
    static_cast<NewGameOamSpriteBuffer *>(HardwareContext_GetOamBuffer(self))->WriteSprite(option, sprite);
}

EC void func_08003DF0(NewGameMenuTask * self, int option, NewGameOamSprite sprite) ALIAS(NewGameMenu_PositionOptionSprite);

EC void NameEntryScene_UpdateConfirmationDialog(NameEntrySceneTask * self) SECTION(".text.func_08006ED8");
EC void NameEntryScene_UpdateConfirmationDialog(NameEntrySceneTask * self)
{
    if (self->confirmationMode == 0)
        return;
    int previousPhase = GetMessageWindowPhase(self->dialog);
    void * dialog = self->dialog;
    void * renderContext = HardwareContext_GetState(self);
    void * oamBuffer = HardwareContext_GetOamBuffer(self);
    void * displayRegisters = HardwareContext_GetDisplayRegisters(self);
    void * renderJobs = HardwareContext_GetFrameTasks(self);
    void * frameJobs = HardwareContext_GetVBlankTasks(self);
    void * textSound = &self->textSound;
    switch (UpdateMessageWindow(dialog, renderContext, oamBuffer, displayRegisters, renderJobs, frameJobs, textSound))
    {
    case 0:
        if (self->cancelPending != 0)
        {
            self->confirmationMode = 0;
            self->cancelPending = 0;
        }
        if (self->acceptPending != 0)
        {
            // Commit the normalized name only after the confirmation dialog closes.
            self->acceptPending = 0;
            self->finished = 1;
            strcpy(self->enteredName, self->confirmedName);
        }
        OpenMessageWindow(self->dialog);
        break;
    case 1: break;
    case 2: break;
    case 3:
        switch (previousPhase)
        {
        case 4: case 5: break;
        default:
            CloseMessageWindow(self->dialog);
            break;
        case 1:
            if (self->confirmationMode == 1)
                ConfigureMessageWindowPromptChoices(self->dialog, gNameEntrySceneConfirmationPrompt, gNameEntrySceneConfirmationYes, gNameEntrySceneConfirmationNo, 0, 0, 0);
            break;
        case 6:
            switch (GetMessageWindowSelection(self->dialog))
            {
            case 1: self->acceptPending = 1; break;
            case 2: self->cancelPending = 1; break;
            }
            break;
        }
        break;
    case 4: break;
    case 5: break;
    case 6: break;
    }
}

EC void NewGameChoiceDialog_Update(NewGameChoiceDialogTask * self) SECTION(".text.func_08005800");
EC void NewGameChoiceDialog_Update(NewGameChoiceDialogTask * self)
{
    int previousPhase = GetMessageWindowPhase(self->dialog);
    void * dialog = self->dialog;
    void * renderContext = HardwareContext_GetState(self);
    void * oamBuffer = HardwareContext_GetOamBuffer(self);
    void * displayRegisters = HardwareContext_GetDisplayRegisters(self);
    void * renderJobs = HardwareContext_GetFrameTasks(self);
    void * frameJobs = HardwareContext_GetVBlankTasks(self);
    void * textSound = &self->textSound;
    switch (UpdateMessageWindow(dialog, renderContext, oamBuffer, displayRegisters, renderJobs, frameJobs, textSound))
    {
    case 0:
        if (self->choiceMade != 0)
            self->closed = 1;
        OpenMessageWindow(self->dialog);
        break;
    case 1: break;
    case 2: break;
    case 3:
        switch (previousPhase)
        {
        case 4: case 5: break;
        default:
            CloseMessageWindow(self->dialog);
            break;
        case 1:
            ConfigureMessageWindowPromptChoices(self->dialog, gNewGameChoiceConfirmationPrompt, gNewGameChoiceConfirmationYes, gNewGameChoiceConfirmationNo, 0, 0, 0);
            break;
        case 6:
            switch (GetMessageWindowSelection(self->dialog))
            {
            case 0: break;
            case 1:
                self->MarkChoiceMade();
                self->SetAccepted(true);
                break;
            case 2:
                self->MarkChoiceMade();
                self->SetAccepted(false);
                break;
            case 3: break;
            case 4: break;
            case 5: break;
            case 6: break;
            }
            break;
        }
        break;
    case 4: break;
    case 5: break;
    case 6: break;
    }
}
EC void SetMessageWindowTextOptions(void * dialog, char const * text, int textParameter, int layoutParameter);

extern char gNewGameMenuReadDescription[] __asm__("gUnk_080E8770");
extern char gNewGameMenuWriteDescription[] __asm__("gUnk_080E877C");
extern char gNewGameMenuEmptySaveSlotDescription[] __asm__("gUnk_080E878C");
extern char gNewGameMenuControlSchemeDescription[] __asm__("gUnk_080E87A4");
extern char gNewGameMenuClockOptionDescription[] __asm__("gUnk_080E87FC");
extern char gNewGameMenuPortraitOptionDescription[] __asm__("gUnk_080E8828");
extern char gNewGameMenuSpeakerNameOptionDescription[] __asm__("gUnk_080E8878");
extern char gNewGameMenuEmptyDescription[] __asm__("gUnk_080E86C0");

EC void NewGameMenu_UpdateDescription(NewGameMenuTask * self) SECTION(".text.func_08003EEC");
EC void NewGameMenu_UpdateDescription(NewGameMenuTask * self)
{
    char const * text = nullptr;
    switch (self->selectedItem)
    {
    case 0:
        text = self->optionValues[0] != 0 ? gNewGameMenuReadDescription : gNewGameMenuWriteDescription;
        break;
    case 1:
        text = !self->saveSummaries[self->optionValues[1]].IsEmpty() ? self->saveSummaries[self->optionValues[1]].CStr() : gNewGameMenuEmptySaveSlotDescription;
        break;
    case 2: text = gNewGameMenuControlSchemeDescription; break;
    case 3: text = gNewGameMenuClockOptionDescription; break;
    case 4: text = gNewGameMenuPortraitOptionDescription; break;
    case 5: text = gNewGameMenuSpeakerNameOptionDescription; break;
    }
    SetMessageWindowTextOptions(reinterpret_cast<char *>(self) + 0x10, text != nullptr ? text : gNewGameMenuEmptyDescription, 0, 0);
}

EC void NameEntryScene_SubmitSprites(NameEntrySceneTask * self) SECTION(".text.func_08006858");
EC void NameEntryScene_SubmitSprites(NameEntrySceneTask * self)
{
    if (self->confirmationMode == 0)
    {
        NewGameOamSpriteBuffer * oamBuffer = static_cast<NewGameOamSpriteBuffer *>(HardwareContext_GetOamBuffer(self));
        u32 const & positionAndShape = self->cursorPositionAndShape;
        unsigned int spriteIndex = oamBuffer->spriteCount;
        if (spriteIndex < 128)
        {
            NewGameOamSprite & oamEntry = oamBuffer->SpriteAt(spriteIndex);
            oamEntry.positionAndShape = positionAndShape;
            oamEntry.tileAndPalette = self->cursorTileAndPalette;
            oamBuffer->spriteCount = spriteIndex + 1;
        }
    }
    NewGameOamSpriteBuffer * oamBuffer = static_cast<NewGameOamSpriteBuffer *>(HardwareContext_GetOamBuffer(self));
    u32 const & positionAndShape = self->caretPositionAndShape;
    unsigned int spriteIndex = oamBuffer->spriteCount;
    if (spriteIndex < 128)
    {
        NewGameOamSprite & oamEntry = oamBuffer->SpriteAt(spriteIndex);
        oamEntry.positionAndShape = positionAndShape;
        oamEntry.tileAndPalette = self->caretTileAndPalette;
        oamBuffer->spriteCount = spriteIndex + 1;
    }
}

EC void NewGameMenu_UpdateMessage(char * self) SECTION(".text.func_08003C28");
EC void NewGameMenu_UpdateMessage(char * self)
{
    void * renderContext = HardwareContext_GetState(self);
    void * oamBuffer = HardwareContext_GetOamBuffer(self);
    void * displayRegisters = HardwareContext_GetDisplayRegisters(self);
    void * renderJobs = HardwareContext_GetFrameTasks(self);
    void * frameJobs = HardwareContext_GetVBlankTasks(self);
    void * dialog = self + 0x10;
    void * textSound = self + 0x14;
    UpdateMessageWindow(dialog, renderContext, oamBuffer, displayRegisters, renderJobs, frameJobs, textSound);
}

EC NewGameSceneTaskOwner * NewGameMenuScene_Initialize(NewGameSceneTaskOwner * self) SECTION(".text.func_08004B58");
EC NewGameSceneTaskOwner * NewGameMenuScene_Initialize(NewGameSceneTaskOwner * self)
{
    self->vtable = gNewGameMenuSceneVtable;
    void ** initialTransition = static_cast<void **>(__builtin_new(4));
    *initialTransition = gNewGameSetupTransitionVtable;
    void * transitionOwner = initialTransition;
    self->task = NewGameMenu_CreateTask(__builtin_new(0x1A0), nullptr, &transitionOwner);
    return self;
}

EC NewGameSceneTaskOwner * NewGameMenuScene_InitializeWithTransition(NewGameSceneTaskOwner * self, void * gameData, NewGameSceneTransitionOwner & transitionOwner) SECTION(".text.func_08004B94");
EC NewGameSceneTaskOwner * NewGameMenuScene_InitializeWithTransition(NewGameSceneTaskOwner * self, void * gameData, NewGameSceneTransitionOwner & transitionOwner)
{
    self->vtable = gNewGameMenuSceneVtable;
    AUnk_0800080C * releasedTransition = transitionOwner.Release();
    self->task = NewGameMenu_CreateTask(__builtin_new(0x1A0), gameData, &releasedTransition);
    delete transitionOwner.transition;
    return self;
}

EC void NewGameChoiceDialog_DestroyTask(NewGameChoiceDialogTaskLifetime * self, int destructorFlags) SECTION(".text.func_080050C8");
EC void NewGameChoiceDialog_DestroyTask(NewGameChoiceDialogTaskLifetime * self, int destructorFlags)
{
    self->vtable = gNewGameChoiceDialogTaskVtable;
    if (self->dialog != nullptr)
        DestroyMessageWindow(self->dialog, 3);
    HardwareContext_Destroy(self, destructorFlags);
}

EC NewGameSceneTaskOwner * NewGameChoiceDialogScene_Initialize(NewGameSceneTaskOwner * self, void * farmerName, void * packedBirthday, u32 farmNameAddress, u32 dogNameAddress) SECTION(".text.func_0800598C");
EC NewGameSceneTaskOwner * NewGameChoiceDialogScene_Initialize(NewGameSceneTaskOwner * self, void * farmerName, void * packedBirthday, u32 farmNameAddress, u32 dogNameAddress)
{
    self->vtable = gNewGameChoiceDialogSceneVtable;
    self->task = NewGameChoiceDialog_CreateTask(__builtin_new(0x1A78), reinterpret_cast<char const *>(farmerName),
        reinterpret_cast<u32>(packedBirthday), reinterpret_cast<char const *>(farmNameAddress), reinterpret_cast<char const *>(dogNameAddress));
    return self;
}

EC void NameEntryScene_DestroyTask(NameEntrySceneTaskLifetime * self, int destructorFlags) SECTION(".text.func_08005B38");
EC void NameEntryScene_DestroyTask(NameEntrySceneTaskLifetime * self, int destructorFlags)
{
    self->vtable = gNameEntrySceneTaskVtable;
    if (self->dialog != nullptr)
        DestroyMessageWindow(self->dialog, 3);
    HardwareContext_Destroy(self, destructorFlags);
}

EC bool NameEntryScene_PrepareConfirmedName(NameEntrySceneTask * self) SECTION(".text.func_08006C60");
EC bool NameEntryScene_PrepareConfirmedName(NameEntrySceneTask * self)
{
    // Keep internal gaps as spaces, but reject names made entirely of empty slots.
    int contentLength = 0;
    int blankCount = 0;
    strcpy(self->confirmedName, self->enteredName);
    for (int characterIndex = 0; characterIndex < 12; characterIndex++)
    {
        if (self->confirmedName[characterIndex] == '_')
            blankCount++;
        else
        {
            if (self->confirmedName[characterIndex] == ' ')
                blankCount++;
            contentLength = characterIndex + 1;
        }
    }
    if (blankCount == 12)
        contentLength = 0;
    else
        for (int characterIndex = 0; characterIndex < contentLength; characterIndex++)
            if (self->confirmedName[characterIndex] == '_')
                self->confirmedName[characterIndex] = ' ';
    self->confirmedName[contentLength] = 0;
    return contentLength != 0;
}

EC void NewGameMenuScene_Destroy(NewGameSceneTaskOwner * self, int destructorFlags) SECTION(".text.func_08004BDC");
EC void NewGameMenuScene_Destroy(NewGameSceneTaskOwner * self, int destructorFlags)
{
    self->vtable = gNewGameMenuSceneVtable;
    delete self->task;
    Scene_DestroyBase(self, destructorFlags);
}

EC void * NewGameSetupScene_Initialize(void ** self) SECTION(".text.func_08004C48");
EC void * NewGameSetupScene_Initialize(void ** self)
{
    *self = gNewGameSetupSceneVtable;
    return self;
}

EC void NewGameSetupScene_Destroy(void ** self, int destructorFlags) SECTION(".text.func_08004C54");
EC void NewGameSetupScene_Destroy(void ** self, int destructorFlags)
{
    *self = gNewGameSetupSceneVtable;
    Scene_DestroyBase(self, destructorFlags);
}

EC void NewGameChoiceDialogScene_Destroy(NewGameSceneTaskOwner * self, int destructorFlags) SECTION(".text.func_080059D0");
EC void NewGameChoiceDialogScene_Destroy(NewGameSceneTaskOwner * self, int destructorFlags)
{
    self->vtable = gNewGameChoiceDialogSceneVtable;
    delete self->task;
    Scene_DestroyBase(self, destructorFlags);
}

EC NewGameSceneTaskOwner * NameEntryScene_Initialize(NewGameSceneTaskOwner * self, void * promptText, u32 initialNameAddress) SECTION(".text.func_08007078");
EC NewGameSceneTaskOwner * NameEntryScene_Initialize(NewGameSceneTaskOwner * self, void * promptText, u32 initialNameAddress)
{
    self->vtable = gNameEntrySceneVtable;
    self->task = NameEntryScene_CreateTask(__builtin_new(0x4640), promptText, initialNameAddress);
    return self;
}

EC void NameEntryScene_Destroy(NewGameSceneTaskOwner * self, int destructorFlags) SECTION(".text.func_080070A4");
EC void NameEntryScene_Destroy(NewGameSceneTaskOwner * self, int destructorFlags)
{
    self->vtable = gNameEntrySceneVtable;
    delete self->task;
    Scene_DestroyBase(self, destructorFlags);
}

EC void NewGameScene_BlankDisplay(void * self) __asm__("HardwareContext_ForceBlank");

EC void NewGameChoiceDialog_BlankDisplay(void * self) SECTION(".text.func_08005254");
EC void NewGameChoiceDialog_BlankDisplay(void * self)
{
    NewGameScene_BlankDisplay(self);
}

EC void NewGameChoiceDialog_Reset(NewGameChoiceDialogTask * self) SECTION(".text.func_08005260");
EC void NewGameChoiceDialog_Reset(NewGameChoiceDialogTask * self)
{
    self->choiceMade = 0;
    self->closed = 0;
}

EC u8 NewGameChoiceDialogScene_GetResult(NewGameChoiceDialogScene * self) SECTION(".text.func_08005A3C");
EC u8 NewGameChoiceDialogScene_GetResult(NewGameChoiceDialogScene * self)
{
    return self->task->accepted;
}

EC u8 NewGameChoiceDialogTask_GetAccepted(NewGameChoiceDialogTask * self) SECTION(".text.func_08005A4C");
EC u8 NewGameChoiceDialogTask_GetAccepted(NewGameChoiceDialogTask * self)
{
    return self->accepted;
}

EC void NameEntryScene_Reset(NameEntrySceneTask * self) SECTION(".text.func_08006334");
EC void NameEntryScene_Reset(NameEntrySceneTask * self)
{
    self->acceptPending = 0;
    self->cancelPending = 0;
    self->finished = 0;
    self->keyboardDirty = 0;
    self->cursorRow = 0;
    self->cursorColumn = 0;
    self->keyboardPage = 0;
    self->charIndex = 0;
    self->confirmationMode = 0;
}

EC void NameEntryScene_DeleteCharacter(NameEntrySceneTask * self, u8 characterIndex) SECTION(".text.func_08006C28");
EC void NameEntryScene_DeleteCharacter(NameEntrySceneTask * self, u8 characterIndex)
{
    for (; characterIndex < 11; characterIndex++)
        self->enteredName[characterIndex] = self->enteredName[characterIndex + 1];
    self->enteredName[11] = '_';
}

EC char * NameEntryScene_GetName(NameEntryScene * self) SECTION(".text.func_08007110");
EC char * NameEntryScene_GetName(NameEntryScene * self)
{
    return self->task->enteredName;
}

EC char * NameEntrySceneTask_GetEnteredName(NameEntrySceneTask * self) SECTION(".text.func_0800711C");
EC char * NameEntrySceneTask_GetEnteredName(NameEntrySceneTask * self)
{
    return self->enteredName;
}

EC void RunNewGameMenuTask(AUnk_0800080C ** result, NewGameRenderTask * task) asm("func_08004570");
EC AUnk_0800080C ** RunNewGameChoiceDialogTask(AUnk_0800080C ** result, NewGameChoiceDialogTask * task);
EC AUnk_0800080C ** NameEntryScene_RunTask(AUnk_0800080C ** result, NameEntrySceneTask * task);

// These entry points use the compiler's hidden return slot for the next scene.
#define DEFINE_NEW_GAME_SCENE_RUN(name, section, Scene, runTask) \
EC SECTION(section) AUnk_0800080C ** name(AUnk_0800080C ** result, Scene * scene) \
{ \
    struct \
    { \
        AUnk_0800080C * next; \
        AUnk_0800080C ** source; \
        AUnk_0800080C * released; \
    } work; \
    runTask(&work.next, scene->task); \
    register AUnk_0800080C * next asm("r2") = work.next; \
    asm("" : "+l"(next)); \
    register AUnk_0800080C ** source asm("r0") = &work.next; \
    asm("" : "+l"(source)); \
    work.source = source; \
    work.released = next; \
    asm("" : : "m"(work.source), "m"(work.released)); \
    register AUnk_0800080C ** clear asm("r1") = source; \
    asm("" : "+l"(clear)); \
    *clear = nullptr; \
    *result = next; \
    asm("" : : "m"(work.next)); \
    AUnk_0800080C * leftover = *reinterpret_cast<AUnk_0800080C * volatile *>(&work.next); \
    if (leftover != nullptr) \
    { \
        delete leftover; \
    } \
    return result; \
}

DEFINE_NEW_GAME_SCENE_RUN(NewGameMenuScene_Run, ".text.func_08004C0C", NewGameSceneTaskOwner, RunNewGameMenuTask)
DEFINE_NEW_GAME_SCENE_RUN(NewGameChoiceDialogScene_Run, ".text.func_08005A00", NewGameChoiceDialogScene, RunNewGameChoiceDialogTask)
DEFINE_NEW_GAME_SCENE_RUN(NameEntryScene_Run, ".text.func_080070D4", NameEntryScene, NameEntryScene_RunTask)

#undef DEFINE_NEW_GAME_SCENE_RUN

asm(".pushsection .text.func_08004C0C, \"ax\"\n\t"
    ".balign 4, 0\n\t"
    ".popsection\n\t"
    ".pushsection .text.func_08005A00, \"ax\"\n\t"
    ".balign 4, 0\n\t"
    ".popsection\n\t"
    ".pushsection .text.func_080070D4, \"ax\"\n\t"
    ".balign 4, 0\n\t"
    ".popsection\n\t");

extern u8 gNameEntryKeyboardCharacters[] asm("gUnk_080E89B6");
EC void NameEntryScene_InsertCharacter(NameEntrySceneTask * self) SECTION(".text.func_08006B90");
EC void NameEntryScene_InsertCharacter(NameEntrySceneTask * self)
{
    u8 key;
    register NameEntrySceneTask * task asm("r5") = self;
    asm("" : "+l"(task));
    register u8 * keySlot asm("r4") = &key;
    asm("" : "+l"(keySlot));
    register u8 const * keyboard asm("r3") = gNameEntryKeyboardCharacters;
    asm("" : "+l"(keyboard));
    register int column asm("r1") = task->cursorColumn;
    asm("" : "+l"(column));
    column *= 2;
    asm("" : "+l"(column));
    register int row asm("r2") = task->cursorRow;
    asm("" : "+l"(row));
    register int rowOffset asm("r0") = row * 32;
    asm("" : "+l"(rowOffset));
    rowOffset -= row;
    asm("" : "+l"(rowOffset));
    column += rowOffset;
    asm("" : "+l"(column));
    register u32 page asm("r2") = task->keyboardPage;
    asm("" : "+l"(page));
    column += page * 186;
    asm("" : "+l"(column));
    register u32 characterAddress asm("r1") = static_cast<u32>(column);
    asm("" : "+l"(characterAddress));
    characterAddress += reinterpret_cast<u32>(keyboard);
    asm("" : "+l"(characterAddress));
    register u32 character asm("r1") = *reinterpret_cast<u8 const *>(characterAddress);
    asm("" : "+l"(character));
    *keySlot = character;
    asm("" : : "m"(*keySlot));
    register u32 indexOffset asm("r3") = offsetof(NameEntrySceneTask, charIndex);
    asm("" : "+l"(indexOffset));
    register u8 * indexPtr asm("r2") = reinterpret_cast<u8 *>(task) + indexOffset;
    asm("" : "+l"(indexPtr));
    register u32 index asm("r4") = *indexPtr;
    asm("" : "+l"(index));
    indexOffset += offsetof(NameEntrySceneTask, enteredName) - offsetof(NameEntrySceneTask, charIndex);
    asm("" : "+l"(indexOffset));
    register u8 * name asm("r0") = reinterpret_cast<u8 *>(task) + indexOffset;
    asm("" : "+l"(name));
    register u8 * slot asm("r3") = name + index;
    asm("" : "+l"(slot));
    register u32 next asm("r0");
    if (*slot == character)
        next = index + 1;
    else
    {
        *slot = character;
        next = *indexPtr + 1;
    }
    asm("" : "+l"(next));
    *indexPtr = next;
    asm("" : : "m"(*indexPtr));
    register u32 finalOffset asm("r0") = offsetof(NameEntrySceneTask, charIndex);
    asm("" : "+l"(finalOffset));
    indexPtr = reinterpret_cast<u8 *>(task) + finalOffset;
    asm("" : "+l"(indexPtr));
    if (*indexPtr > 11)
    {
        register u32 columnOffset asm("r3") = offsetof(NameEntrySceneTask, cursorColumn);
        asm("" : "+l"(columnOffset));
        register u8 * columnPtr asm("r1") = reinterpret_cast<u8 *>(task) + columnOffset;
        asm("" : "+l"(columnPtr));
        *columnPtr = 12;
        register u32 rowOffset asm("r0") = offsetof(NameEntrySceneTask, cursorRow);
        asm("" : "+l"(rowOffset));
        register u8 * rowPtr asm("r1") = reinterpret_cast<u8 *>(task) + rowOffset;
        asm("" : "+l"(rowPtr));
        *rowPtr = 6;
        *indexPtr = 11;
    }
}

struct MenuFade { void * state; };
struct MenuFadeTask;
struct MenuFrameTasks;
struct MenuFrameTaskVtable
{
    u32 slots[3];
    void (*destroy)(MenuFadeTask *, u32);
    void (*append)(MenuFrameTasks *, MenuFadeTask *);
};
struct MenuFrameTasks
{
    u32 links[2];
    MenuFrameTaskVtable * vtable;
};
struct MenuFadeTask
{
    void * previousLink;
    void * next;
    MenuFrameTaskVtable * vtable;
    MenuFade fade;
};
struct MenuDisplayRegisters
{
    STRUCT_PAD(0, 0x50);
    u16 blendControl;
};
EC void DisplayFade_Initialize(MenuFade *, MenuDisplayRegisters *);
EC void DisplayFade_StartIn(MenuFade *, i16, u32, u32);
EC void DisplayFade_StartOut(MenuFade *, i16, u32, u32);
EC void DisplayFadeTask_Destroy(MenuFadeTask *, u32);
EC void HardwareContext_CommitFrame(void *);
EC MenuFrameTaskVtable gDisplayFadeTaskVtable;

#define DEFINE_NEW_GAME_MENU_FADE(name, section, startFade) \
template <void (*start)(MenuFade *, i16, u32, u32)> \
static inline void name##Impl(void * context) \
{ \
    struct \
    { \
        u16 blendControl; \
        MenuFadeTask task; \
    } work; \
    register MenuDisplayRegisters * display asm("r0") = static_cast<MenuDisplayRegisters *>(HardwareContext_GetDisplayRegisters(context)); \
    asm("" : "+l"(display)); \
    register u16 * blendSlot asm("r1") = &work.blendControl; \
    asm("" : "+l"(blendSlot)); \
    register u32 blend asm("r2") = 0x3f; \
    asm("" : "+l"(blend)); \
    *blendSlot = blend; \
    asm("" : : "m"(*blendSlot)); \
    display->blendControl = blend; \
    register MenuDisplayRegisters * registers asm("r1") = static_cast<MenuDisplayRegisters *>(HardwareContext_GetDisplayRegisters(context)); \
    asm("" : "+l"(registers)); \
    register MenuFadeTask * task asm("r4") = &work.task; \
    asm("" : "+l"(task)); \
    register u32 zero asm("r0") = 0; \
    asm("" : "+l"(zero)); \
    work.task.previousLink = reinterpret_cast<void *>(zero); \
    task->next = reinterpret_cast<void *>(zero); \
    work.task.vtable = &gDisplayFadeTaskVtable; \
    DisplayFade_Initialize(&work.task.fade, registers); \
    register u32 speed asm("r1") = 0x889; \
    start(&work.task.fade, speed, 1, 1); \
    MenuFrameTasks * tasks = static_cast<MenuFrameTasks *>(HardwareContext_GetFrameTasks(context)); \
    tasks->vtable->append(tasks, task); \
    for (;;) \
    { \
        register u32 previous asm("r1") = reinterpret_cast<u32>(work.task.previousLink); \
        asm("" : "+l"(previous)); \
        register u32 nonzero asm("r0") = -previous; \
        asm("" : "+l"(nonzero)); \
        nonzero |= previous; \
        asm("" : "+l"(nonzero)); \
        if (static_cast<i32>(nonzero) >= 0) \
            break; \
        HardwareContext_CommitFrame(context); \
    } \
    DisplayFadeTask_Destroy(task, 2); \
} \
EC SECTION(section) void name(void * context) \
{ \
    name##Impl<startFade>(context); \
}

DEFINE_NEW_GAME_MENU_FADE(NewGameMenu_FadeIn, ".text.func_08003B40", DisplayFade_StartIn)
DEFINE_NEW_GAME_MENU_FADE(NewGameMenu_FadeOut, ".text.func_08003BB4", DisplayFade_StartOut)

#undef DEFINE_NEW_GAME_MENU_FADE

EC void HardwareContext_UpdateKeys(void *);
EC u32 HardwareContext_GetRepeatedKeys(void *);
EC void NewGameChoiceDialog_BuildDisplay(NewGameChoiceDialogTask *) asm("func_08005278");

#define KEEP_CHOICE_REGISTER(v) asm("" : "+l"(v))
#define PIN_CHOICE_REGISTER(type, v, reg, value) register type v asm(reg) = value; KEEP_CHOICE_REGISTER(v)
#define APPEND_CHOICE_FADE() \
    do \
    { \
        MenuFrameTasks * tasks = static_cast<MenuFrameTasks *>(HardwareContext_GetFrameTasks(self)); \
        PIN_CHOICE_REGISTER(MenuFrameTaskVtable *, vtable, "r2", tasks->vtable); \
        PIN_CHOICE_REGISTER(MenuFadeTask *, task, "r1", work.fade); \
        vtable->append(tasks, task); \
    } while (0)
#define READ_CHOICE_FADE_STATE() \
    PIN_CHOICE_REGISTER(MenuFadeTask *, task, "r0", work.fade); \
    PIN_CHOICE_REGISTER(u32, link, "r1", reinterpret_cast<u32>(task->previousLink)); \
    PIN_CHOICE_REGISTER(u32, state, "r0", -link); \
    state |= link; \
    KEEP_CHOICE_REGISTER(state)

EC SECTION(".text.func_080050F8") AUnk_0800080C ** RunNewGameChoiceDialogTask(AUnk_0800080C ** result, NewGameChoiceDialogTask * taskState)
{
    struct
    {
        u16 blendControl;
        MenuFadeTask * fade;
        AUnk_0800080C * next;
        AUnk_0800080C ** nextAddress;
        AUnk_0800080C * released;
    } work;
    register AUnk_0800080C ** output asm("r9") = result;
    register NewGameChoiceDialogTask * input asm("r1") = taskState;
    asm("" : "+h"(output), "+l"(input));
    NewGameChoiceDialogTask * self = input;
    NewGameChoiceDialog_BlankDisplay(self);
    NewGameChoiceDialog_Reset(self);
    NewGameChoiceDialog_BuildDisplay(self);
    PIN_CHOICE_REGISTER(MenuDisplayRegisters *, display, "r0", static_cast<MenuDisplayRegisters *>(HardwareContext_GetDisplayRegisters(self)));
    PIN_CHOICE_REGISTER(volatile u16 *, blendAddress, "r1", &work.blendControl);
    PIN_CHOICE_REGISTER(u32, blendMask, "r2", 0x3f);
    *blendAddress = blendMask;
    display->blendControl = blendMask;
    PIN_CHOICE_REGISTER(MenuFadeTask *, task, "r4", static_cast<MenuFadeTask *>(__builtin_new(sizeof(MenuFadeTask))));
    PIN_CHOICE_REGISTER(MenuDisplayRegisters *, registers, "r1", static_cast<MenuDisplayRegisters *>(HardwareContext_GetDisplayRegisters(self)));
    PIN_CHOICE_REGISTER(u32, zero, "r0", 0);
    task->previousLink = reinterpret_cast<void *>(zero);
    task->next = reinterpret_cast<void *>(zero);
    task->vtable = &gDisplayFadeTaskVtable;
    PIN_CHOICE_REGISTER(u8 *, fadeBytes, "r5", reinterpret_cast<u8 *>(task));
    fadeBytes += offsetof(MenuFadeTask, fade);
    KEEP_CHOICE_REGISTER(fadeBytes);
    MenuFade * fade = reinterpret_cast<MenuFade *>(fadeBytes);
    DisplayFade_Initialize(fade, registers);
    work.fade = task;
    asm("" : "+m"(work.fade));
    DisplayFade_StartIn(fade, 0x889, 1, 1);
    APPEND_CHOICE_FADE();
    PIN_CHOICE_REGISTER(int, phase, "r4", 0);
    PIN_CHOICE_REGISTER(int, finished, "r5", 0);
    AUnk_0800080C ** clearAddress = &work.next;
    register AUnk_0800080C *** owner asm("r8") = &work.nextAddress;
    asm("" : "+h"(owner));
    do
    {
        HardwareContext_CommitFrame(self);
        HardwareContext_UpdateKeys(self);
        HardwareContext_GetRepeatedKeys(self);
        PIN_CHOICE_REGISTER(int, currentPhase, "r0", phase);
        switch (currentPhase)
        {
            case 0:
            {
                READ_CHOICE_FADE_STATE();
                if (static_cast<i32>(state) >= 0)
                    phase = 1;
                break;
            }
            case 1:
                NewGameChoiceDialog_Update(self);
                if (self->closed)
                    phase = 2;
                break;
            case 2:
            {
                PIN_CHOICE_REGISTER(u8 *, task, "r0", reinterpret_cast<u8 *>(work.fade));
                task += offsetof(MenuFadeTask, fade);
                KEEP_CHOICE_REGISTER(task);
                DisplayFade_StartOut(reinterpret_cast<MenuFade *>(task), 0x889, 1, 1);
                APPEND_CHOICE_FADE();
                phase = 3;
                break;
            }
            case 3:
            {
                READ_CHOICE_FADE_STATE();
                if (static_cast<i32>(state) >= 0)
                    finished = 1;
                break;
            }
        }
        KEEP_CHOICE_REGISTER(phase);
        KEEP_CHOICE_REGISTER(finished);
    } while (finished == 0);
    PIN_CHOICE_REGISTER(AUnk_0800080C *, noScene, "r0", nullptr);
    work.next = noScene;
    work.nextAddress = clearAddress;
    PIN_CHOICE_REGISTER(AUnk_0800080C ***, ownerAddress, "r1", owner);
    *reinterpret_cast<AUnk_0800080C **>(ownerAddress + 1) = noScene;
    *clearAddress = noScene;
    PIN_CHOICE_REGISTER(AUnk_0800080C **, resultAddress, "r1", output);
    *resultAddress = noScene;
    asm("" : "+m"(work.next));
    if (work.next != nullptr)
        delete work.next;
    if (work.fade != nullptr)
        work.fade->vtable->destroy(work.fade, 3);
    return output;
}

asm(".pushsection .text.func_080050F8,\"ax\",%progbits\n"
    ".balign 4, 0\n"
    ".popsection");

#undef READ_CHOICE_FADE_STATE
#undef APPEND_CHOICE_FADE
#undef PIN_CHOICE_REGISTER
#undef KEEP_CHOICE_REGISTER

struct NameEntryTilePool { void * state; };
struct NameEntryResourcePool { void * state; };
EC void HardwareContext_Initialize(void *);
EC void AudioPlayer_Initialize(u32 *, u32);
EC void TilePool_Initialize(NameEntryTilePool *);
EC void ResourcePool_Initialize(NameEntryResourcePool *);
EC void TilePool_Destroy(NameEntryTilePool *, u32);
EC void ResourcePool_Destroy(NameEntryResourcePool *, u32);
EC void * CreateNameEntryMessageWindow(void *, u32, u32, u32) asm("CreateMessageWindow");
extern char gNameEntryDefaultName[] asm("gUnk_080E8BE4");

#define KEEP(v) asm("" : "+l"(v))
#define KEEP_HIGH(v) asm("" : "+h"(v))

EC SECTION(".text.func_08005A58") NewGameRenderTask * NameEntryScene_CreateTask(void * storage, void * promptText, u32 initialNameAddress)
{
    struct NameEntrySetupWork
    {
        u32 parameter;
        NameEntryTilePool * windowTiles;
        NameEntryResourcePool * windowResources;
        NameEntryTilePool tiles;
        NameEntryResourcePool resources;
    } work;
    asm(".ifnc \"%0\", \"[sp]\"\n\t.error \"Name entry stack arguments moved\"\n\t.endif" : : "m"(work.parameter));
    register NameEntrySceneTask * task asm("r5") = static_cast<NameEntrySceneTask *>(storage);
    KEEP(task);
    register void * prompt asm("r8") = promptText;
    KEEP_HIGH(prompt);
    char const * name = reinterpret_cast<char const *>(initialNameAddress);
    HardwareContext_Initialize(storage);
    reinterpret_cast<void **>(task)[1] = gNameEntrySceneTaskVtable;
    register int delay asm("r0") = 7;
    KEEP(delay);
    register NameEntryResourcePool * palettes asm("r6") = &work.resources;
    KEEP(palettes);
    register int complete asm("r1") = -1;
    KEEP(complete);
    do
    {
        --delay;
        KEEP(delay);
    } while (delay != complete);
    AudioPlayer_Initialize(&task->textSound, 1);
    register u32 inputOffset asm("r2") = offsetof(NameEntrySceneTask, inputSound);
    KEEP(inputOffset);
    AudioPlayer_Initialize(reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(task) + inputOffset), 2);
    register void * windowStorage asm("r4") = __builtin_new(4);
    KEEP(windowStorage);
    register NameEntryTilePool * tileInit asm("r0");
    // Reload the tile-pool address from its fixed stack slot.
    asm volatile("add %0, sp, %2" : "=l"(tileInit) : "m"(work.tiles), "i"(offsetof(NameEntrySetupWork, tiles)));
    TilePool_Initialize(tileInit);
    ResourcePool_Initialize(palettes);
    work.parameter = 0;
    register NameEntryTilePool * tileArgument asm("r3");
    // Pass the address of the local tile pool in the outgoing argument area.
    asm volatile("add %0, sp, %2" : "=l"(tileArgument) : "m"(work.tiles), "i"(offsetof(NameEntrySetupWork, tiles)));
    work.windowTiles = tileArgument;
    work.windowResources = palettes;
    asm("" : : "m"(work.parameter), "m"(work.windowTiles), "m"(work.windowResources));
    void * window = CreateNameEntryMessageWindow(windowStorage, 0, 15, 4);
    register u32 dialogOffset asm("r4") = offsetof(NameEntrySceneTask, dialog);
    KEEP(dialogOffset);
    register void ** dialogSlot asm("r1") = reinterpret_cast<void **>(reinterpret_cast<u8 *>(task) + dialogOffset);
    KEEP(dialogSlot);
    *dialogSlot = window;
    ResourcePool_Destroy(palettes, 2);
    // Reload the tile pool's address for destruction.
    asm volatile("add %0, sp, %2" : "=l"(tileInit) : "m"(work.tiles), "i"(offsetof(NameEntrySetupWork, tiles)));
    TilePool_Destroy(tileInit, 2);
    register u32 promptOffset asm("r6") = offsetof(NameEntrySceneTask, promptTextAddress);
    KEEP(promptOffset);
    register void ** promptSlot asm("r0") = reinterpret_cast<void **>(reinterpret_cast<u8 *>(task) + promptOffset);
    KEEP(promptSlot);
    register void * promptLow asm("r1") = prompt;
    KEEP(promptLow);
    *promptSlot = promptLow;
    register u32 nameOffset asm("r3") = offsetof(NameEntrySceneTask, enteredName);
    KEEP(nameOffset);
    register char * entered asm("r2") = reinterpret_cast<char *>(task) + nameOffset;
    KEEP(entered);
    register char * destination asm("r1") = entered;
    KEEP(destination);
    register char const * source asm("r0") = gNameEntryDefaultName;
    KEEP(source);
    // Copy the three aligned words, then the trailing terminator.
    asm volatile("ldmia %1!, {r3,r4,r6}\n\t"
        "stmia %0!, {r3,r4,r6}\n\t"
        "ldrb %1, [%1]\n\t"
        "strb %1, [%0]" : "+&l"(destination), "+&l"(source) : : "r3", "r4", "r6", "memory");
    asm("" : "+l"(name));
    if (name != nullptr)
    {
        register int index asm("r3") = 0;
        KEEP(index);
        unsigned int first = *reinterpret_cast<u8 const volatile *>(name);
        if (first != 0)
        {
            register char * out asm("r4") = entered;
            KEEP(out);
            register char const * in asm("r2") = name;
            KEEP(in);
            do
            {
                out[index] = *in;
                ++in;
                ++index;
            } while (index <= 12 && *in != 0);
        }
    }
    return reinterpret_cast<NewGameRenderTask *>(task);
}

#undef KEEP
#undef KEEP_HIGH

#define KEEP_CURSOR_REGISTER(v) asm("" : "+l"(v))
#define ROW offsetof(NameEntrySceneTask, cursorRow)
#define COLUMN offsetof(NameEntrySceneTask, cursorColumn)
#define PTR(offset) (reinterpret_cast<i8 *>(task) + (offset))
#define KEY(value, bit, reg) \
    register u32 value##Mask asm("r0") = bit; \
    KEEP_CURSOR_REGISTER(value##Mask); \
    value##Mask &= keys; \
    KEEP_CURSOR_REGISTER(value##Mask); \
    value##Mask <<= 24; \
    KEEP_CURSOR_REGISTER(value##Mask); \
    register u32 value asm(reg) = value##Mask >> 24; \
    KEEP_CURSOR_REGISTER(value)
#define END_ROW(reg) \
    register u32 columnOffset asm(reg) = COLUMN; \
    KEEP_CURSOR_REGISTER(columnOffset); \
    register i8 * lastColumn asm("r1") = PTR(columnOffset); \
    KEEP_CURSOR_REGISTER(lastColumn); \
    register int lastColumnIndex asm("r0") = 12; \
    KEEP_CURSOR_REGISTER(lastColumnIndex); \
    column = lastColumn; \
    destinationColumn = lastColumnIndex

EC SECTION(".text.func_080069F4") void NameEntryScene_MoveCursor(NameEntrySceneTask * task)
{
    register u32 keys asm("r1") = NameEntryScene_GetRepeatedKeyBits(task);
    KEEP_CURSOR_REGISTER(keys);
    KEY(up, 0x40, "r6");
    i8 * column;
    int destinationColumn;
    if (up != 0)
    {
        AudioPlayer_StartSong(&task->inputSound, 0xcb);
        register u32 rowOffset asm("r3") = ROW;
        KEEP_CURSOR_REGISTER(rowOffset);
        register i8 * row asm("r2") = PTR(rowOffset);
        KEEP_CURSOR_REGISTER(row);
        int moved = static_cast<u8>(*row) - 1;
        *row = moved;
        if (static_cast<i8>(moved) < 0)
        {
            *row = 6;
            END_ROW("r0");
            *column = destinationColumn;
        }
        register u32 current asm("r1") = *reinterpret_cast<u8 *>(row);
        KEEP_CURSOR_REGISTER(current);
        if (*row != 5)
            return;
        register u32 columnOffset asm("r3") = COLUMN;
        KEEP_CURSOR_REGISTER(columnOffset);
        register i8 * columnAddress asm("r0") = PTR(columnOffset);
        KEEP_CURSOR_REGISTER(columnAddress);
        register u32 col asm("r0") = *reinterpret_cast<u8 *>(columnAddress);
        KEEP_CURSOR_REGISTER(col);
        if (static_cast<i8>(col) <= 12)
            return;
        register int previous asm("r0") = current - 1;
        KEEP_CURSOR_REGISTER(previous);
        *row = previous;
        return;
    }
    KEY(down, 0x80, "r5");
    if (down != 0)
    {
        AudioPlayer_StartSong(&task->inputSound, 0xcb);
        register u32 rowOffset asm("r3") = ROW;
        KEEP_CURSOR_REGISTER(rowOffset);
        register i8 * row asm("r1") = PTR(rowOffset);
        KEEP_CURSOR_REGISTER(row);
        int moved = static_cast<u8>(*row) + 1;
        *row = moved;
        if (static_cast<i8>(moved) > 6)
            *row = up;
        register u32 current asm("r2") = *reinterpret_cast<u8 *>(row);
        KEEP_CURSOR_REGISTER(current);
        if (*row == 5)
        {
            register u32 columnOffset asm("r3") = COLUMN;
            KEEP_CURSOR_REGISTER(columnOffset);
            register i8 * columnAddress asm("r0") = PTR(columnOffset);
            KEEP_CURSOR_REGISTER(columnAddress);
            register u32 col asm("r0") = *reinterpret_cast<u8 *>(columnAddress);
            KEEP_CURSOR_REGISTER(col);
            if (static_cast<i8>(col) > 12)
            {
                register int next asm("r0") = current + 1;
                KEEP_CURSOR_REGISTER(next);
                *row = next;
            }
        }
        register u32 checkRowOffset asm("r1") = ROW;
        KEEP_CURSOR_REGISTER(checkRowOffset);
        register i8 * rowAddress asm("r0") = PTR(checkRowOffset);
        KEEP_CURSOR_REGISTER(rowAddress);
        register u32 checkRow asm("r0") = *reinterpret_cast<u8 *>(rowAddress);
        KEEP_CURSOR_REGISTER(checkRow);
        register int signedRow asm("r0") = static_cast<i8>(checkRow);
        KEEP_CURSOR_REGISTER(signedRow);
        // Leave the column unchanged unless down reaches the keyboard's bottom row.
        asm volatile("cmp %0, #6\n\tbne .LNameEntryMoveCursorDone" : : "l"(signedRow) : "cc");
        END_ROW("r3");
        goto setColumn;
    }
    if (keys & 0x10)
    {
        AudioPlayer_StartSong(&task->inputSound, 0xcb);
        register u32 rowOffset asm("r0") = ROW;
        KEEP_CURSOR_REGISTER(rowOffset);
        register i8 * row asm("r3") = PTR(rowOffset);
        KEEP_CURSOR_REGISTER(row);
        if (*row == 6)
        {
            END_ROW("r3");
            goto setColumn;
        }
        register u32 columnOffset asm("r0") = COLUMN;
        KEEP_CURSOR_REGISTER(columnOffset);
        register i8 * currentColumn asm("r1") = PTR(columnOffset);
        KEEP_CURSOR_REGISTER(currentColumn);
        register u32 original asm("r0") = *reinterpret_cast<u8 *>(currentColumn);
        KEEP_CURSOR_REGISTER(original);
        register int moved asm("r2") = original + 1;
        KEEP_CURSOR_REGISTER(moved);
        *currentColumn = moved;
        if (*row == 5)
        {
            if (*currentColumn > 12)
                *currentColumn = down;
        }
        else
        {
            register int signedColumn asm("r0") = static_cast<i8>(moved);
            KEEP_CURSOR_REGISTER(signedColumn);
            if (signedColumn > 14)
                *currentColumn = down;
        }
        return;
    }
    if (keys & 0x20)
    {
        AudioPlayer_StartSong(&task->inputSound, 0xcb);
        register u32 rowOffset asm("r0") = ROW;
        KEEP_CURSOR_REGISTER(rowOffset);
        register i8 * row asm("r3") = PTR(rowOffset);
        KEEP_CURSOR_REGISTER(row);
        if (*row == 6)
        {
            END_ROW("r3");
            goto setColumn;
        }
        register u32 columnOffset asm("r0") = COLUMN;
        KEEP_CURSOR_REGISTER(columnOffset);
        column = PTR(columnOffset);
        register u32 original asm("r0") = *reinterpret_cast<u8 *>(column);
        KEEP_CURSOR_REGISTER(original);
        register int moved asm("r2") = original - 1;
        KEEP_CURSOR_REGISTER(moved);
        *column = moved;
        if (*row == 5)
        {
            register int sign asm("r0") = static_cast<u32>(moved) << 24;
            KEEP_CURSOR_REGISTER(sign);
            if (sign >= 0)
                return;
            destinationColumn = 12;
        }
        else
        {
            register int sign asm("r0") = static_cast<u32>(moved) << 24;
            KEEP_CURSOR_REGISTER(sign);
            if (sign >= 0)
                return;
            destinationColumn = 14;
        }
    }
    else
        return;
setColumn:
    *column = destinationColumn;
    asm volatile(".LNameEntryMoveCursorDone:");
}

#undef END_ROW
#undef KEY
#undef PTR
#undef COLUMN
#undef ROW
#undef KEEP_CURSOR_REGISTER

EC void Dma3_Fill(u32, void *, u32);

#define KEEP_CURSOR_SPRITE_REGISTER(v) asm("" : "+l"(v))
#define PIN_CURSOR_SPRITE_REGISTER(type, name, reg, value) register type name asm(reg) = value; KEEP_CURSOR_SPRITE_REGISTER(name)
#define CURSOR_SPRITE_FIELD(type, name, ptrReg, offsetReg, field, byte) \
    PIN_CURSOR_SPRITE_REGISTER(u32, name##Offset, offsetReg, offsetof(NameEntrySceneTask, field) + (byte)); \
    PIN_CURSOR_SPRITE_REGISTER(type *, name, ptrReg, reinterpret_cast<type *>(reinterpret_cast<u8 *>(self) + name##Offset))
#define WRITE_TILE_ROW() \
    do \
    { \
        PIN_CURSOR_SPRITE_REGISTER(volatile u32 *, pixels, "r0", reinterpret_cast<volatile u32 *>(rowOffset + objVram)); \
        *pixels = tilePixels; \
    } while (0)

EC SECTION(".text.func_080061A0") void NameEntryScene_InitializeCursorSprites(NameEntrySceneTask * self, u32 tileIndex)
{
    PIN_CURSOR_SPRITE_REGISTER(u32, spriteTile, "r6", tileIndex);
    PIN_CURSOR_SPRITE_REGISTER(u32, cursorOffset, "r0", offsetof(NameEntrySceneTask, cursorAttributes));
    Dma3_Fill(0, reinterpret_cast<u8 *>(self) + cursorOffset, 8);
    PIN_CURSOR_SPRITE_REGISTER(u32, caretOffset, "r2", offsetof(NameEntrySceneTask, caretAttributes));
    Dma3_Fill(0, reinterpret_cast<u8 *>(self) + caretOffset, 8);
    CURSOR_SPRITE_FIELD(u8, cursorShape, "r3", "r4", cursorAttributes, 3);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCursorShape, "r2", *cursorShape);
    PIN_CURSOR_SPRITE_REGISTER(u32, shapeMask, "r1", 0x3f);
    PIN_CURSOR_SPRITE_REGISTER(u32, cursorShapeBits, "r0", shapeMask);
    *cursorShape = cursorShapeBits & oldCursorShape;
    CURSOR_SPRITE_FIELD(u8, caretShape, "r3", "r0", caretAttributes, 3);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCaretShape, "r2", *caretShape);
    PIN_CURSOR_SPRITE_REGISTER(u32, caretShapeBits, "r0", shapeMask);
    *caretShape = caretShapeBits & oldCaretShape;
    CURSOR_SPRITE_FIELD(u8, caretMode, "r3", "r2", caretAttributes, 1);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCaretMode, "r0", *caretMode);
    shapeMask &= oldCaretMode;
    KEEP_CURSOR_SPRITE_REGISTER(shapeMask);
    *caretMode = shapeMask | 0x80;
    CURSOR_SPRITE_FIELD(u8, cursorMode, "r4", "r0", cursorAttributes, 1);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCursorMode, "r2", *cursorMode);
    PIN_CURSOR_SPRITE_REGISTER(u32, modeMask, "r1", 13);
    modeMask = -modeMask;
    KEEP_CURSOR_SPRITE_REGISTER(modeMask);
    PIN_CURSOR_SPRITE_REGISTER(u32, cursorModeBits, "r0", modeMask);
    cursorModeBits &= oldCursorMode;
    KEEP_CURSOR_SPRITE_REGISTER(cursorModeBits);
    PIN_CURSOR_SPRITE_REGISTER(u32, translucent, "r2", 4);
    *cursorMode = cursorModeBits | translucent;
    oldCaretMode = *caretMode;
    KEEP_CURSOR_SPRITE_REGISTER(oldCaretMode);
    modeMask &= oldCaretMode;
    KEEP_CURSOR_SPRITE_REGISTER(modeMask);
    *caretMode = modeMask | translucent;
    CURSOR_SPRITE_FIELD(u16, cursorTile, "r4", "r2", cursorTileAndPalette, 0);
    PIN_CURSOR_SPRITE_REGISTER(u32, rawTileMask, "r0", 0x3ff);
    PIN_CURSOR_SPRITE_REGISTER(u32, tileMask, "r5", rawTileMask);
    PIN_CURSOR_SPRITE_REGISTER(u32, newTile, "r2", spriteTile);
    newTile &= tileMask;
    KEEP_CURSOR_SPRITE_REGISTER(newTile);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCursorTile, "r3", *cursorTile);
    PIN_CURSOR_SPRITE_REGISTER(u32, paletteMask, "r1", ~0x3ffu);
    PIN_CURSOR_SPRITE_REGISTER(u32, cursorTileBits, "r0", paletteMask);
    cursorTileBits &= oldCursorTile;
    KEEP_CURSOR_SPRITE_REGISTER(cursorTileBits);
    *cursorTile = cursorTileBits | newTile;
    CURSOR_SPRITE_FIELD(u16, caretTile, "r3", "r4", caretTileAndPalette, 0);
    newTile &= tileMask;
    KEEP_CURSOR_SPRITE_REGISTER(newTile);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCaretTile, "r0", *caretTile);
    paletteMask &= oldCaretTile;
    KEEP_CURSOR_SPRITE_REGISTER(paletteMask);
    *caretTile = paletteMask | newTile;
    CURSOR_SPRITE_FIELD(u8, cursorPalette, "r3", "r0", cursorTileAndPalette, 1);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCursorPalette, "r2", *cursorPalette);
    PIN_CURSOR_SPRITE_REGISTER(u32, priorityMask, "r1", 0xf);
    PIN_CURSOR_SPRITE_REGISTER(u32, cursorPaletteBits, "r0", priorityMask);
    cursorPaletteBits &= oldCursorPalette;
    KEEP_CURSOR_SPRITE_REGISTER(cursorPaletteBits);
    PIN_CURSOR_SPRITE_REGISTER(u32, paletteBank, "r4", 0x40);
    *cursorPalette = cursorPaletteBits | paletteBank;
    CURSOR_SPRITE_FIELD(u8, caretPalette, "r2", "r0", caretTileAndPalette, 1);
    PIN_CURSOR_SPRITE_REGISTER(u32, oldCaretPalette, "r0", *caretPalette);
    priorityMask &= oldCaretPalette;
    KEEP_CURSOR_SPRITE_REGISTER(priorityMask);
    *caretPalette = priorityMask | paletteBank;
    PIN_CURSOR_SPRITE_REGISTER(u32, row, "r3", 0);
    spriteTile <<= 5;
    KEEP_CURSOR_SPRITE_REGISTER(spriteTile);
    PIN_CURSOR_SPRITE_REGISTER(u32, tilePixels, "r2", 0x88888888);
    do
    {
        PIN_CURSOR_SPRITE_REGISTER(u32, rowInTile, "r1", row * sizeof(u32));
        PIN_CURSOR_SPRITE_REGISTER(u32, rowOffset, "r1", spriteTile + rowInTile);
        PIN_CURSOR_SPRITE_REGISTER(u32, objVram, "r4", 0x06010000);
        WRITE_TILE_ROW();
        objVram += 32;
        KEEP_CURSOR_SPRITE_REGISTER(objVram);
        WRITE_TILE_ROW();
        objVram += 32;
        KEEP_CURSOR_SPRITE_REGISTER(objVram);
        WRITE_TILE_ROW();
        objVram += 32;
        KEEP_CURSOR_SPRITE_REGISTER(objVram);
        WRITE_TILE_ROW();
        objVram += 32;
        KEEP_CURSOR_SPRITE_REGISTER(objVram);
        WRITE_TILE_ROW();
        objVram += 32;
        KEEP_CURSOR_SPRITE_REGISTER(objVram);
        WRITE_TILE_ROW();
        objVram += 32;
        KEEP_CURSOR_SPRITE_REGISTER(objVram);
        WRITE_TILE_ROW();
        PIN_CURSOR_SPRITE_REGISTER(u32, lastTile, "r0", 0x060100e0);
        PIN_CURSOR_SPRITE_REGISTER(volatile u32 *, lastRow, "r1", reinterpret_cast<volatile u32 *>(rowOffset + lastTile));
        *lastRow = tilePixels;
        PIN_CURSOR_SPRITE_REGISTER(u32, nextRow, "r0", row + 1);
        nextRow <<= 24;
        KEEP_CURSOR_SPRITE_REGISTER(nextRow);
        row = nextRow >> 24;
        KEEP_CURSOR_SPRITE_REGISTER(row);
    } while (row <= 7);
    PIN_CURSOR_SPRITE_REGISTER(volatile u16 *, colorAddress, "r1", reinterpret_cast<volatile u16 *>(0x05000290));
    PIN_CURSOR_SPRITE_REGISTER(u32, color, "r2", 0x27f);
    PIN_CURSOR_SPRITE_REGISTER(u32, selectedColor, "r0", color);
    *colorAddress = selectedColor;
    CURSOR_SPRITE_FIELD(u16, caretX, "r3", "r4", caretAttributes, 2);
    PIN_CURSOR_SPRITE_REGISTER(u32, caretXOld, "r1", *caretX);
    PIN_CURSOR_SPRITE_REGISTER(u32, xMask, "r2", ~0x1ffu);
    PIN_CURSOR_SPRITE_REGISTER(u32, caretXBits, "r0", xMask);
    caretXBits &= caretXOld;
    KEEP_CURSOR_SPRITE_REGISTER(caretXBits);
    *caretX = caretXBits | 0x90;
    CURSOR_SPRITE_FIELD(u8, caretY, "r1", "r0", caretAttributes, 0);
    PIN_CURSOR_SPRITE_REGISTER(u32, priority, "r4", 8);
    *caretY = 8;
    CURSOR_SPRITE_FIELD(u16, cursorX, "r1", "r0", cursorAttributes, 2);
    PIN_CURSOR_SPRITE_REGISTER(u32, cursorXOld, "r0", *cursorX);
    xMask &= cursorXOld;
    KEEP_CURSOR_SPRITE_REGISTER(xMask);
    *cursorX = xMask;
    CURSOR_SPRITE_FIELD(u8, cursorY, "r1", "r2", cursorAttributes, 0);
    *cursorY = 0x20;
    CURSOR_SPRITE_FIELD(u8, caretPriority, "r3", "r0", caretTileAndPalette, 1);
    PIN_CURSOR_SPRITE_REGISTER(u32, caretPriorityOld, "r2", *caretPriority);
    PIN_CURSOR_SPRITE_REGISTER(u32, mask, "r1", 13);
    mask = -mask;
    KEEP_CURSOR_SPRITE_REGISTER(mask);
    PIN_CURSOR_SPRITE_REGISTER(u32, caretPriorityBits, "r0", mask);
    caretPriorityBits &= caretPriorityOld;
    KEEP_CURSOR_SPRITE_REGISTER(caretPriorityBits);
    *caretPriority = caretPriorityBits | priority;
    CURSOR_SPRITE_FIELD(u8, cursorPriority, "r2", "r0", cursorTileAndPalette, 1);
    PIN_CURSOR_SPRITE_REGISTER(u32, cursorPriorityOld, "r0", *cursorPriority);
    mask &= cursorPriorityOld;
    KEEP_CURSOR_SPRITE_REGISTER(mask);
    *cursorPriority = mask | priority;
}

#undef WRITE_TILE_ROW
#undef CURSOR_SPRITE_FIELD
#undef PIN_CURSOR_SPRITE_REGISTER
#undef KEEP_CURSOR_SPRITE_REGISTER

EC u32 SaveSlot_GetSramOffset(void *, i32);
EC u32 DisableSaveIrq(u32) asm("Irq_Disable");
EC u16 Irq_Enable(u16);
EC u32 SaveData_WriteToStorage(void const *, void *, u32);
EC void SaveHeader_MarkSlotUsed(void *, u32);
EC void SaveHeader_SetSelectedSlot(void *, u32);
EC void NewGameMenu_FormatSaveSummary(void *, char *, void const *);
extern char const gNewGameSaveFailedText[] asm("gUnk_080E88C8");

struct NewGameLoadedSaveScene;

struct NewGameSaveMenu
{
    STRUCT_PAD(0, 8);
    void const * saveData;
    NewGameLoadedSaveScene * pendingScene;
    u32 dialog;
    STRUCT_PAD(0x14, 0x18);
    u32 sound;
    STRUCT_PAD(0x1c, 0x85);
    u8 saveSlot;
    STRUCT_PAD(0x86, 0x8c);
    u32 messageState;
    u32 saveStorage;
    STRUCT_PAD(0x94, 0x98);
    char summaries[2][128];
};

#define KEEP_SAVE_REGISTER(v) asm("" : "+l"(v))
#define KEEP_SAVE_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_SAVE_REGISTER(type, var, reg, value) register type var asm(reg) = value; KEEP_SAVE_REGISTER(var)

EC SECTION(".text.func_08003F9C") u32 NewGameMenu_WriteSaveSlot(NewGameSaveMenu * self)
{
    struct
    {
        u16 irq;
        u32 offset;
        u16 * irqAddress;
        u32 * messageState;
        void * dialog;
        void * sound;
    } work;
    if (self->saveData != nullptr)
    {
        register u32 slot asm("r8") = self->saveSlot;
        KEEP_SAVE_HIGH_REGISTER(slot);
        PIN_SAVE_REGISTER(void *, saveStorage, "r4", &self->saveStorage);
        work.offset = SaveSlot_GetSramOffset(saveStorage, slot);
        register int attempts asm("r9") = 3;
        KEEP_SAVE_HIGH_REGISTER(attempts);
        void * storage = saveStorage;
        PIN_SAVE_REGISTER(u8 *, dialog, "r1", reinterpret_cast<u8 *>(&self->dialog));
        work.dialog = dialog;
        PIN_SAVE_REGISTER(u32 *, messageState, "r0", &self->messageState);
        work.messageState = messageState;
        dialog += 8;
        KEEP_SAVE_REGISTER(dialog);
        work.sound = dialog;
        PIN_SAVE_REGISTER(u16 *, irqAddress, "r0", &work.irq);
        work.irqAddress = irqAddress;
        asm("" : "+m"(work.offset), "+m"(work.irqAddress), "+m"(work.messageState), "+m"(work.dialog), "+m"(work.sound));
        PIN_SAVE_REGISTER(u32, summaryIndex, "r1", slot);
        PIN_SAVE_REGISTER(u32, summaryOffset, "r6", summaryIndex << 7);
        PIN_SAVE_REGISTER(u8 *, summaryBase, "r4", reinterpret_cast<u8 *>(summaryOffset + reinterpret_cast<u32>(self)));
        summaryBase += offsetof(NewGameSaveMenu, summaries);
        KEEP_SAVE_REGISTER(summaryBase);
        PIN_SAVE_REGISTER(u32, irqBit, "r0", 0x1000);
        register u32 irqMask asm("r10") = irqBit;
        KEEP_SAVE_HIGH_REGISTER(irqMask);
        do
        {
            PIN_SAVE_REGISTER(u32, disabled, "r0", DisableSaveIrq(irqMask));
            PIN_SAVE_REGISTER(u32, enabled, "r1", irqMask);
            enabled &= disabled;
            KEEP_SAVE_REGISTER(enabled);
            *work.irqAddress = enabled;
            PIN_SAVE_REGISTER(void const *, saveData, "r0", self->saveData);
            PIN_SAVE_REGISTER(void *, writeStorage, "r1", storage);
            if (SaveData_WriteToStorage(saveData, writeStorage, work.offset) == 0)
            {
                PIN_SAVE_REGISTER(u32, offset, "r1", summaryOffset + offsetof(NewGameSaveMenu, summaries));
                PIN_SAVE_REGISTER(void const *, savedData, "r2", self->saveData);
                PIN_SAVE_REGISTER(NewGameSaveMenu *, summaryMenu, "r0", self);
                NewGameMenu_FormatSaveSummary(summaryMenu, reinterpret_cast<char *>(self) + offset, savedData);
                SetMessageWindowTextOptions(work.dialog, reinterpret_cast<char *>(summaryBase), 0, 0);
                PIN_SAVE_REGISTER(u32, state, "r0", 3);
                *work.messageState = state;
                AudioPlayer_StartSong(work.sound, 0xc5);
                SaveHeader_MarkSlotUsed(storage, slot);
                SaveHeader_SetSelectedSlot(storage, slot);
                PIN_SAVE_REGISTER(u16 *, disableSlot, "r1", &work.irq);
                u16 restore = *disableSlot;
                if (restore != 0)
                    Irq_Enable(restore);
                return 1;
            }
            PIN_SAVE_REGISTER(u16 *, disableSlot, "r1", &work.irq);
            u16 restore = *disableSlot;
            if (restore != 0)
                Irq_Enable(restore);
            PIN_SAVE_REGISTER(int, step, "r0", 1);
            step = -step;
            KEEP_SAVE_REGISTER(step);
            attempts += step;
            KEEP_SAVE_HIGH_REGISTER(attempts);
            PIN_SAVE_REGISTER(int, remaining, "r1", attempts);
            if (remaining == 0)
                break;
        } while (true);
    }
    SetMessageWindowTextOptions(&self->dialog, gNewGameSaveFailedText, 0, 0);
    self->messageState = 3;
    AudioPlayer_StartSong(&self->sound, 0xc7);
    return 0;
}

#undef PIN_SAVE_REGISTER

struct NewGameLoadedSaveSceneVtable
{
    u32 offsets[2];
    void (*destroy)(NewGameLoadedSaveScene *, int);
};
struct NewGameLoadedSaveScene
{
    NewGameLoadedSaveSceneVtable const * vtable;
    void * saveData;
};
extern NewGameLoadedSaveSceneVtable const gLoadedSaveSceneVtable asm("vtable_unk_080E5A4C");
extern char const gNewGameLoadFailedText[] asm("gUnk_080E88D8");
EC u8 * SaveData_LoadFromStorage(u8 *, void *, u32, u32 &);
EC void GameState_Destroy(void *, int);
EC void RestoreSaveData(void *, void *) asm("func_080D4178");
EC void __builtin_delete(void *);

#define PIN_LOAD_REGISTER(type, var, reg, value) register type var asm(reg) = value

EC SECTION(".text.func_080040A0") u32 NewGameMenu_LoadSaveSlot(NewGameSaveMenu * self)
{
    struct
    {
        u16 irq;
        void * loadedSave;
        u32 errors;
        void * storage;
    } work;
    PIN_LOAD_REGISTER(u8 const *, slotAddress, "r0", &self->saveSlot);
    register u32 slot asm("r8") = *slotAddress;
    KEEP_SAVE_HIGH_REGISTER(slot);
    PIN_LOAD_REGISTER(void *, storage, "r4", &self->saveStorage);
    register u32 offset asm("r10") = SaveSlot_GetSramOffset(storage, slot);
    KEEP_SAVE_HIGH_REGISTER(offset);
    work.errors = 0;
    int retries = 3;
    register u32 * errors asm("r9") = &work.errors;
    KEEP_SAVE_HIGH_REGISTER(errors);
    work.storage = storage;
    asm("" : "+m"(work.storage));
    do
    {
        PIN_LOAD_REGISTER(u16 *, irqAddress, "r5", &work.irq);
        PIN_LOAD_REGISTER(u32, irqMask, "r4", 0x1000);
        irqMask &= DisableSaveIrq(irqMask);
        *irqAddress = irqMask;
        PIN_LOAD_REGISTER(u8 *, space, "r0", static_cast<u8 *>(__builtin_new(0x34f4)));
        PIN_LOAD_REGISTER(void *, restoreStorage, "r1", &self->saveStorage);
        PIN_LOAD_REGISTER(u32, restoreOffset, "r2", offset);
        PIN_LOAD_REGISTER(u32 *, restoreErrors, "r3", errors);
        PIN_LOAD_REGISTER(void *, loadedSave, "r1", SaveData_LoadFromStorage(space, restoreStorage, restoreOffset, *restoreErrors));
        work.loadedSave = loadedSave;
        asm("" : "+m"(work.errors));
        if (work.errors == 0)
        {
            PIN_LOAD_REGISTER(void *, existingSave, "r4", const_cast<void *>(self->saveData));
            if (existingSave != nullptr)
            {
                GameState_Destroy(existingSave, 2);
                if (self->saveData != nullptr)
                    RestoreSaveData(const_cast<void *>(self->saveData), work.loadedSave);
            }
            else
            {
                PIN_LOAD_REGISTER(NewGameLoadedSaveScene *, scene, "r0", static_cast<NewGameLoadedSaveScene *>(__builtin_new(sizeof(NewGameLoadedSaveScene))));
                scene->vtable = &gLoadedSaveSceneVtable;
                PIN_LOAD_REGISTER(void *, saveData, "r1", work.loadedSave);
                work.loadedSave = existingSave;
                asm("" : : "m"(work.loadedSave));
                scene->saveData = saveData;
                PIN_LOAD_REGISTER(NewGameLoadedSaveScene **, previous, "r5", &self->pendingScene);
                PIN_LOAD_REGISTER(NewGameLoadedSaveScene *, incoming, "r4", scene);
                PIN_LOAD_REGISTER(NewGameLoadedSaveScene *, oldScene, "r1", *reinterpret_cast<NewGameLoadedSaveScene **>(reinterpret_cast<u8 *>(self) + 0xc));
                if (incoming != oldScene && oldScene != nullptr)
                    oldScene->vtable->destroy(oldScene, 3);
                *previous = incoming;
            }
            AudioPlayer_StartSong(&self->sound, 0xc5);
            SaveHeader_SetSelectedSlot(work.storage, slot);
            if (work.loadedSave != nullptr)
                GameState_Destroy(work.loadedSave, 3);
            PIN_LOAD_REGISTER(u16 *, irq, "r1", &work.irq);
            u16 restore = *irq;
            if (restore != 0)
                Irq_Enable(restore);
            return 1;
        }
        work.loadedSave = nullptr;
        asm("" : "+m"(work.loadedSave));
        __builtin_delete(loadedSave);
        if (work.loadedSave != nullptr)
            GameState_Destroy(work.loadedSave, 3);
        PIN_LOAD_REGISTER(u16 *, irq, "r1", &work.irq);
        u16 restore = *irq;
        if (restore != 0)
            Irq_Enable(restore);
        --retries;
    } while (retries != 0);
    SetMessageWindowTextOptions(&self->dialog, gNewGameLoadFailedText, 0, 0);
    self->messageState = 3;
    AudioPlayer_StartSong(&self->sound, 0xc7);
    return 0;
}

#undef PIN_LOAD_REGISTER

#undef KEEP_SAVE_HIGH_REGISTER
#undef KEEP_SAVE_REGISTER

EC void Dma3_Copy(void const *, void *, u32);
struct MenuTextTileSize
{
    u16 width;
    u16 height;
};
EC void FillMessageTiles(MenuTextTileSize, void *, u32);
EC void DrawMessageTileString(MenuTextTileSize, void *, u32, u32, char const *);
extern char const * gMenuOptionText[6][3] asm("gUnk_080E8704");

#define KEEP_LABEL_REGISTER(v) asm("" : "+l"(v))
#define KEEP_LABEL_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_LABEL_REGISTER(type, v, reg, value) register type v asm(reg) = value; KEEP_LABEL_REGISTER(v)
// Resolve the saved tile pointer relative to the current stack pointer.
#define LABEL_TILE_POINTER(v, reg) \
    register u32 ** v asm(reg) = reinterpret_cast<u32 **>(offsetof(MenuLabelWork, tiles) + sizeof(u32)); \
    asm("add %0, sp" : "+l"(v))

EC SECTION(".text.func_08003C80") void NewGameMenu_DrawOptionLabels()
{
    struct MenuLabelWork
    {
        u32 stackWord;
        u32 glyphTiles[0x2d00 / sizeof(u32)];
        MenuTextTileSize fillSize;
        MenuTextTileSize labelSizes[3];
        MenuTextTileSize * labelSizePointers[3];
        u32 * tiles;
    } work;
    PIN_LABEL_REGISTER(u16 *, tilemap, "r4", reinterpret_cast<u16 *>(0x0600e800));
    Dma3_Fill(0, reinterpret_cast<void *>(0x06007fe0), 0x20);
    PIN_LABEL_REGISTER(u32, one, "r0", 1);
    Dma3_Fill(-one, tilemap, 0x800);
    PIN_LABEL_REGISTER(u32, tileIndex, "r3", 0);
    PIN_LABEL_REGISTER(u32, tileRow, "r2", 0);
    PIN_LABEL_REGISTER(MenuTextTileSize *, fillSize, "r5", &work.fillSize);
    register u32 * pixels asm("r0");
    // Locate the glyph buffer above the outgoing argument and local stack words.
    asm(".ifnes \"%1\", \"[sp, #0x8]\"\n\t.error \"Menu glyph buffer moved\"\n\t.endif\n\tmov %0, sp\n\tadd %0, #8" : "=l"(pixels) : "m"(work.glyphTiles[0]));
    LABEL_TILE_POINTER(tilePointer, "r1");
    *tilePointer = pixels;
    PIN_LABEL_REGISTER(MenuTextTileSize *, firstLabelSize, "r0", &work.labelSizes[0]);
    work.labelSizePointers[0] = firstLabelSize;
    asm("" : "+m"(work.labelSizePointers[0]));
    PIN_LABEL_REGISTER(MenuTextTileSize *, secondLabelSize, "r0", &work.labelSizes[1]);
    work.labelSizePointers[1] = secondLabelSize;
    asm("" : "+m"(work.labelSizePointers[1]));
    PIN_LABEL_REGISTER(MenuTextTileSize *, thirdLabelSize, "r0", &work.labelSizes[2]);
    work.labelSizePointers[2] = thirdLabelSize;
    asm("" : "+m"(work.labelSizePointers[2]));
    tilemap += 32;
    KEEP_LABEL_REGISTER(tilemap);
    do
    {
        PIN_LABEL_REGISTER(u32, tileColumn, "r1", 0);
        PIN_LABEL_REGISTER(u32, rowOffset, "r0", tileRow << 6);
        ++tileRow;
        KEEP_LABEL_REGISTER(tileRow);
        PIN_LABEL_REGISTER(volatile u16 *, cell, "r0", reinterpret_cast<volatile u16 *>(rowOffset + reinterpret_cast<u32>(tilemap)));
        do
        {
            *cell = tileIndex;
            ++tileIndex;
            KEEP_LABEL_REGISTER(tileIndex);
            ++cell;
            KEEP_LABEL_REGISTER(cell);
            ++tileColumn;
        } while (tileColumn <= 29);
    } while (tileRow <= 11);
    PIN_LABEL_REGISTER(u32, fillWidth, "r1", 30);
    PIN_LABEL_REGISTER(u32, fillHeight, "r2", 12);
    PIN_LABEL_REGISTER(MenuTextTileSize *, fillAddress, "r0", &work.fillSize);
    fillAddress->width = fillWidth;
    fillSize->height = fillHeight;
    asm("" : "+m"(*fillAddress));
    PIN_LABEL_REGISTER(MenuTextTileSize, fillDimensions, "r0", *fillAddress);
    LABEL_TILE_POINTER(fillTiles, "r2");
    FillMessageTiles(fillDimensions, *fillTiles, 0);
    u32 option = 0;
    PIN_LABEL_REGISTER(u32, rows, "r3", 12);
    register u32 labelHeight asm("r10") = rows;
    KEEP_LABEL_HIGH_REGISTER(labelHeight);
    LABEL_TILE_POINTER(drawTiles, "r0");
    PIN_LABEL_REGISTER(u32 *, tiles, "r6", *drawTiles);
    PIN_LABEL_REGISTER(u32, startOffset, "r1", 0);
    register u32 offset asm("r9") = startOffset;
    KEEP_LABEL_HIGH_REGISTER(offset);
    PIN_LABEL_REGISTER(MenuTextTileSize *, startSize, "r2", &work.labelSizes[0]);
    register MenuTextTileSize * cellSize asm("r8") = startSize;
    KEEP_LABEL_HIGH_REGISTER(cellSize);
    do
    {
        typedef char const * RowLabels[3];
        PIN_LABEL_REGISTER(RowLabels *, options, "r4", gMenuOptionText);
        options = reinterpret_cast<char const * (*)[3]>(reinterpret_cast<u8 *>(options) + offset);
        KEEP_LABEL_REGISTER(options);
        PIN_LABEL_REGISTER(u32, y, "r5", option * 16);
        PIN_LABEL_REGISTER(char const *, first, "r1", (*options)[0]);
        PIN_LABEL_REGISTER(u32, firstWidth, "r0", 30);
        PIN_LABEL_REGISTER(MenuTextTileSize *, firstSize, "r3", cellSize);
        firstSize->width = firstWidth;
        PIN_LABEL_REGISTER(u32, firstHeight, "r3", labelHeight);
        PIN_LABEL_REGISTER(MenuTextTileSize **, firstSizeAddress, "r2", &work.labelSizePointers[0]);
        PIN_LABEL_REGISTER(MenuTextTileSize *, firstStackSize, "r2", *firstSizeAddress);
        firstStackSize->height = firstHeight;
        PIN_LABEL_REGISTER(MenuTextTileSize *, firstDimensions, "r3", cellSize);
        DrawMessageTileString(*firstDimensions, tiles, 0x10, y, first);
        PIN_LABEL_REGISTER(char const *, second, "r1", (*options)[1]);
        PIN_LABEL_REGISTER(MenuTextTileSize *, secondSize, "r0", &work.labelSizes[1]);
        PIN_LABEL_REGISTER(u32, secondWidth, "r2", 30);
        secondSize->width = secondWidth;
        PIN_LABEL_REGISTER(u32, secondHeight, "r2", labelHeight);
        work.labelSizePointers[1]->height = secondHeight;
        DrawMessageTileString(*secondSize, tiles, 0x80, y, second);
        PIN_LABEL_REGISTER(char const *, third, "r1", (*options)[2]);
        PIN_LABEL_REGISTER(MenuTextTileSize *, thirdSize, "r0", &work.labelSizes[2]);
        PIN_LABEL_REGISTER(u32, thirdWidth, "r2", 30);
        thirdSize->width = thirdWidth;
        PIN_LABEL_REGISTER(u32, thirdHeight, "r2", labelHeight);
        work.labelSizePointers[2]->height = thirdHeight;
        DrawMessageTileString(*thirdSize, tiles, 0xc0, y, third);
        PIN_LABEL_REGISTER(u32, nextOption, "r0", 12);
        offset += nextOption;
        KEEP_LABEL_HIGH_REGISTER(offset);
        ++option;
    } while (option <= 5);
    PIN_LABEL_REGISTER(void *, vram, "r1", reinterpret_cast<void *>(0x06000000));
    PIN_LABEL_REGISTER(u32, bytes, "r2", sizeof(work.glyphTiles));
    LABEL_TILE_POINTER(copyTiles, "r3");
    Dma3_Copy(*copyTiles, vram, bytes);
}

#undef LABEL_TILE_POINTER
#undef PIN_LABEL_REGISTER
#undef KEEP_LABEL_HIGH_REGISTER
#undef KEEP_LABEL_REGISTER

struct NameEntryTileHandle
{
    void * heap;
    u32 handle;
};
EC void TileHeapOwner_Initialize(NameEntryTileHandle *);
EC void TileHeapOwner_Destroy(NameEntryTileHandle *, u32);
EC void TileHandle_Release(NameEntryTileHandle *, u32);
EC u32 TileHandle_Allocate(NameEntryTileHandle *, u32);
EC u32 TileHandle_GetTileIndex(NameEntryTileHandle *, u32);
EC void NameEntryScene_BuildKeyboardDisplay(NameEntrySceneTask *) asm("func_08005CDC");
EC void NameEntryScene_DrawEnteredName(NameEntrySceneTask *);
EC void NameEntryScene_DrawKeyboardLabels(NameEntrySceneTask *);
EC void StartNameEntryFadeIn(MenuFade *, int, u32, u32) asm("DisplayFade_StartIn");
EC void StartNameEntryFadeOut(MenuFade *, int, u32, u32) asm("DisplayFade_StartOut");

#define KEEP_NAME_RUN_REGISTER(v) asm("" : "+l"(v))
#define PIN_NAME_RUN_REGISTER(type, v, reg, value) register type v asm(reg) = value; KEEP_NAME_RUN_REGISTER(v)
#define READ_NAME_ENTRY_FADE(linkReg, stateReg) \
    PIN_NAME_RUN_REGISTER(u32, link, linkReg, reinterpret_cast<u32>(work.task.previousLink)); \
    PIN_NAME_RUN_REGISTER(u32, state, stateReg, -link); \
    state |= link; \
    KEEP_NAME_RUN_REGISTER(state)
#define APPEND_NAME_ENTRY_FADE(task) \
    do \
    { \
        PIN_NAME_RUN_REGISTER(MenuFrameTasks *, frameTasks, "r0", static_cast<MenuFrameTasks *>(HardwareContext_GetFrameTasks(self))); \
        PIN_NAME_RUN_REGISTER(MenuFrameTaskVtable *, vtable, "r1", frameTasks->vtable); \
        PIN_NAME_RUN_REGISTER(AppendNameEntryFade, callback, "r2", vtable->append); \
        callback(frameTasks, task); \
    } while (0)
typedef void (*AppendNameEntryFade)(MenuFrameTasks *, MenuFadeTask *);
// Address the fade state directly in the stack-allocated task.
#define NAME_ENTRY_FADE_ADDRESS() \
    register MenuFade * fade asm("r0"); \
    asm(".ifnes \"%1\", \"[sp, #0x18]\"\n\t.error \"Name entry fade slot moved\"\n\t.endif\n\tadd %0, sp, #24" : "=l"(fade) : "m"(work.task.fade))

EC SECTION(".text.func_08005B68") AUnk_0800080C ** NameEntryScene_RunTask(AUnk_0800080C ** result, NameEntrySceneTask * self)
{
    struct
    {
        NameEntryTileHandle tiles;
        u16 blendControl;
        MenuFadeTask task;
        AUnk_0800080C * next;
        AUnk_0800080C ** nextAddress;
        AUnk_0800080C * released;
    } work;
    AUnk_0800080C ** output = result;
    asm("" : "+l"(output));
    NewGameScene_BlankDisplay(self);
    TileHeapOwner_Initialize(&work.tiles);
    PIN_NAME_RUN_REGISTER(u32, zero, "r5", 0);
    work.tiles.handle = zero;
    asm("" : : "m"(work.tiles.handle));
    TileHandle_Release(&work.tiles, 0);
    PIN_NAME_RUN_REGISTER(u32, handle, "r1", TileHandle_Allocate(&work.tiles, 3));
    work.tiles.handle = handle;
    PIN_NAME_RUN_REGISTER(u32, tileIndex, "r4", TileHandle_GetTileIndex(&work.tiles, handle));
    NameEntryScene_BuildKeyboardDisplay(self);
    NameEntryScene_InitializeCursorSprites(self, tileIndex);
    NameEntryScene_Reset(self);
    NameEntryScene_DrawEnteredName(self);
    PIN_NAME_RUN_REGISTER(MenuDisplayRegisters *, display, "r0", static_cast<MenuDisplayRegisters *>(HardwareContext_GetDisplayRegisters(self)));
    PIN_NAME_RUN_REGISTER(volatile u16 *, blend, "r1", &work.blendControl);
    PIN_NAME_RUN_REGISTER(u32, blendMask, "r2", 0x3f);
    *blend = blendMask;
    display->blendControl = blendMask;
    PIN_NAME_RUN_REGISTER(MenuDisplayRegisters *, registers, "r1", static_cast<MenuDisplayRegisters *>(HardwareContext_GetDisplayRegisters(self)));
    PIN_NAME_RUN_REGISTER(MenuFadeTask *, task, "r4", &work.task);
    work.task.previousLink = reinterpret_cast<void *>(zero);
    task->next = reinterpret_cast<void *>(zero);
    work.task.vtable = &gDisplayFadeTaskVtable;
    {
        NAME_ENTRY_FADE_ADDRESS();
        DisplayFade_Initialize(fade, registers);
    }
    {
        PIN_NAME_RUN_REGISTER(int, speed, "r1", 0x889);
        NAME_ENTRY_FADE_ADDRESS();
        StartNameEntryFadeIn(fade, speed, 1, 1);
    }
    APPEND_NAME_ENTRY_FADE(task);
    READ_NAME_ENTRY_FADE("r0", "r1");
    register MenuFadeTask * activeFade asm("r8") = task;
    asm("" : "+h"(activeFade));
    PIN_NAME_RUN_REGISTER(AUnk_0800080C **, nextAddress, "r5", &work.next);
    PIN_NAME_RUN_REGISTER(AUnk_0800080C ***, owner, "r4", &work.nextAddress);
    if (static_cast<i32>(state) >= 0)
        goto checkFinished;
    do
    {
        HardwareContext_CommitFrame(self);
        READ_NAME_ENTRY_FADE("r0", "r1");
        if (static_cast<i32>(state) >= 0)
            break;
    } while (true);
    goto checkFinished;
    do
    {
        HardwareContext_UpdateKeys(self);
        NameEntryScene_HandleInput(self);
        NameEntryScene_UpdateCursor(self);
        NameEntryScene_DrawEnteredName(self);
        NameEntryScene_DrawKeyboardLabels(self);
        NameEntryScene_SubmitSprites(self);
        NameEntryScene_UpdateConfirmationDialog(self);
        HardwareContext_CommitFrame(self);
checkFinished:;
    } while (self->finished == 0);
    {
        PIN_NAME_RUN_REGISTER(int, speed, "r1", 0x889);
        NAME_ENTRY_FADE_ADDRESS();
        StartNameEntryFadeOut(fade, speed, 1, 1);
    }
    APPEND_NAME_ENTRY_FADE(activeFade);
    for (;;)
    {
        READ_NAME_ENTRY_FADE("r1", "r0");
        if (static_cast<i32>(state) >= 0)
            break;
        HardwareContext_CommitFrame(self);
    }
    PIN_NAME_RUN_REGISTER(AUnk_0800080C *, noScene, "r0", nullptr);
    work.next = noScene;
    work.nextAddress = nextAddress;
    *reinterpret_cast<AUnk_0800080C **>(owner + 1) = noScene;
    *nextAddress = noScene;
    *output = noScene;
    asm("" : "+m"(work.next));
    if (work.next != nullptr)
        delete work.next;
    DisplayFadeTask_Destroy(activeFade, 2);
    TileHandle_Release(&work.tiles, work.tiles.handle);
    TileHeapOwner_Destroy(&work.tiles, 2);
    return output;
}

#undef NAME_ENTRY_FADE_ADDRESS
#undef APPEND_NAME_ENTRY_FADE
#undef READ_NAME_ENTRY_FADE
#undef PIN_NAME_RUN_REGISTER
#undef KEEP_NAME_RUN_REGISTER

struct MusicPlayer;
EC MusicPlayer * Audio_GetSongPlayer(u16);
EC void FormatMessageInteger(i32, char *, u32);
EC char const * GetBirthdaySeasonName(u32) asm("func_0800E2E4");

#define KEEP_CHOICE_SETUP_REGISTER(v) asm("" : "+l"(v))
#define KEEP_CHOICE_SETUP_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_CHOICE_SETUP_REGISTER(T, v, reg, expr) register T v asm(reg) = expr; KEEP_CHOICE_SETUP_REGISTER(v)
#define CHOICE_SETUP_FIELD(T, v, r, ro, off) \
    PIN_CHOICE_SETUP_REGISTER(u32, v##Offset, ro, off); \
    PIN_CHOICE_SETUP_REGISTER(T, v, r, reinterpret_cast<T>(task + v##Offset))
// Address the local pools directly at their stack offsets.
#define CHOICE_SETUP_STACK_ADDRESS(T, v, reg, field) \
    register T v asm(reg); \
    asm volatile("add %0, sp, %2" : "=l"(v) : "m"(work.field), "i"(offsetof(ChoiceDialogSetupWork, field)))

EC SECTION(".text.func_08004EFC") NewGameRenderTask * NewGameChoiceDialog_CreateTask(void * storage, char const * farmerName, u32 birthday, char const * farmName, char const * volatile dogName)
{
    struct ChoiceDialogSetupWork
    {
        u32 dialogParameter;
        NameEntryTilePool * tileArgument;
        NameEntryResourcePool * resourceArgument;
        NameEntryTilePool tiles;
        NameEntryResourcePool resources;
        char birthdayDay[16];
        char const * farm;
    } work;
    u8 * task = static_cast<u8 *>(storage);
    PIN_CHOICE_SETUP_REGISTER(char const *, farmer, "r6", farmerName);
    register u32 packedBirthday asm("r8") = birthday;
    KEEP_CHOICE_SETUP_HIGH_REGISTER(packedBirthday);
    work.farm = farmName;
    asm("" : "+m"(work.farm));
    HardwareContext_Initialize(storage);
    reinterpret_cast<void **>(task)[1] = gNewGameChoiceDialogTaskVtable;
    {
        // Delay before allocating the dialog resources.
        PIN_CHOICE_SETUP_REGISTER(int, index, "r0", 3);
        PIN_CHOICE_SETUP_REGISTER(NameEntryResourcePool *, palettes, "r5", &work.resources);
        PIN_CHOICE_SETUP_REGISTER(char *, dayAddress, "r1", work.birthdayDay);
        register char * dayText asm("r9") = dayAddress;
        KEEP_CHOICE_SETUP_HIGH_REGISTER(dayText);
        PIN_CHOICE_SETUP_REGISTER(int, stop, "r1", -1);
        do
        {
            --index;
            KEEP_CHOICE_SETUP_REGISTER(index);
        } while (index != stop);
        PIN_CHOICE_SETUP_REGISTER(int, repeat, "r0", 3);
        PIN_CHOICE_SETUP_REGISTER(int, end, "r1", -1);
        do
        {
            --repeat;
            KEEP_CHOICE_SETUP_REGISTER(repeat);
        } while (repeat != end);
        CHOICE_SETUP_FIELD(u32 *, phase, "r1", "r2", 0x1A28);
        *phase = 2;
        PIN_CHOICE_SETUP_REGISTER(void *, windowStorage, "r4", __builtin_new(4));
        CHOICE_SETUP_STACK_ADDRESS(NameEntryTilePool *, tileInit, "r0", tiles);
        TilePool_Initialize(tileInit);
        ResourcePool_Initialize(palettes);
        work.dialogParameter = 0;
        CHOICE_SETUP_STACK_ADDRESS(NameEntryTilePool *, tileArgument, "r0", tiles);
        work.tileArgument = tileArgument;
        work.resourceArgument = palettes;
        asm("" : : "m"(work.dialogParameter), "m"(work.tileArgument), "m"(work.resourceArgument));
        void * window = CreateNameEntryMessageWindow(windowStorage, 0, 28, 4);
        CHOICE_SETUP_FIELD(void **, dialog, "r1", "r2", 0x1A2C);
        *dialog = window;
        ResourcePool_Destroy(palettes, 2);
        CHOICE_SETUP_STACK_ADDRESS(NameEntryTilePool *, tileRelease, "r0", tiles);
        TilePool_Destroy(tileRelease, 2);
        CHOICE_SETUP_FIELD(MusicPlayer **, player, "r4", "r0", 0x1A30);
        *player = Audio_GetSongPlayer(0xC8);
        CHOICE_SETUP_FIELD(char *, names, "r0", "r1", 0x1A34);
        PIN_CHOICE_SETUP_REGISTER(int, count, "r1", 3);
        PIN_CHOICE_SETUP_REGISTER(u32, clear, "r3", 0);
        PIN_CHOICE_SETUP_REGISTER(int, sentinel, "r2", -1);
        do
        {
            *names = clear;
            names += 16;
            --count;
            asm("" : "+l"(names), "+l"(count));
        } while (count != sentinel);
        CHOICE_SETUP_FIELD(u8 *, accepted, "r0", "r2", 0x1A76);
        PIN_CHOICE_SETUP_REGISTER(u32, initialZero, "r1", 0);
        register u32 zero asm("r10") = initialZero;
        KEEP_CHOICE_SETUP_HIGH_REGISTER(zero);
        PIN_CHOICE_SETUP_REGISTER(u32, acceptedZero, "r2", zero);
        *accepted = acceptedZero;

        CHOICE_SETUP_FIELD(char *, farmerText, "r5", "r0", 0x1A34);
        PIN_CHOICE_SETUP_REGISTER(u32, farmerLength, "r4", strlen(farmer));
        if (farmerLength > 15)
            farmerLength = 15;
        memcpy(farmerText, farmer, farmerLength);
        PIN_CHOICE_SETUP_REGISTER(char *, farmerEnd, "r0", farmerText + farmerLength);
        PIN_CHOICE_SETUP_REGISTER(u32, farmerTerminator, "r1", zero);
        *farmerEnd = farmerTerminator;
        PIN_CHOICE_SETUP_REGISTER(u32, dayBits, "r2", packedBirthday);
        PIN_CHOICE_SETUP_REGISTER(u32, day, "r0", ((dayBits << 25) >> 27) + 1);
        FormatMessageInteger(day, dayText, 2);
        PIN_CHOICE_SETUP_REGISTER(u32, seasonBits, "r1", packedBirthday);
        char const * seasonName = GetBirthdaySeasonName((seasonBits << 30) >> 30);
        register char const * seasonText asm("r9") = seasonName;
        KEEP_CHOICE_SETUP_HIGH_REGISTER(seasonText);
        CHOICE_SETUP_FIELD(char *, birthdayText, "r6", "r2", 0x1A44);
        PIN_CHOICE_SETUP_REGISTER(char const *, seasonSource, "r4", seasonText);
        PIN_CHOICE_SETUP_REGISTER(u32, birthdayLength, "r0", strlen(birthdayText));
        PIN_CHOICE_SETUP_REGISTER(char *, birthdayEnd, "r1", birthdayText + birthdayLength);
        register char * seasonOutput asm("r8") = birthdayEnd;
        KEEP_CHOICE_SETUP_HIGH_REGISTER(seasonOutput);
        PIN_CHOICE_SETUP_REGISTER(u32, maximum, "r1", 15);
        PIN_CHOICE_SETUP_REGISTER(u32, space, "r5", maximum - birthdayLength);
        if (space != 0)
        {
            PIN_CHOICE_SETUP_REGISTER(u32, seasonLength, "r4", strlen(seasonSource));
            if (seasonLength > space)
                seasonLength = space;
            memcpy(seasonOutput, seasonText, seasonLength);
            PIN_CHOICE_SETUP_REGISTER(char *, seasonEndBase, "r2", seasonOutput);
            PIN_CHOICE_SETUP_REGISTER(char *, seasonEnd, "r0", seasonEndBase + seasonLength);
            PIN_CHOICE_SETUP_REGISTER(u32, seasonTerminator, "r1", zero);
            *seasonEnd = seasonTerminator;
        }
        u32 seasonLength = strlen(birthdayText);
        birthdayText += seasonLength;
        KEEP_CHOICE_SETUP_REGISTER(birthdayText);
        PIN_CHOICE_SETUP_REGISTER(u32, dayMaximum, "r1", 15);
        PIN_CHOICE_SETUP_REGISTER(u32, daySpace, "r5", dayMaximum - seasonLength);
        if (daySpace != 0)
        {
            // Reload the formatted day from its fixed stack slot.
            register char * daySource asm("r0");
            asm volatile("add %0, sp, %1" : "=l"(daySource) : "i"(offsetof(ChoiceDialogSetupWork, birthdayDay)));
            PIN_CHOICE_SETUP_REGISTER(u32, dayLength, "r4", strlen(daySource));
            if (dayLength > daySpace)
                dayLength = daySpace;
            PIN_CHOICE_SETUP_REGISTER(char *, birthdayDestination, "r0", birthdayText);
            // Pass the local day buffer as the copy source.
            register char * dayArgument asm("r1");
            asm volatile("add %0, sp, %1" : "=l"(dayArgument) : "i"(offsetof(ChoiceDialogSetupWork, birthdayDay)), "l"(birthdayDestination));
            memcpy(birthdayDestination, dayArgument, dayLength);
            PIN_CHOICE_SETUP_REGISTER(char *, dayEnd, "r1", birthdayText + dayLength);
            *dayEnd = 0;
        }
        CHOICE_SETUP_FIELD(char *, farmText, "r5", "r2", 0x1A54);
        PIN_CHOICE_SETUP_REGISTER(u32, farmLength, "r4", strlen(work.farm));
        if (farmLength > 15)
            farmLength = 15;
        PIN_CHOICE_SETUP_REGISTER(char *, farmDestination, "r0", farmText);
        PIN_CHOICE_SETUP_REGISTER(char const *, farmSource, "r1", work.farm);
        memcpy(farmDestination, farmSource, farmLength);
        PIN_CHOICE_SETUP_REGISTER(char *, farmEnd, "r0", farmText + farmLength);
        PIN_CHOICE_SETUP_REGISTER(u32, nameTerminator, "r6", 0);
        *farmEnd = nameTerminator;
        CHOICE_SETUP_FIELD(char *, dogText, "r5", "r0", 0x1A64);
        PIN_CHOICE_SETUP_REGISTER(u32, dogLength, "r4", strlen(dogName));
        if (dogLength > 15)
            dogLength = 15;
        PIN_CHOICE_SETUP_REGISTER(char *, dogDestination, "r0", dogText);
        PIN_CHOICE_SETUP_REGISTER(char const *, dogSource, "r1", dogName);
        memcpy(dogDestination, dogSource, dogLength);
        PIN_CHOICE_SETUP_REGISTER(char *, dogEnd, "r0", dogText + dogLength);
        *dogEnd = nameTerminator;
    }
    return reinterpret_cast<NewGameRenderTask *>(task);
}

#undef CHOICE_SETUP_STACK_ADDRESS
#undef CHOICE_SETUP_FIELD
#undef PIN_CHOICE_SETUP_REGISTER
#undef KEEP_CHOICE_SETUP_HIGH_REGISTER
#undef KEEP_CHOICE_SETUP_REGISTER

EC DmaTransferQueue * HardwareContext_GetDmaQueue(void *);
EC void FillMessagePixelRect(MenuTextTileSize, void *, u32, u32, u32, u32, u32);

#define KEEP_NAME_DRAW_REGISTER(v) asm("" : "+l"(v))
#define KEEP_NAME_DRAW_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_NAME_DRAW_REGISTER(T, v, reg, expr) register T v asm(reg) = expr; KEEP_NAME_DRAW_REGISTER(v)
// Copy the DMA command as three words followed by its control word.
#define COPY_NAME_DRAW_DMA_COMMAND(dest, src, a, b, c) \
    do { \
        PIN_NAME_DRAW_REGISTER(DmaCommand *, copyDestination, "r0", dest); \
        PIN_NAME_DRAW_REGISTER(DmaCommand const *, copySource, "r1", src); \
        asm volatile("ldmia %1!, {" #a ", " #b ", " #c "}\n\tstmia %0!, {" #a ", " #b ", " #c "}\n\tldr %1, [%1]\n\tstr %1, [%0]" \
            : "+l"(copyDestination), "+l"(copySource) : : #a, #b, #c, "memory"); \
    } while (0)

EC SECTION(".text.func_0800637C") void NameEntryScene_DrawEnteredName(NameEntrySceneTask * self)
{
    struct
    {
        DmaCommand command;
        MenuTextTileSize fillDimensions;
        MenuTextTileSize nameDimensions;
        u32 count, insertCount;
        DmaCommand * buffer;
    } work;
    PIN_NAME_DRAW_REGISTER(NameEntrySceneTask *, task, "r5", self);
    PIN_NAME_DRAW_REGISTER(u32, size, "r0", 0xf0);
    size <<= 3;
    KEEP_NAME_DRAW_REGISTER(size);
    register u32 tileBytes asm("r9") = size;
    KEEP_NAME_DRAW_HIGH_REGISTER(tileBytes);
    PIN_NAME_DRAW_REGISTER(u32, width, "r1", 96);
    PIN_NAME_DRAW_REGISTER(u32, height, "r2", 16);
    PIN_NAME_DRAW_REGISTER(u32, color, "r3", 0);
    PIN_NAME_DRAW_REGISTER(MenuTextTileSize *, fillDimensions, "r0", &work.fillDimensions);
    PIN_NAME_DRAW_REGISTER(u32, tilesWide, "r6", 30);
    PIN_NAME_DRAW_REGISTER(u32, tilesHigh, "r4", 2);
    register u32 rows asm("r8") = tilesHigh;
    KEEP_NAME_DRAW_HIGH_REGISTER(rows);
    fillDimensions->width = tilesWide;
    PIN_NAME_DRAW_REGISTER(u32, fillRows, "r7", rows);
    fillDimensions->height = fillRows;
    register MenuTextTileSize fillSize asm("r0");
    // Load the packed width and height from the stack.
    asm volatile("ldr %0, [sp, #28]" : "=l"(fillSize) : : "memory");
    PIN_NAME_DRAW_REGISTER(u32, bufferOffset, "r7", 0x3C2C);
    PIN_NAME_DRAW_REGISTER(void *, pixels, "r4", reinterpret_cast<u8 *>(task) + bufferOffset);
    FillMessagePixelRect(fillSize, pixels, 0, color, width, height, color);
    PIN_NAME_DRAW_REGISTER(u32, nameOffset, "r0", offsetof(NameEntrySceneTask, enteredName));
    PIN_NAME_DRAW_REGISTER(char const *, enteredName, "r1", reinterpret_cast<char *>(task) + nameOffset);
    PIN_NAME_DRAW_REGISTER(MenuTextTileSize *, nameDimensions, "r0", &work.nameDimensions);
    nameDimensions->width = tilesWide;
    PIN_NAME_DRAW_REGISTER(u32, nameRows, "r2", rows);
    nameDimensions->height = nameRows;
    PIN_NAME_DRAW_REGISTER(MenuTextTileSize, nameSize, "r0", work.nameDimensions);
    DrawMessageTileString(nameSize, pixels, 144, 0, enteredName);
    PIN_NAME_DRAW_REGISTER(DmaTransferQueue *, queue, "r6", HardwareContext_GetDmaQueue(task));
    PIN_NAME_DRAW_REGISTER(u32, bytes, "r3", tileBytes);
    PIN_NAME_DRAW_REGISTER(u32, offset, "r2", bytes << 3);
    PIN_NAME_DRAW_REGISTER(u32, base, "r0", 0xc0);
    base <<= 19;
    KEEP_NAME_DRAW_REGISTER(base);
    PIN_NAME_DRAW_REGISTER(void *, vram, "r2", reinterpret_cast<void *>(offset + base));
    register DmaCommand * init asm("r0");
    // Pass the stack-allocated DMA command to the initializer.
    asm volatile("add %0, sp, #12" : "=l"(init) : "m"(work.command.is_fill));
    DmaCommand_InitializeCopy(init, pixels, vram, bytes);
    register DmaCommand * command asm("r4");
    // Hold the command address while growing or advancing the queue.
    asm volatile("add %0, sp, #12" : "=l"(command) : "m"(work.command.is_fill));
    register DmaCommand const * savedCommand asm("r9") = command;
    KEEP_NAME_DRAW_HIGH_REGISTER(savedCommand);
    PIN_NAME_DRAW_REGISTER(DmaCommand *, end, "r1", queue->end);
    PIN_NAME_DRAW_REGISTER(DmaCommand *, capacityEnd, "r0", queue->capacity_end);
    if (end != capacityEnd)
    {
        if (end != nullptr)
        {
            PIN_NAME_DRAW_REGISTER(DmaCommand *, copyDestination, "r0", end);
            register DmaCommand const * copySource asm("r1");
            // Reload the command address for the copy to the current queue tail.
            asm volatile("add %0, sp, #12" : "=l"(copySource) : "m"(work.command.is_fill), "l"(copyDestination));
            COPY_NAME_DRAW_DMA_COMMAND(copyDestination, copySource, r2, r5, r7);
        }
        queue->end++;
        return;
    }
    register DmaCommand * oldEnd asm("r10") = end;
    KEEP_NAME_DRAW_HIGH_REGISTER(oldEnd);
    work.insertCount = 1;
    asm("" : : "m"(work.insertCount));
    PIN_NAME_DRAW_REGISTER(int, occupiedBytes, "r0", reinterpret_cast<int>(end) - reinterpret_cast<int>(queue->begin));
    PIN_NAME_DRAW_REGISTER(u32, count, "r4", occupiedBytes >> 4);
    work.count = count;
    PIN_NAME_DRAW_REGISTER(u32 *, insertion, "r1", &work.insertCount);
    PIN_NAME_DRAW_REGISTER(u32 *, growth, "r0", &work.count);
    // Grow by the larger of the current count and the insertion count.
    asm("cmp %1, #1\n\tbhs 1f\n\tadd %0, %2, #0\n1:" : "+l"(growth) : "l"(count), "l"(insertion) : "cc");
    KEEP_NAME_DRAW_REGISTER(growth);
    PIN_NAME_DRAW_REGISTER(u32, growthCount, "r0", *growth);
    register DmaCommand * buffer asm("r0");
    register u32 allocationBytes asm("r8");
    // Allocate storage for the new capacity, retrying if malloc fails.
    asm volatile(".syntax unified\n\t"
        "adds %0, %2, %0\n\tcmp %0, #0\n\tbeq 1f\n\t"
        "lsls %2, %0, #4\n\tadds %0, %2, #0\n\tbl malloc\n\t"
        "mov %1, %2\n\tcmp %0, #0\n\tbne 2f\n\t"
        "mov %0, %1\n\tbl func_080D3BC0\n\tb 2f\n"
        "1:\n\tmovs %0, #0\n\tmov %1, %0\n"
        "2:\n\t.syntax divided"
        : "=l"(buffer), "=h"(allocationBytes), "+l"(count)
        : "0"(growthCount) : "r1", "r2", "r3", "lr", "cc", "memory");
    PIN_NAME_DRAW_REGISTER(DmaCommand *, allocated, "r5", buffer);
    work.buffer = allocated;
    asm("" : "+m"(work.buffer));
    PIN_NAME_DRAW_REGISTER(DmaCommand *, source, "r2", queue->begin);
    PIN_NAME_DRAW_REGISTER(DmaCommand *, destination, "r3", allocated);
    while (source != oldEnd)
    {
        if (destination != nullptr)
            COPY_NAME_DRAW_DMA_COMMAND(destination, source, r4, r5, r7);
        ++source;
        ++destination;
        asm("" : "+l"(source), "+l"(destination));
    }
    PIN_NAME_DRAW_REGISTER(DmaCommand *, next, "r5", destination);
    PIN_NAME_DRAW_REGISTER(u32, remaining, "r0", work.insertCount);
    if (remaining == 1)
    {
        if (next != nullptr)
            COPY_NAME_DRAW_DMA_COMMAND(next, savedCommand, r2, r3, r4);
        ++next;
    }
    else
    {
        PIN_NAME_DRAW_REGISTER(u32, copies, "r3", remaining);
        PIN_NAME_DRAW_REGISTER(DmaCommand *, cursor, "r2", next);
        while (copies != 0)
        {
            if (cursor != nullptr)
                COPY_NAME_DRAW_DMA_COMMAND(cursor, savedCommand, r4, r5, r7);
            --copies;
            ++cursor;
            asm("" : "+l"(copies), "+l"(cursor));
        }
        next = cursor;
    }
    PIN_NAME_DRAW_REGISTER(DmaCommand *, oldQueueEnd, "r2", queue->end);
    PIN_NAME_DRAW_REGISTER(DmaCommand *, oldBegin, "r0", queue->begin);
    PIN_NAME_DRAW_REGISTER(DmaCommand *, item, "r1", oldBegin);
    if (oldBegin != oldQueueEnd)
        do
        {
            ++item;
            KEEP_NAME_DRAW_REGISTER(item);
        } while (item != oldQueueEnd);
    DmaCommand * released;
    asm("" : "=l"(released) : "0"(oldBegin));
    if (released != nullptr)
        free(released);
    PIN_NAME_DRAW_REGISTER(char *, newEnd, "r0", reinterpret_cast<char *>(work.buffer));
    newEnd += allocationBytes;
    KEEP_NAME_DRAW_REGISTER(newEnd);
    DmaCommand * newBuffer = work.buffer;
    // Reserve the low scratch registers so the new queue base is loaded into r7.
    register u32 scratch1 asm("r1");
    register u32 scratch2 asm("r2");
    register u32 scratch3 asm("r3");
    register u32 scratch4 asm("r4");
    asm("" : "=l"(scratch1), "=l"(scratch2), "=l"(scratch3), "=l"(scratch4));
    asm("" : "+&l"(newBuffer) : "l"(scratch1), "l"(scratch2), "l"(scratch3), "l"(scratch4), "l"(next), "l"(queue), "l"(newEnd));
    queue->begin = newBuffer;
    queue->end = next;
    queue->capacity_end = reinterpret_cast<DmaCommand *>(newEnd);
}

#undef COPY_NAME_DRAW_DMA_COMMAND
#undef PIN_NAME_DRAW_REGISTER
#undef KEEP_NAME_DRAW_HIGH_REGISTER
#undef KEEP_NAME_DRAW_REGISTER

struct Farmer;
EC char const * GetFarmerName(Farmer const &);

EC char const * GetSaveSummaryFarmName(void const *) asm("GetName__C4Farm");
EC char const * GetSaveSummaryWeekday(u32) asm("func_0800E304");
EC char const * GetSaveSummarySeason(u32) asm("func_0800E2E4");

#define KEEP_SAVE_SUMMARY_REGISTER(v) asm("" : "+l"(v))
#define KEEP_SAVE_SUMMARY_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_SAVE_SUMMARY_REGISTER(T, v, reg, value) register T v asm(reg) = value; KEEP_SAVE_SUMMARY_REGISTER(v)
#define PIN_SAVE_SUMMARY_HIGH_REGISTER(T, v, reg, value) register T v asm(reg) = value; KEEP_SAVE_SUMMARY_HIGH_REGISTER(v)
#define APPEND_SAVE_SUMMARY_TEXT(dest, endReg, measured, source, finish) \
    do { \
        PIN_SAVE_SUMMARY_REGISTER(u32, used, "r0", strlen(dest)); \
        PIN_SAVE_SUMMARY_REGISTER(char *, end, endReg, dest + used); \
        PIN_SAVE_SUMMARY_REGISTER(u32, limit, "r1", 127); \
        PIN_SAVE_SUMMARY_REGISTER(u32, freeBytes, "r5", limit - used); \
        if (freeBytes != 0) { \
            PIN_SAVE_SUMMARY_REGISTER(u32, length, "r4", strlen(measured)); \
            if (length > freeBytes) \
                length = freeBytes; \
            PIN_SAVE_SUMMARY_REGISTER(char *, destination, "r0", end); \
            PIN_SAVE_SUMMARY_REGISTER(char const *, fragmentBytes, "r1", source); \
            memcpy(destination, fragmentBytes, length); \
            finish; \
        } \
    } while (0)
#define TERMINATE_SAVE_SUMMARY_TEXT(reg, zr, value) \
    PIN_SAVE_SUMMARY_REGISTER(char *, terminator, reg, end + length); \
    PIN_SAVE_SUMMARY_REGISTER(u32, zero, zr, value); \
    *terminator = zero
// Load localized date and name fragments from the summary literal pool.
#define APPEND_SAVE_SUMMARY_LITERAL(symbol, tmpReg, highReg, dest, finish) \
    do { \
        register char const * address asm(tmpReg); \
        asm("ldr %0, .LSaveSummary_" #symbol : "=l"(address)); \
        PIN_SAVE_SUMMARY_HIGH_REGISTER(char const *, fragment, highReg, address); \
        APPEND_SAVE_SUMMARY_TEXT(dest, "r7", fragment, fragment, finish); \
    } while (0)
// Store each line-control character in its local scratch slot.
#define APPEND_SAVE_SUMMARY_LINE_END(value, index) \
    do { \
        PIN_SAVE_SUMMARY_REGISTER(u32, control, "r1", value); \
        register char * slot asm("r0"); \
        if ((index) == 0) \
            asm volatile("add %0, sp, #32" : "=l"(slot)); \
        else \
            asm volatile("mov %0, sp\n\tadd %0, %1" : "=l"(slot) : "I"(32 + index)); \
        *slot = control; \
        PIN_SAVE_SUMMARY_REGISTER(u32, length, "r0", strlen(text)); \
        PIN_SAVE_SUMMARY_REGISTER(u32, withControl, "r3", length + 1); \
        if (withControl <= 127) { \
            PIN_SAVE_SUMMARY_REGISTER(char *, last, "r1", text + length); \
            PIN_SAVE_SUMMARY_REGISTER(u32, zero, "r2", 0); \
            PIN_SAVE_SUMMARY_REGISTER(u32, character, "r0", value); \
            *last = character; \
            PIN_SAVE_SUMMARY_REGISTER(char *, terminator, "r0", text + withControl); \
            *terminator = zero; \
        } \
    } while (0)

EC SECTION(".text.func_08003788") void NewGameMenu_FormatSaveSummary(void *, char * output, void const * data)
{
    struct
    {
        char number[24];
        u32 yearLimit;
        u32 year;
        char lineEnd[4];
        u8 const * volatile save;
        u32 unused;
    } work;
    PIN_SAVE_SUMMARY_REGISTER(char *, text, "r6", output);
    work.save = static_cast<u8 const *>(data);
    asm("" : "+m"(work.save));
    PIN_SAVE_SUMMARY_REGISTER(u32, initialZero, "r0", 0);
    PIN_SAVE_SUMMARY_HIGH_REGISTER(u32, empty, "r9", initialZero);
    PIN_SAVE_SUMMARY_REGISTER(u32, firstByte, "r1", empty);
    *text = firstByte;
    PIN_SAVE_SUMMARY_REGISTER(u8 const *, calendar, "r2", work.save);
    calendar += 16;
    KEEP_SAVE_SUMMARY_REGISTER(calendar);
    PIN_SAVE_SUMMARY_HIGH_REGISTER(u8 const *, packedDate, "r10", calendar);
    PIN_SAVE_SUMMARY_REGISTER(u32, yearLimit, "r3", 200);
    work.yearLimit = yearLimit;
    PIN_SAVE_SUMMARY_REGISTER(u8 const *, yearAddress, "r1", work.save);
    PIN_SAVE_SUMMARY_REGISTER(u32, yearFlags, "r0", yearAddress[16]);
    PIN_SAVE_SUMMARY_REGISTER(u32, decades, "r2", yearFlags >> 3);
    PIN_SAVE_SUMMARY_REGISTER(u32, sevenDecades, "r1", (decades << 3) - decades);
    yearFlags = (yearFlags << 29) >> 29;
    KEEP_SAVE_SUMMARY_REGISTER(yearFlags);
    PIN_SAVE_SUMMARY_REGISTER(u32, year, "r1", sevenDecades + yearFlags);
    work.year = year;
    PIN_SAVE_SUMMARY_REGISTER(u32 *, actualYear, "r2", &work.year);
    PIN_SAVE_SUMMARY_REGISTER(u32 *, displayedYear, "r0", &work.yearLimit);
    if (yearLimit > year)
        displayedYear = actualYear;
    KEEP_SAVE_SUMMARY_REGISTER(displayedYear);
    FormatMessageInteger(*displayedYear, work.number, 0);

    APPEND_SAVE_SUMMARY_LITERAL(gSaveSummaryYearPrefix, "r2", "r8", text, TERMINATE_SAVE_SUMMARY_TEXT("r0", "r1", empty));
    PIN_SAVE_SUMMARY_HIGH_REGISTER(char *, yearText, "r8", text);
    APPEND_SAVE_SUMMARY_TEXT(text, "r7", work.number, work.number, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    APPEND_SAVE_SUMMARY_LITERAL(gSaveSummaryYearSuffix, "r2", "r9", yearText, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    {
        PIN_SAVE_SUMMARY_REGISTER(u8 const *, date, "r2", packedDate);
        PIN_SAVE_SUMMARY_REGISTER(u32, season, "r0", date[1]);
        season = (season << 30) >> 30;
        KEEP_SAVE_SUMMARY_REGISTER(season);
        PIN_SAVE_SUMMARY_HIGH_REGISTER(char const *, seasonName, "r8", GetSaveSummarySeason(season));
        PIN_SAVE_SUMMARY_REGISTER(char const *, measureSeason, "r4", seasonName);
        APPEND_SAVE_SUMMARY_TEXT(text, "r7", measureSeason, seasonName, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    }
    {
        PIN_SAVE_SUMMARY_REGISTER(u8 const *, date, "r1", packedDate);
        PIN_SAVE_SUMMARY_REGISTER(u32, day, "r0", date[1]);
        day = ((day << 25) >> 27) + 1;
        KEEP_SAVE_SUMMARY_REGISTER(day);
        FormatMessageInteger(day, work.number, 0);
    }
    APPEND_SAVE_SUMMARY_LITERAL(gSaveSummaryDayPrefix, "r2", "r8", text, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    APPEND_SAVE_SUMMARY_TEXT(text, "r7", work.number, work.number, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    APPEND_SAVE_SUMMARY_LITERAL(gSaveSummaryDaySuffix, "r0", "r8", text, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    {
        PIN_SAVE_SUMMARY_REGISTER(u8 const *, date, "r1", packedDate);
        PIN_SAVE_SUMMARY_REGISTER(u32, years, "r2", date[0]);
        years = (years << 29) >> 29;
        KEEP_SAVE_SUMMARY_REGISTER(years);
        PIN_SAVE_SUMMARY_REGISTER(u32, dateBits, "r3", date[1]);
        PIN_SAVE_SUMMARY_REGISTER(u32, season, "r0", (dateBits << 30) >> 30);
        PIN_SAVE_SUMMARY_REGISTER(u32, day, "r3", (dateBits << 25) >> 27);
        years += 6;
        KEEP_SAVE_SUMMARY_REGISTER(years);
        PIN_SAVE_SUMMARY_REGISTER(u32, seasonDays, "r1", (season << 4) - season);
        seasonDays <<= 1;
        KEEP_SAVE_SUMMARY_REGISTER(seasonDays);
        PIN_SAVE_SUMMARY_REGISTER(u32, yearDays, "r0", (years << 4) - years);
        yearDays <<= 3;
        KEEP_SAVE_SUMMARY_REGISTER(yearDays);
        seasonDays += yearDays;
        KEEP_SAVE_SUMMARY_REGISTER(seasonDays);
        PIN_SAVE_SUMMARY_REGISTER(u32, weekday, "r2", day + seasonDays);
        if (weekday > 6)
            weekday %= 7;
        KEEP_SAVE_SUMMARY_REGISTER(weekday);
        PIN_SAVE_SUMMARY_REGISTER(u32, dayMask, "r0", 7);
        weekday &= dayMask;
        KEEP_SAVE_SUMMARY_REGISTER(weekday);
        PIN_SAVE_SUMMARY_HIGH_REGISTER(char const *, weekdayName, "r8", GetSaveSummaryWeekday(weekday));
        PIN_SAVE_SUMMARY_HIGH_REGISTER(char *, weekdayText, "r9", text);
        PIN_SAVE_SUMMARY_REGISTER(char const *, measureWeekday, "r4", weekdayName);
        APPEND_SAVE_SUMMARY_TEXT(text, "r7", measureWeekday, weekdayName, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
        APPEND_SAVE_SUMMARY_LITERAL(gSaveSummaryWeekdaySuffix, "r2", "r8", weekdayText, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    }
    APPEND_SAVE_SUMMARY_LINE_END(13, 0);
    APPEND_SAVE_SUMMARY_LINE_END(10, 1);
    {
        PIN_SAVE_SUMMARY_HIGH_REGISTER(char const *, farm, "r8", GetSaveSummaryFarmName(work.save + 20));
        PIN_SAVE_SUMMARY_REGISTER(char const *, measureFarm, "r4", farm);
        APPEND_SAVE_SUMMARY_TEXT(text, "r7", measureFarm, farm, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    }
    APPEND_SAVE_SUMMARY_LITERAL(gSaveSummaryFarmSuffix, "r2", "r8", text, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
    APPEND_SAVE_SUMMARY_LINE_END(13, 2);
    APPEND_SAVE_SUMMARY_LINE_END(10, 3);
    PIN_SAVE_SUMMARY_REGISTER(u8 const *, save, "r1", work.save);
    register u32 farmerOffset asm("r2");
    // Load the farmer record offset from the summary literal pool.
    asm("ldr %0, .LSaveSummary_farmerOffset" : "=l"(farmerOffset));
    PIN_SAVE_SUMMARY_REGISTER(Farmer const *, farmerAddress, "r0", reinterpret_cast<Farmer const *>(save + farmerOffset));
    char const * farmer = GetFarmerName(*farmerAddress);
    // Keep the farmer name in a saved low register across the length and copy calls.
    register u32 scratch1 asm("r1");
    register u32 scratch2 asm("r2");
    register u32 scratch3 asm("r3");
    register u32 scratch4 asm("r4");
    register u32 scratch5 asm("r5");
    asm("" : "=l"(scratch1), "=l"(scratch2), "=l"(scratch3), "=l"(scratch4), "=l"(scratch5));
    asm("" : "+&l"(farmer) : "l"(scratch1), "l"(scratch2), "l"(scratch3), "l"(scratch4), "l"(scratch5), "l"(text));
    PIN_SAVE_SUMMARY_REGISTER(char const *, measureFarmer, "r4", farmer);
    APPEND_SAVE_SUMMARY_TEXT(text, "r6", measureFarmer, farmer, TERMINATE_SAVE_SUMMARY_TEXT("r1", "r0", 0));
}

asm(".pushsection .text.func_08003788,\"ax\",%progbits\n"
    ".balign 4, 0\n"
    ".LSaveSummary_gSaveSummaryYearPrefix: .word gUnk_080E874C\n"
    ".LSaveSummary_gSaveSummaryYearSuffix: .word gUnk_080E8754\n"
    ".LSaveSummary_gSaveSummaryDayPrefix: .word gUnk_080E8758\n"
    ".LSaveSummary_gSaveSummaryDaySuffix: .word gUnk_080E8760\n"
    ".LSaveSummary_gSaveSummaryWeekdaySuffix: .word gUnk_080E8764\n"
    ".LSaveSummary_gSaveSummaryFarmSuffix: .word gUnk_080E8768\n"
    ".LSaveSummary_farmerOffset: .word 0x1BD8\n"
    ".popsection");

#undef APPEND_SAVE_SUMMARY_LINE_END
#undef APPEND_SAVE_SUMMARY_LITERAL
#undef TERMINATE_SAVE_SUMMARY_TEXT
#undef APPEND_SAVE_SUMMARY_TEXT
#undef PIN_SAVE_SUMMARY_HIGH_REGISTER
#undef PIN_SAVE_SUMMARY_REGISTER
#undef KEEP_SAVE_SUMMARY_HIGH_REGISTER
#undef KEEP_SAVE_SUMMARY_REGISTER

struct SetupVBlankDispatcher { void * state; };
EC SetupVBlankDispatcher * InitializeSetupVBlank(SetupVBlankDispatcher *) asm("VBlankDispatcher_Initialize");
EC void DestroySetupVBlank(SetupVBlankDispatcher *, u32) asm("VBlankDispatcher_Destroy");
EC void Audio_StartOrChangeSong(u16);
EC void InitializeBirthdayScene(void *, u32) asm("func_0806E9D8");
EC void RunBirthdayScene(AUnk_0800080C **, void *) asm("func_0806EA30");
EC u32 GetBirthdaySceneResult(void *) asm("func_0806EA6C");
EC void DestroyBirthdayScene(void *, u32) asm("func_0806EA00");
EC u32 ReadSetupConfirmation(NewGameChoiceDialogScene *) asm("NewGameChoiceDialogScene_GetResult");
extern char gSetupFarmerNamePrompt[] asm("gUnk_080E8934");
extern char gSetupFarmNamePrompt[] asm("gUnk_080E893C");
extern char gSetupDogNamePrompt[] asm("gUnk_080E8944");
extern void * gBaseTransitionVtable[] asm("__vt_13AUnk_0800080C");
extern void * gNewGameStartTransitionVtable[] asm("vtable_unk_080E5A78");

#define KEEP_SETUP_REGISTER(v) asm("" : "+l"(v))
#define KEEP_SETUP_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_SETUP_REGISTER(T, v, reg, value) register T v asm(reg) = value; KEEP_SETUP_REGISTER(v)
#define PIN_SETUP_HIGH_REGISTER(T, v, reg, value) register T v asm(reg) = value; KEEP_SETUP_HIGH_REGISTER(v)
// Address the scene scratch slots directly on the stack.
#define SETUP_STACK_ADDRESS(T, v, reg, off) \
    register T v asm(reg); \
    asm volatile("add %0, sp, %1" : "=l"(v) : "I"(off))
#define SETUP_STACK_ADDRESS_IN_TWO_STEPS(T, v, reg, off) \
    register T v asm(reg); \
    asm volatile("mov %0, sp\n\tadd %0, %1" : "=l"(v) : "I"(off))
#define DELETE_SETUP_TRANSITION(field) \
    do { \
        PIN_SETUP_REGISTER(AUnk_0800080C *, transition, "r1", work.field); \
        delete transition; \
    } while (0)
#define LIMIT_SETUP_NAME_LENGTH(value) \
    PIN_SETUP_REGISTER(u32, length, "r4", strlen(value)); \
    if (length > 12) \
        length = 12
#define READ_SETUP_NAME(prompt, initial, destination, finish) \
    do { \
        PIN_SETUP_REGISTER(NewGameSceneTaskOwner *, nameScene, "r0", reinterpret_cast<NewGameSceneTaskOwner *>(scene)); \
        PIN_SETUP_REGISTER(char *, promptText, "r1", prompt); \
        initial; \
        NameEntryScene_Initialize(nameScene, promptText, reinterpret_cast<u32>(previous)); \
        NameEntryScene_Run(nextScene, scene); \
        DELETE_SETUP_TRANSITION(next); \
        PIN_SETUP_REGISTER(char const *, returnedName, "r0", NameEntryScene_GetName(scene)); \
        PIN_SETUP_REGISTER(char const *, name, "r5", returnedName); \
        LIMIT_SETUP_NAME_LENGTH(returnedName); \
        destination; \
        memcpy(nameOutput, name, length); \
        finish; \
        PIN_SETUP_REGISTER(u32, terminator, "r1", 0); \
        *end = terminator; \
        NameEntryScene_Destroy(reinterpret_cast<NewGameSceneTaskOwner *>(scene), 2); \
    } while (0)

struct NewGameStartTransition
{
    void ** vtable;
    char farm[16];
    char farmer[16];
    u8 birthday;
    u8 padding[3];
    char dog[16];
};

EC SECTION(".text.func_08004C68") AUnk_0800080C ** NewGameSetupScene_Run(AUnk_0800080C ** result)
{
    struct
    {
        SetupVBlankDispatcher vblank;
        char farmer[16];
        char farm[16];
        char dog[16];
        union
        {
            NameEntryScene scene;
            AUnk_0800080C * transition;
        } reusable;
        AUnk_0800080C * next;
        AUnk_0800080C ** savedAddress;
        AUnk_0800080C * savedTransition;
        AUnk_0800080C ** volatile output;
        char * volatile dogAddress;
        AUnk_0800080C ** volatile transitionAddress;
        AUnk_0800080C *** volatile ownerAddress;
    } work;
    work.output = result;
    InitializeSetupVBlank(&work.vblank);
    Audio_StartOrChangeSong(0x23);
    PIN_SETUP_REGISTER(char *, farmerInitial, "r4", work.farmer);
    PIN_SETUP_REGISTER(u32, zero, "r0", 0);
    *farmerInitial = zero;
    PIN_SETUP_REGISTER(char *, farmInitial, "r3", work.farm);
    *farmInitial = zero;
    SETUP_STACK_ADDRESS(char *, dogInitial, "r2", 0x28);
    *dogInitial = zero;
    zero -= 4;
    KEEP_SETUP_REGISTER(zero);
    register u32 birthday asm("r8");
    asm("" : "=h"(birthday));
    PIN_SETUP_REGISTER(u32, initialBits, "r1", birthday);
    zero &= initialBits;
    KEEP_SETUP_REGISTER(zero);
    PIN_SETUP_REGISTER(u32, dayMask, "r1", 0x7d);
    dayMask = -dayMask;
    KEEP_SETUP_REGISTER(dayMask);
    zero &= dayMask;
    KEEP_SETUP_REGISTER(zero);
    birthday = zero;
    KEEP_SETUP_HIGH_REGISTER(birthday);
    PIN_SETUP_HIGH_REGISTER(char *, farm, "r9", farmInitial);
    SETUP_STACK_ADDRESS_IN_TWO_STEPS(NameEntryScene *, sceneAddress, "r0", 0x38);
    work.transitionAddress = reinterpret_cast<AUnk_0800080C **>(sceneAddress);
    SETUP_STACK_ADDRESS_IN_TWO_STEPS(AUnk_0800080C ***, ownerAddress, "r1", 0x44);
    work.ownerAddress = ownerAddress;
    PIN_SETUP_REGISTER(NameEntryScene *, scene, "r6", sceneAddress);
    SETUP_STACK_ADDRESS(char *, farmerAddress, "r0", 8);
    PIN_SETUP_HIGH_REGISTER(char *, farmer, "r10", farmerAddress);
    // Keep the temporary scene result address in the remaining saved low register.
    AUnk_0800080C ** nextScene = &work.next;
    register u32 unavailable0 asm("r0");
    register u32 unavailable1 asm("r1");
    register u32 unavailable2 asm("r2");
    register u32 unavailable3 asm("r3");
    register u32 unavailable4 asm("r4");
    register u32 unavailable5 asm("r5");
    asm("" : "=l"(unavailable0), "=l"(unavailable1), "=l"(unavailable2), "=l"(unavailable3), "=l"(unavailable4), "=l"(unavailable5));
    asm("" : "=&l"(nextScene) : "0"(nextScene), "l"(unavailable0), "l"(unavailable1), "l"(unavailable2), "l"(unavailable3), "l"(unavailable4), "l"(unavailable5), "l"(scene));
    for (;;)
    {
        READ_SETUP_NAME(gSetupFarmerNamePrompt, PIN_SETUP_REGISTER(char *, previous, "r2", farmer),
            PIN_SETUP_REGISTER(char *, nameOutput, "r0", farmer),
            PIN_SETUP_REGISTER(char *, nameBase, "r1", farmer); PIN_SETUP_REGISTER(char *, end, "r0", nameBase + length));
        InitializeBirthdayScene(scene, birthday);
        RunBirthdayScene(nextScene, scene);
        DELETE_SETUP_TRANSITION(next);
        birthday = GetBirthdaySceneResult(scene);
        KEEP_SETUP_HIGH_REGISTER(birthday);
        DestroyBirthdayScene(scene, 2);
        READ_SETUP_NAME(gSetupFarmNamePrompt, PIN_SETUP_REGISTER(char *, previous, "r2", farm),
            PIN_SETUP_REGISTER(char *, nameOutput, "r0", farm),
            PIN_SETUP_REGISTER(char *, nameBase, "r1", farm); PIN_SETUP_REGISTER(char *, end, "r0", nameBase + length));
        READ_SETUP_NAME(gSetupDogNamePrompt, SETUP_STACK_ADDRESS(char *, previous, "r2", 0x28),
            SETUP_STACK_ADDRESS(char *, nameOutput, "r0", 0x28),
            /* Form the dog-name end pointer from its stack offset. */
            register char * nameBase asm("r0"); asm volatile("mov %0, sp" : "=l"(nameBase)); nameBase += length; KEEP_SETUP_REGISTER(nameBase);
            PIN_SETUP_REGISTER(char *, end, "r0", nameBase + 0x28));
        SETUP_STACK_ADDRESS(char *, dog, "r0", 0x28);
        NewGameChoiceDialogScene_Initialize(reinterpret_cast<NewGameSceneTaskOwner *>(scene), farmer,
            reinterpret_cast<void *>(birthday), reinterpret_cast<u32>(farm), reinterpret_cast<u32>(dog));
        NewGameChoiceDialogScene_Run(nextScene, reinterpret_cast<NewGameChoiceDialogScene *>(scene));
        DELETE_SETUP_TRANSITION(next);
        u32 answer = ReadSetupConfirmation(reinterpret_cast<NewGameChoiceDialogScene *>(scene));
        KEEP_SETUP_REGISTER(answer);
        // Keep only the confirmation byte returned by the dialog.
        asm(".syntax unified\n\tlsls %0, %0, #24\n\tlsrs %0, %0, #24\n\t.syntax divided" : "+l"(answer) : : "cc");
        NewGameChoiceDialogScene_Destroy(reinterpret_cast<NewGameSceneTaskOwner *>(scene), 2);
        if (answer != 0)
            break;
    }
    PIN_SETUP_REGISTER(NewGameStartTransition *, transition, "r6", static_cast<NewGameStartTransition *>(__builtin_new(sizeof(NewGameStartTransition))));
    PIN_SETUP_REGISTER(char *, farmSource, "r0", farm);
    SETUP_STACK_ADDRESS(char *, farmerArgument, "r1", 8);
    farmer = farmerArgument;
    KEEP_SETUP_HIGH_REGISTER(farmer);
    SETUP_STACK_ADDRESS_IN_TWO_STEPS(char *, dogArgument, "r1", 0x28);
    work.dogAddress = dogArgument;
    PIN_SETUP_REGISTER(void **, baseVtable, "r1", gBaseTransitionVtable);
    transition->vtable = baseVtable;
    asm("" : "+m"(transition->vtable));
    PIN_SETUP_REGISTER(void **, startVtable, "r1", gNewGameStartTransitionVtable);
    PIN_SETUP_REGISTER(char *, destination, "r5", reinterpret_cast<char *>(transition));
    // Set the start-transition vtable and advance to the farm name.
    asm volatile("stmia %0!, {%1}" : "+l"(destination) : "l"(startVtable) : "memory");
    {
        LIMIT_SETUP_NAME_LENGTH(farmSource);
        PIN_SETUP_REGISTER(char *, farmCopyDestination, "r0", destination);
        PIN_SETUP_REGISTER(char const *, farmCopySource, "r1", farm);
        memcpy(farmCopyDestination, farmCopySource, length);
        PIN_SETUP_REGISTER(char *, end, "r0", destination + length);
        PIN_SETUP_REGISTER(u32, nameTerminator, "r7", 0);
        *end = nameTerminator;
        destination = reinterpret_cast<char *>(transition);
        KEEP_SETUP_REGISTER(destination);
        destination += offsetof(NewGameStartTransition, farmer);
        KEEP_SETUP_REGISTER(destination);
        {
            LIMIT_SETUP_NAME_LENGTH(farmer);
            PIN_SETUP_REGISTER(char *, farmerCopyDestination, "r0", destination);
            SETUP_STACK_ADDRESS(char *, farmerCopy, "r1", 8);
            memcpy(farmerCopyDestination, farmerCopy, length);
            PIN_SETUP_REGISTER(char *, farmerEnd, "r0", destination + length);
            *farmerEnd = nameTerminator;
        }
    }
    PIN_SETUP_REGISTER(u8 *, birthdayAddress, "r0", reinterpret_cast<u8 *>(transition));
    birthdayAddress += offsetof(NewGameStartTransition, birthday);
    KEEP_SETUP_REGISTER(birthdayAddress);
    PIN_SETUP_REGISTER(u32, chosenBirthday, "r1", birthday);
    *birthdayAddress = chosenBirthday;
    destination = reinterpret_cast<char *>(transition);
    KEEP_SETUP_REGISTER(destination);
    destination += offsetof(NewGameStartTransition, dog);
    KEEP_SETUP_REGISTER(destination);
    {
        LIMIT_SETUP_NAME_LENGTH(work.dogAddress);
        PIN_SETUP_REGISTER(char *, copyDogDestination, "r0", destination);
        SETUP_STACK_ADDRESS(char *, dogCopy, "r1", 0x28);
        memcpy(copyDogDestination, dogCopy, length);
        PIN_SETUP_REGISTER(char *, end, "r0", destination + length);
        PIN_SETUP_REGISTER(u32, terminator, "r1", 0);
        *end = terminator;
    }
    AUnk_0800080C * next = reinterpret_cast<AUnk_0800080C *>(transition);
    work.reusable.transition = next;
    work.savedAddress = work.transitionAddress;
    asm("" : : "m"(work.savedAddress));
    PIN_SETUP_REGISTER(AUnk_0800080C ***, savedOwner, "r1", work.ownerAddress);
    *reinterpret_cast<AUnk_0800080C **>(savedOwner + 1) = next;
    PIN_SETUP_REGISTER(AUnk_0800080C *, clear, "r0", nullptr);
    PIN_SETUP_REGISTER(AUnk_0800080C **, pending, "r1", work.transitionAddress);
    *pending = clear;
    *work.output = next;
    asm("" : "+m"(work.reusable.transition));
    AUnk_0800080C * unusedTransition = *reinterpret_cast<AUnk_0800080C * volatile *>(&work.reusable.transition);
    KEEP_SETUP_REGISTER(unusedTransition);
    delete unusedTransition;
    DestroySetupVBlank(&work.vblank, 2);
    return work.output;
}

#undef READ_SETUP_NAME
#undef LIMIT_SETUP_NAME_LENGTH
#undef DELETE_SETUP_TRANSITION
#undef SETUP_STACK_ADDRESS_IN_TWO_STEPS
#undef SETUP_STACK_ADDRESS
#undef PIN_SETUP_HIGH_REGISTER
#undef PIN_SETUP_REGISTER
#undef KEEP_SETUP_HIGH_REGISTER
#undef KEEP_SETUP_REGISTER

#define KEEP_KEYBOARD_REGISTER(v) asm("" : "+l"(v))
#define KEEP_KEYBOARD_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_KEYBOARD_REGISTER(T, v, reg, expr) register T v asm(reg) = (expr); KEEP_KEYBOARD_REGISTER(v)
#define PIN_KEYBOARD_HIGH_REGISTER(T, v, reg, expr) register T v asm(reg) = (expr); KEEP_KEYBOARD_HIGH_REGISTER(v)
// Address the DMA command and tile sizes in their stack slots.
#define KEYBOARD_STACK_ADDRESS(T, v, reg, offset) register T v asm(reg); asm volatile("add %0, sp, %1" : "=l"(v) : "I"(offset))
#define KEYBOARD_STACK_ADDRESS_IN_TWO_STEPS(T, v, reg, offset) register T v asm(reg); asm volatile("mov %0, sp\n\tadd %0, %1" : "=l"(v) : "I"(offset))
// Load keyboard offsets and text pointers from the local literal pools.
#define KEYBOARD_LITERAL(T, v, reg, label) register T v asm(reg); asm volatile("ldr %0, .LKeyboard_" #label : "=l"(v))
// Copy the source, destination, size, and control words of a DMA command.
#define COPY_KEYBOARD_DMA_COMMAND(dst, src, a, b, c) \
    asm volatile("ldmia %1!, {" #a ", " #b ", " #c "}\n\tstmia %0!, {" #a ", " #b ", " #c "}\n\tldr %1, [%1]\n\tstr %1, [%0]" : "+l"(dst), "+l"(src) : : #a, #b, #c, "memory")
#define COPY_KEYBOARD_DMA_COMMAND_AT(dst, src, a, b, c) do { PIN_KEYBOARD_REGISTER(DmaCommand *, d, "r0", dst); PIN_KEYBOARD_REGISTER(DmaCommand const *, s, "r1", src); COPY_KEYBOARD_DMA_COMMAND(d,s,a,b,c); } while(0)
#define ADVANCE_KEYBOARD_ROW(oneReg, sizeReg) \
    do { PIN_KEYBOARD_REGISTER(u32, one, oneReg, 1); row += one; KEEP_KEYBOARD_HIGH_REGISTER(row); PIN_KEYBOARD_REGISTER(u32, size, sizeReg, 0xf0); size <<= 3; KEEP_KEYBOARD_REGISTER(size); size <<= 3; KEEP_KEYBOARD_REGISTER(size); w.keyboardTilesBytes = size; } while (0)
#define ENQUEUE_KEYBOARD_DMA(isRow, countOffset, allocationReg, commandExpr, limitReg, onceA, onceB, onceC) \
    do { \
        PIN_KEYBOARD_REGISTER(DmaCommand *, end, "r1", queue->end); \
        PIN_KEYBOARD_REGISTER(DmaCommand *, capacity, "r0", queue->capacity_end); \
        if (end != capacity) { \
            if (end) { \
                PIN_KEYBOARD_REGISTER(DmaCommand *, destArg, "r0", end); \
                KEYBOARD_STACK_ADDRESS(DmaCommand const *, commandArg, "r1", 4); \
                COPY_KEYBOARD_DMA_COMMAND(destArg, commandArg, onceA, onceB, onceC); \
            } \
            ++queue->end; \
            if (isRow) { \
                ADVANCE_KEYBOARD_ROW("r0", "r1"); \
                /* Skip the keyboard-row literal pool after appending a DMA command. */ \
                asm volatile("b .LKeyboard_rowDone\n\t.balign 4,0\n.LKeyboard_dirtyOffset: .word 0x4637\n.LKeyboard_footerOffset: .word 0x34a8\n.LKeyboard_rowLabels: .word gUnk_080E8997"); \
            } else { \
                /* Skip the footer text pointer after appending its DMA command. */ \
                asm volatile("b .LKeyboard_footerDone\n\t.balign 4,0\n.LKeyboard_secondPageLabelB: .word gUnk_080E8C14"); \
            } \
        } \
        { \
            w.oldEnd = end; \
            PIN_KEYBOARD_REGISTER(u32, one, "r0", 1); w.countPairs[(countOffset) + 1] = one; \
            PIN_KEYBOARD_REGISTER(DmaCommand *, begin, "r0", queue->begin); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, limit, limitReg, end); \
            PIN_KEYBOARD_REGISTER(int, bytesUsed, "r0", reinterpret_cast<int>(limit) - reinterpret_cast<int>(begin)); \
            PIN_KEYBOARD_REGISTER(u32, count, "r4", bytesUsed >> 4); \
            w.countPairs[countOffset] = count; \
            KEYBOARD_STACK_ADDRESS(u32 *, onePtr, "r1", 0x1c + 4 * ((countOffset) + 1)); \
            KEYBOARD_STACK_ADDRESS(u32 *, countPtr, "r0", 0x1c + 4 * (countOffset)); \
            /* Grow by the larger of the old count and new insertion count. */ \
            asm("cmp %1, #1\n\tbhs 1f\n\tadd %0, %2, #0\n1:" : "+l"(countPtr) : "l"(count), "l"(onePtr) : "cc"); \
            PIN_KEYBOARD_REGISTER(u32, growBy, "r0", *countPtr); \
            register DmaCommand * allocated asm("r0"); \
            register u32 allocationBytes asm(allocationReg); \
            /* Allocate the expanded queue and fall back if malloc fails. */ \
            asm volatile(".syntax unified\n\t" \
                "adds %0, %2, %0\n\tcmp %0, #0\n\tbeq 1f\n\t" \
                "lsls %2, %0, #4\n\tadds %0, %2, #0\n\tbl malloc\n\t" \
                "mov %1, %2\n\tcmp %0, #0\n\tbne 2f\n\t" \
                "mov %0, %1\n\tbl func_080D3BC0\n\tb 2f\n" \
                "1:\n\tmovs %0, #0\n\tmov %1, %0\n" \
                "2:\n\t.syntax divided" \
                : "=l"(allocated), "=h"(allocationBytes), "+l"(count) \
                : "0"(growBy) : "r1", "r2", "r3", "lr", "cc", "memory"); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, newBuffer, "r4", allocated); \
            w.buffer = newBuffer; \
            PIN_KEYBOARD_REGISTER(DmaCommand *, source, "r2", queue->begin); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, dest, "r3", newBuffer); \
            if (isRow) ADVANCE_KEYBOARD_ROW("r4", "r6"); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, firstLimit, "r7", w.oldEnd); \
            if (source != firstLimit) do { \
                if (dest) COPY_KEYBOARD_DMA_COMMAND_AT(dest, source, r4, r6, r7); \
                ++source; KEEP_KEYBOARD_REGISTER(source); ++dest; KEEP_KEYBOARD_REGISTER(dest); \
                PIN_KEYBOARD_REGISTER(DmaCommand *, nextLimit, "r0", w.oldEnd); \
                if (source == nextLimit) break; \
            } while (true); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, next, "r4", dest); \
            PIN_KEYBOARD_REGISTER(u32, remaining, "r0", w.countPairs[(countOffset) + 1]); \
            if (remaining == 1) { \
                if (next) COPY_KEYBOARD_DMA_COMMAND_AT(next, commandExpr, r2, r3, r6); \
                ++next; \
            } else { \
                PIN_KEYBOARD_REGISTER(u32, copies, "r3", remaining); \
                PIN_KEYBOARD_REGISTER(DmaCommand *, cursor, "r2", next); \
                KEEP_KEYBOARD_REGISTER(copies); \
                if (copies) do { \
                    if (cursor) COPY_KEYBOARD_DMA_COMMAND_AT(cursor, commandExpr, r4, r6, r7); \
                    --copies; KEEP_KEYBOARD_REGISTER(copies); ++cursor; KEEP_KEYBOARD_REGISTER(cursor); \
                } while (copies); \
                next = cursor; \
            } \
            PIN_KEYBOARD_REGISTER(DmaCommand *, oldQueueEnd, "r2", queue->end); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, oldBegin, "r0", queue->begin); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, item, "r1", oldBegin); \
            if (oldBegin != oldQueueEnd) do { ++item; KEEP_KEYBOARD_REGISTER(item); } while (item != oldQueueEnd); \
            DmaCommand * released; asm("" : "=l"(released) : "0"(oldBegin)); \
            if (released) free(released); \
            PIN_KEYBOARD_REGISTER(char *, newEnd, "r0", reinterpret_cast<char *>(w.buffer)); \
            newEnd += allocationBytes; KEEP_KEYBOARD_REGISTER(newEnd); \
            PIN_KEYBOARD_REGISTER(DmaCommand *, newBase, "r7", w.buffer); \
            queue->begin = newBase; queue->end = next; queue->capacity_end = reinterpret_cast<DmaCommand *>(newEnd); \
        } \
    } while (0)

EC SECTION(".text.func_080064E8") void NameEntryScene_DrawKeyboardLabels(NameEntrySceneTask * self)
{
    struct {
        DmaCommand command;
        MenuTextTileSize sizes[2];
        u32 volatile countPairs[8];
        DmaCommand const * volatile commandAddress;
        MenuTextTileSize * volatile fillRowSize;
        MenuTextTileSize * volatile drawRowSize;
        MenuTextTileSize * volatile fillFooterSize;
        u32 volatile keyboardTilesBytes;
        char * volatile footer;
        DmaCommand * volatile oldEnd;
        DmaCommand * volatile buffer;
    } w;
    PIN_KEYBOARD_HIGH_REGISTER(NameEntrySceneTask *, task, "r10", self);
    KEYBOARD_LITERAL(u8 *, dirty, "r0", dirtyOffset);
    dirty += reinterpret_cast<u32>(task);
    KEEP_KEYBOARD_REGISTER(dirty);
    if (!*dirty) return;
    PIN_KEYBOARD_REGISTER(u32, firstRow, "r0", 1);
    PIN_KEYBOARD_HIGH_REGISTER(u32, row, "r8", firstRow);
    KEYBOARD_STACK_ADDRESS_IN_TWO_STEPS(MenuTextTileSize *, fillRowSize, "r1", 0x14); w.fillRowSize = fillRowSize;
    KEYBOARD_STACK_ADDRESS_IN_TWO_STEPS(MenuTextTileSize *, drawRowSize, "r2", 0x18); w.drawRowSize = drawRowSize;
    KEYBOARD_STACK_ADDRESS_IN_TWO_STEPS(MenuTextTileSize *, fillFooterSize, "r3", 0x24); w.fillFooterSize = fillFooterSize;
    KEYBOARD_LITERAL(char *, footerPixels, "r4", footerOffset);
    footerPixels += reinterpret_cast<u32>(task); KEEP_KEYBOARD_REGISTER(footerPixels); w.footer = footerPixels;
    KEYBOARD_STACK_ADDRESS_IN_TWO_STEPS(DmaCommand const *, commandAddress, "r6", 4); w.commandAddress = commandAddress;
    // Reserve the other low registers so the row calculation can use r7.
    register u32 scratch0 asm("r0"), scratch1 asm("r1"), scratch2 asm("r2"), scratch3 asm("r3");
    register u32 scratch4 asm("r4"), scratch5 asm("r5"), scratch6 asm("r6");
    u32 reservedLowRegister;
    asm("" : "=l"(scratch0), "=l"(scratch1), "=l"(scratch2), "=l"(scratch3), "=l"(scratch4), "=l"(scratch5), "=l"(scratch6));
    asm volatile("" : "=&l"(reservedLowRegister) : "l"(scratch0), "l"(scratch1), "l"(scratch2), "l"(scratch3), "l"(scratch4), "l"(scratch5), "l"(scratch6));
    do {
        asm volatile("" : : "l"(reservedLowRegister));
        PIN_KEYBOARD_REGISTER(u32, rowNumber, "r7", row);
        PIN_KEYBOARD_REGISTER(u32, rowOffset, "r4", rowNumber << 4);
        rowOffset -= rowNumber; KEEP_KEYBOARD_REGISTER(rowOffset); rowOffset <<= 5; KEEP_KEYBOARD_REGISTER(rowOffset);
        // Include the last row in the row-buffer stride calculation.
        asm("add %0, %1" : "+l"(rowOffset) : "h"(row));
        rowOffset <<= 2; KEEP_KEYBOARD_REGISTER(rowOffset);
        PIN_KEYBOARD_REGISTER(char *, base, "r0", reinterpret_cast<char *>(task));
        register char * pixels asm("r1");
        // Address the current row’s tile buffer.
        asm("add %0, %1, %2" : "=l"(pixels) : "l"(rowOffset), "l"(base));
        KEEP_KEYBOARD_REGISTER(pixels);
        KEYBOARD_STACK_ADDRESS(MenuTextTileSize *, size, "r0", 0x14);
        PIN_KEYBOARD_REGISTER(u32, width, "r2", 30); size->width = width;
        PIN_KEYBOARD_REGISTER(u32, height, "r6", 2);
        PIN_KEYBOARD_REGISTER(MenuTextTileSize *, fillSize, "r3", w.fillRowSize); fillSize->height = height;
        PIN_KEYBOARD_REGISTER(MenuTextTileSize, dimensions, "r0", w.sizes[0]);
        pixels += 12; KEEP_KEYBOARD_REGISTER(pixels);
        FillMessageTiles(dimensions, pixels, 0);
        PIN_KEYBOARD_REGISTER(u32, pageOffset, "r0", 0x8c); pageOffset <<= 7; KEEP_KEYBOARD_REGISTER(pageOffset);
        // Address the selected keyboard page field.
        asm("add %0, %1" : "+l"(pageOffset) : "h"(task));
        PIN_KEYBOARD_REGISTER(u32, page, "r3", *reinterpret_cast<u32 *>(pageOffset));
        PIN_KEYBOARD_REGISTER(char *, drawBase, "r7", reinterpret_cast<char *>(task));
        register char * drawPixels asm("r1");
        // Address the row buffer passed to the text renderer.
        asm("add %0, %1, %2" : "=l"(drawPixels) : "l"(rowOffset), "l"(drawBase));
        KEEP_KEYBOARD_REGISTER(drawPixels);
        PIN_KEYBOARD_REGISTER(u32, keyRow, "r0", row);
        PIN_KEYBOARD_REGISTER(u32, keyOffset, "r2", keyRow << 5); keyOffset -= keyRow; KEEP_KEYBOARD_REGISTER(keyOffset);
        PIN_KEYBOARD_REGISTER(u32, pageStride, "r0", 0xba); pageStride *= page; KEEP_KEYBOARD_REGISTER(pageStride);
        keyOffset += pageStride; KEEP_KEYBOARD_REGISTER(keyOffset);
        KEYBOARD_LITERAL(char const *, labels, "r0", rowLabels);
        register char const * text asm("r2");
        // Index the text table by page and row.
        asm("add %0, %0, %1" : "+l"(keyOffset) : "l"(labels));
        text = reinterpret_cast<char const *>(keyOffset); KEEP_KEYBOARD_REGISTER(text);
        KEYBOARD_STACK_ADDRESS(MenuTextTileSize *, drawSize, "r0", 0x18);
        PIN_KEYBOARD_REGISTER(u32, drawWidth, "r3", 30); drawSize->width = drawWidth;
        PIN_KEYBOARD_REGISTER(MenuTextTileSize *, heightAddress, "r7", w.drawRowSize);
        // Store the keyboard row’s tile height.
        asm("strh %1, [%0, #2]" : : "l"(heightAddress), "l"(height) : "memory");
        PIN_KEYBOARD_REGISTER(MenuTextTileSize, drawDimensions, "r0", w.sizes[1]);
        drawPixels += 12; KEEP_KEYBOARD_REGISTER(drawPixels);
        DrawMessageTileString(drawDimensions, drawPixels, 0, 0, text);
        PIN_KEYBOARD_REGISTER(NameEntrySceneTask *, hardware, "r0", task);
        PIN_KEYBOARD_REGISTER(DmaTransferQueue *, returnedQueue, "r0", HardwareContext_GetDmaQueue(hardware));
        // Address the rendered tile data for the VRAM copy.
        asm("add %0, %1" : "+l"(rowOffset) : "h"(task)); rowOffset += 12; KEEP_KEYBOARD_REGISTER(rowOffset);
        PIN_KEYBOARD_REGISTER(u32, tileBytes, "r1", 0xf0); tileBytes <<= 3; KEEP_KEYBOARD_REGISTER(tileBytes);
        PIN_KEYBOARD_REGISTER(u32, tileRow, "r2", row); tileRow *= tileBytes; KEEP_KEYBOARD_REGISTER(tileRow);
        PIN_KEYBOARD_REGISTER(DmaTransferQueue *, queue, "r5", returnedQueue);
        PIN_KEYBOARD_REGISTER(u32, vramBase, "r3", 0xc0); vramBase <<= 19; KEEP_KEYBOARD_REGISTER(vramBase);
        PIN_KEYBOARD_REGISTER(void *, vramDestination, "r2", reinterpret_cast<void *>(tileRow + vramBase));
        KEYBOARD_STACK_ADDRESS(DmaCommand *, command, "r0", 4);
        PIN_KEYBOARD_REGISTER(void *, sourcePixels, "r1", reinterpret_cast<void *>(rowOffset));
        PIN_KEYBOARD_REGISTER(u32, copyBytes, "r3", 0xf0); copyBytes <<= 3; KEEP_KEYBOARD_REGISTER(copyBytes);
        DmaCommand_InitializeCopy(command, sourcePixels, vramDestination, copyBytes);
        ENQUEUE_KEYBOARD_DMA(true, 0, "r9", w.commandAddress, "r2", r4, r6, r7);
        asm volatile(".LKeyboard_rowDone:");
    } while (row <= 6);
    PIN_KEYBOARD_REGISTER(u32, footerWidth, "r4", 30);
    PIN_KEYBOARD_REGISTER(u32, footerHeight, "r5", 2);
    KEYBOARD_STACK_ADDRESS(MenuTextTileSize *, footerSize, "r0", 0x24);
    // Store the footer tile width.
    asm volatile("strh %1, [%0]" : : "l"(footerSize), "l"(footerWidth) : "memory");
    PIN_KEYBOARD_REGISTER(MenuTextTileSize *, footerSizeAddr, "r1", w.fillFooterSize);
    // Store the footer tile height.
    asm volatile("strh %1, [%0, #2]" : : "l"(footerSizeAddr), "l"(footerHeight) : "memory");
    register MenuTextTileSize footerDimensions asm("r0");
    // Reload the packed footer tile size.
    asm("ldr %0, [sp, #36]" : "=l"(footerDimensions) : : "memory");
    PIN_KEYBOARD_REGISTER(void *, footer, "r1", w.footer);
    FillMessageTiles(footerDimensions, footer, 0);
    PIN_KEYBOARD_REGISTER(u32, pageOffset, "r0", 0x8c); pageOffset <<= 7; KEEP_KEYBOARD_REGISTER(pageOffset);
    // Address the keyboard page field for footer selection.
    asm("add %0, %1" : "+l"(pageOffset) : "h"(task));
    PIN_KEYBOARD_REGISTER(int, page, "r2", *reinterpret_cast<int *>(pageOffset));
    if (page == 1) goto page1;
    if (page > 1) goto highPages;
    if (page == 0) goto page0;
    goto afterPages;
highPages:
    if (page == 2) goto page2;
    goto afterPages;
page0:
    {
        KEYBOARD_LITERAL(char const *, footerText, "r1", firstPageLabel);
        KEYBOARD_STACK_ADDRESS(MenuTextTileSize *, size, "r0", 0x28);
        // Store the packed footer width and height for this page.
        asm volatile("strh %1, [%0]\n\tstrh %2, [%0, #2]" : : "l"(size), "l"(footerWidth), "l"(footerHeight) : "memory");
        // Pass page zero’s tile size to the shared footer draw call.
        asm volatile("ldr r0, [sp, #40]\n\tb .LKeyboard_drawFirstPages\n\t.balign 4,0\n.LKeyboard_firstPageLabel: .word gUnk_080E8BFC" : : "l"(footerText) : "r0", "memory");
    }
page1:
    {
        KEYBOARD_LITERAL(char const *, footerText, "r1", secondPageLabelA);
        KEYBOARD_STACK_ADDRESS(MenuTextTileSize *, size, "r0", 0x2c);
        // Store the packed footer width and height for this page.
        asm volatile("strh %1, [%0]\n\tstrh %2, [%0, #2]" : : "l"(size), "l"(footerWidth), "l"(footerHeight) : "memory");
        // Draw the page-zero or page-one footer and skip its literal pool.
        asm volatile("ldr r0, [sp, #44]\n.LKeyboard_drawFirstPages:\n\tstr %0, [sp]\n\tldr r1, [sp, #80]\n\tmov r2, #24\n\tmov r3, #0\n\tbl DrawMessageTileString\n\tb .LKeyboard_afterPages\n\t.balign 4,0\n.LKeyboard_secondPageLabelA: .word gUnk_080E8C14"
            : : "l"(footerText) : "r0", "r2", "r3", "lr", "cc", "memory");
    }
page2:
    {
        KEYBOARD_LITERAL(char const *, footerText, "r1", secondPageLabelB);
        KEYBOARD_STACK_ADDRESS(MenuTextTileSize *, size, "r0", 0x30);
        // Store the packed footer width and height for this page.
        asm volatile("strh %1, [%0]\n\tstrh %2, [%0, #2]" : : "l"(size), "l"(footerWidth), "l"(page) : "memory");
        // Draw the page-two footer.
        asm volatile("ldr r0, [sp, #48]\n\tstr %0, [sp]\n\tldr r1, [sp, #80]\n\tmov r2, #24\n\tmov r3, #0\n\tbl DrawMessageTileString"
            : : "l"(footerText) : "r0", "r2", "r3", "lr", "cc", "memory");
    }
afterPages:
    asm volatile(".LKeyboard_afterPages:");
    PIN_KEYBOARD_REGISTER(DmaTransferQueue *, queue, "r5", HardwareContext_GetDmaQueue(task));
    PIN_KEYBOARD_REGISTER(u32, keyboardBytes, "r3", w.keyboardTilesBytes);
    PIN_KEYBOARD_REGISTER(u32, tileBytes, "r4", 0xf0); tileBytes <<= 3; KEEP_KEYBOARD_REGISTER(tileBytes);
    PIN_KEYBOARD_REGISTER(u32, lastStrip, "r2", keyboardBytes - tileBytes);
    PIN_KEYBOARD_REGISTER(u32, vramBase, "r6", 0xc0); vramBase <<= 19; KEEP_KEYBOARD_REGISTER(vramBase);
    PIN_KEYBOARD_REGISTER(void *, vramDestination, "r2", reinterpret_cast<void *>(lastStrip + vramBase));
    KEYBOARD_STACK_ADDRESS(DmaCommand *, command, "r0", 4);
    PIN_KEYBOARD_REGISTER(void *, pixels, "r1", w.footer);
    PIN_KEYBOARD_REGISTER(u32, copyBytes, "r3", tileBytes);
    DmaCommand_InitializeCopy(command, pixels, vramDestination, copyBytes);
    KEYBOARD_STACK_ADDRESS(DmaCommand const *, commandArgument, "r7", 4);
    PIN_KEYBOARD_HIGH_REGISTER(DmaCommand const *, footerCommand, "r9", commandArgument);
    ENQUEUE_KEYBOARD_DMA(false, 6, "r8", footerCommand, "r6", r2, r3, r4);
    asm volatile(".LKeyboard_footerDone:");
    KEYBOARD_LITERAL(u8 *, dirtyFlag, "r1", endDirtyOffset);
    dirtyFlag += reinterpret_cast<u32>(task); KEEP_KEYBOARD_REGISTER(dirtyFlag);
    *dirtyFlag = 0;
}
asm(".pushsection .text.func_080064E8,\"ax\",%progbits\n"
    ".balign 4,0\n"
    ".LKeyboard_endDirtyOffset: .word 0x4637\n"
    ".popsection");

#undef ENQUEUE_KEYBOARD_DMA
#undef ADVANCE_KEYBOARD_ROW
#undef COPY_KEYBOARD_DMA_COMMAND_AT
#undef COPY_KEYBOARD_DMA_COMMAND
#undef KEYBOARD_LITERAL
#undef KEYBOARD_STACK_ADDRESS_IN_TWO_STEPS
#undef KEYBOARD_STACK_ADDRESS
#undef PIN_KEYBOARD_HIGH_REGISTER
#undef PIN_KEYBOARD_REGISTER
#undef KEEP_KEYBOARD_HIGH_REGISTER
#undef KEEP_KEYBOARD_REGISTER

EC void func_08006ED8(NameEntrySceneTask * self) ALIAS(NameEntryScene_UpdateConfirmationDialog);
EC void func_08005800(NewGameChoiceDialogTask * self) ALIAS(NewGameChoiceDialog_Update);
EC void func_08003EEC(NewGameMenuTask * self) ALIAS(NewGameMenu_UpdateDescription);
EC void func_08006858(NameEntrySceneTask * self) ALIAS(NameEntryScene_SubmitSprites);
EC void func_08003C28(char * self) ALIAS(NewGameMenu_UpdateMessage);
EC NewGameSceneTaskOwner * func_08004B58(NewGameSceneTaskOwner * self) ALIAS(NewGameMenuScene_Initialize);
EC NewGameSceneTaskOwner * func_08004B94(NewGameSceneTaskOwner * self, void * gameData, NewGameSceneTransitionOwner & transitionOwner) ALIAS(NewGameMenuScene_InitializeWithTransition);
EC NewGameSceneTaskOwner * func_0800598C(NewGameSceneTaskOwner * self, void * farmerName, void * packedBirthday, u32 farmNameAddress, u32 dogNameAddress) ALIAS(NewGameChoiceDialogScene_Initialize);
EC bool func_08006C60(NameEntrySceneTask * self) ALIAS(NameEntryScene_PrepareConfirmedName);
EC void * func_08004C48(void ** self) ALIAS(NewGameSetupScene_Initialize);
EC void func_080059D0(NewGameSceneTaskOwner * self, int destructorFlags) ALIAS(NewGameChoiceDialogScene_Destroy);
EC NewGameSceneTaskOwner * func_08007078(NewGameSceneTaskOwner * self, void * promptText, u32 initialNameAddress) ALIAS(NameEntryScene_Initialize);
EC void func_080070A4(NewGameSceneTaskOwner * self, int destructorFlags) ALIAS(NameEntryScene_Destroy);
EC void func_08005254(void * self) ALIAS(NewGameChoiceDialog_BlankDisplay);
EC void func_08005260(NewGameChoiceDialogTask * self) ALIAS(NewGameChoiceDialog_Reset);
EC u8 func_08005A3C(NewGameChoiceDialogScene * self) ALIAS(NewGameChoiceDialogScene_GetResult);
EC void func_08006334(NameEntrySceneTask * self) ALIAS(NameEntryScene_Reset);
EC void func_08006C28(NameEntrySceneTask * self, u8 characterIndex) ALIAS(NameEntryScene_DeleteCharacter);
EC char * func_08007110(NameEntryScene * self) ALIAS(NameEntryScene_GetName);

struct MenuOamReservation { u8 sprites, affines; };
struct MenuResourceHandle { void * owner; u32 handle; };
EC void InitializeMenuHardware(void *, MenuOamReservation const *) asm("HardwareContext_InitializeWithOamReservation");
EC void InitializeMenuResources(MenuResourceHandle *) asm("ResourceHandles_Initialize");
EC u32 AllocateMenuResource(MenuResourceHandle *) asm("ResourceHandle_Allocate");
EC u32 GetMenuResourceIndex(MenuResourceHandle *, u32) asm("ResourceHandle_GetIndex");
EC void InitMenuAnimation(void *, void const *) asm("InitSpriteAnimationData");
EC void InitMenuAnimator(void *, void const *, u32, int) asm("InitSpriteAnimator");
EC void ReadMenuSpriteFrame(void *, void const *, u32) asm("GetSpriteAnimationDataFrame");
EC void ResetMenuSaveFlags(void *) asm("SaveProgress_ResetPrimaryFlags");
EC void SramProxy_Initialize(void *);
EC u32 SaveHeader_GetUsedSlots(void *);
EC int SaveHeader_GetSelectedSlot(void *);
EC void PositionMenuOption(void *, u32, u32, u32) asm("NewGameMenu_PositionOptionSprite");

#define KEEP_MENU_REGISTER(v) asm("" : "+l"(v))
#define KEEP_MENU_HIGH_REGISTER(v) asm("" : "+h"(v))
#define PIN_MENU_REGISTER(T, v, reg, expr) register T v asm(reg) = expr; KEEP_MENU_REGISTER(v)
#define PIN_MENU_HIGH_REGISTER(T, v, reg, expr) register T v asm(reg) = expr; KEEP_MENU_HIGH_REGISTER(v)
#define MENU_TASK_FIELD_ADDRESS(T, v, reg, off) PIN_MENU_REGISTER(T *, v, reg, reinterpret_cast<T *>(task + off))
// Address the ABI scratch slots directly from the stack pointer.
#define MENU_STACK_ADDRESS(T, v, reg, off) register T * v asm(reg); asm volatile("add %0, sp, %1" : "=l"(v) : "I"(off))
#define MENU_STACK_ADDRESS_IN_TWO_STEPS(T, v, reg, off) register T * v asm(reg); asm volatile("mov %0, sp\n\tadd %0, %1" : "=l"(v) : "I"(off))
#define MENU_TASK_FIELD(T, offset) (*reinterpret_cast<T *>(task + (offset)))
// Load constants from the menu initializer’s in-function literal pools.
#define MENU_LITERAL(T, v, reg, label) register T v asm(reg); asm volatile("ldr %0, .LMenuCreate_" #label : "=l"(v))
#define POSITION_MENU_OPTION(index) \
    do { \
        PIN_MENU_REGISTER(u32, shape, "r2", MENU_TASK_FIELD(u32, 0x5c)); \
        PIN_MENU_REGISTER(u32, tile, "r3", MENU_TASK_FIELD(u32, 0x60)); \
        PositionMenuOption(task, index, shape, tile); \
    } while (0)
#define APPLY_MENU_OPTIONS(flags, controlsRegister, oneSetup) \
    do { \
        /* Extract the control-style option from the save flags. */ \
        register u32 enabled asm("r1"); \
        asm volatile("mov r1, #0\n\tldr r0, [%1]\n\tlsl r0, r0, #31\n\tcmp r0, #0\n\tbeq 1f\n\tmov r1, #1\n1:" : "=l"(enabled) : "l"(flags) : "r0", "cc", "memory"); \
        KEEP_MENU_REGISTER(enabled); \
        PIN_MENU_REGISTER(u8 *, controlsOut, controlsRegister, work.controls); *controlsOut = enabled; \
        POSITION_MENU_OPTION(2); \
        PIN_MENU_REGISTER(u32, clock, "r0", *reinterpret_cast<u8 *>(flags)); clock >>= 1; KEEP_MENU_REGISTER(clock); \
        oneSetup; \
        clock ^= one; KEEP_MENU_REGISTER(clock); clock &= one; KEEP_MENU_REGISTER(clock); \
        PIN_MENU_REGISTER(u8 *, clockOut, "r1", work.clock); *clockOut = clock; \
        POSITION_MENU_OPTION(3); \
        PIN_MENU_REGISTER(u32, portraits, "r0", *reinterpret_cast<u8 *>(flags)); portraits >>= 2; KEEP_MENU_REGISTER(portraits); \
        portraits ^= one; KEEP_MENU_REGISTER(portraits); portraits &= one; KEEP_MENU_REGISTER(portraits); \
        PIN_MENU_REGISTER(u8 *, portraitOut, "r2", work.portrait); *portraitOut = portraits; \
        POSITION_MENU_OPTION(4); \
        PIN_MENU_REGISTER(u32, names, "r0", *reinterpret_cast<u8 *>(flags)); names >>= 3; KEEP_MENU_REGISTER(names); \
        names ^= one; KEEP_MENU_REGISTER(names); names &= one; KEEP_MENU_REGISTER(names); \
        PIN_MENU_REGISTER(u8 *, nameOut, "r3", work.speakerName); *nameOut = names; \
        POSITION_MENU_OPTION(5); \
    } while (0)

EC SECTION(".text.func_080041DC") NewGameRenderTask * NewGameMenu_CreateTask(void * storage, void * gameData, void * owner)
{
    struct {
        u32 windowArgs[3];
        NameEntryTilePool tiles;
        NameEntryResourcePool resources;
        void * frame[8];
        u8 * volatile loaded;
        u32 reservationStorage;
        u32 volatile error;
        AUnk_0800080C ** volatile owner;
        MenuResourceHandle * volatile resourcesHandle;
        u8 * volatile priority;
        u16 * volatile tileIndex;
        u8 * volatile paletteIndex;
        u8 * volatile diary;
        u8 * volatile selectedSlot;
        u8 * volatile controls;
        u8 * volatile clock;
        u8 * volatile portrait;
        u8 * volatile speakerName;
        void ** volatile frameAddress;
    } work;
    PIN_MENU_REGISTER(u8 *, task, "r7", static_cast<u8 *>(storage));
    PIN_MENU_REGISTER(void *, runningGame, "r4", gameData);
    work.owner = static_cast<AUnk_0800080C **>(owner);
    MENU_STACK_ADDRESS(MenuOamReservation, reservation, "r1", 0x38);
    PIN_MENU_REGISTER(u32, sprites, "r0", 7);
    PIN_MENU_REGISTER(u32, zero, "r5", 0);
    reservation->sprites = sprites;
    reservation->affines = zero;
    InitializeMenuHardware(task, reservation);
    MENU_LITERAL(char *, vtable, "r0", vtable);
    MENU_TASK_FIELD(char *, 4) = vtable;
    MENU_TASK_FIELD(void *, 8) = runningGame;
    PIN_MENU_REGISTER(AUnk_0800080C **, transfer, "r1", work.owner);
    PIN_MENU_REGISTER(AUnk_0800080C *, next, "r0", *transfer);
    *transfer = reinterpret_cast<AUnk_0800080C *>(zero);
    MENU_TASK_FIELD(AUnk_0800080C *, 12) = next;
    MENU_STACK_ADDRESS(NameEntryTilePool, tiles, "r0", 0xc);
    TilePool_Initialize(tiles);
    MENU_STACK_ADDRESS(NameEntryResourcePool, resources, "r4", 0x10);
    ResourcePool_Initialize(resources);
    MENU_TASK_FIELD_ADDRESS(void, dialogSlot, "r0", 0x10);
    // Pass the extra window-construction arguments in their outgoing stack slots.
    asm volatile("str %0, [sp]\n\tadd r2, sp, #12\n\tstr r2, [sp, #4]\n\tstr %1, [sp, #8]\n\tmov r1, #0\n\tmov r2, #31\n\tmov r3, #15\n\tbl CreateMessageWindow"
        : "+l"(zero), "+l"(resources), "+l"(dialogSlot) : : "r1", "r2", "r3", "lr", "cc", "memory");
    ResourcePool_Destroy(resources, 2);
    MENU_STACK_ADDRESS(NameEntryTilePool, tileRelease, "r0", 0xc);
    TilePool_Destroy(tileRelease, 2);
    MENU_TASK_FIELD_ADDRESS(u32, textSound, "r0", 0x14);
    AudioPlayer_Initialize(textSound, 1);
    MENU_TASK_FIELD_ADDRESS(u32, inputSound, "r0", 0x18);
    AudioPlayer_Initialize(inputSound, 2);
    MENU_TASK_FIELD_ADDRESS(void, animation, "r6", 0x1c);
    MENU_LITERAL(char const *, animationAsset, "r1", animation);
    InitMenuAnimation(animation, animationAsset);
    MENU_TASK_FIELD_ADDRESS(NameEntryTileHandle, spriteTiles, "r4", 0x4c);
    TileHeapOwner_Initialize(spriteTiles);
    spriteTiles->handle = TileHandle_Allocate(spriteTiles, 2);
    PIN_MENU_REGISTER(MenuResourceHandle *, palettes, "r4", (reinterpret_cast<MenuResourceHandle *>(reinterpret_cast<u8 *>(spriteTiles) + 8)));
    InitializeMenuResources(palettes);
    palettes->handle = AllocateMenuResource(palettes);
    PIN_MENU_REGISTER(u32, emptyShape, "r0", 0);
    PIN_MENU_REGISTER(u32, emptyTile, "r1", 0);
    MENU_TASK_FIELD(u32, 0x5c) = emptyShape;
    MENU_TASK_FIELD(u32, 0x60) = emptyTile;
    MENU_TASK_FIELD_ADDRESS(void, animator, "r0", 0x64);
    PIN_MENU_REGISTER(u32, rate, "r3", 0x80); rate <<= 1; KEEP_MENU_REGISTER(rate);
    InitMenuAnimator(animator, animation, 0, rate);
    MENU_TASK_FIELD_ADDRESS(u8, option, "r0", 0x80);
    *reinterpret_cast<u32 volatile *>(option) = zero;
    option += 12; KEEP_MENU_REGISTER(option);
    // Clear the frame counter and advance to the SRAM storage fields.
    asm("str %1, [%0]\n\tadd %0, #4" : "+l"(option) : "l"(zero) : "memory");
    SramProxy_Initialize(option);
    MENU_TASK_FIELD_ADDRESS(char, summary, "r0", 0x98);
    PIN_MENU_REGISTER(int, summariesRemaining, "r1", 1);
    MENU_STACK_ADDRESS_IN_TWO_STEPS(void *, frameAddress, "r3", 0x14); work.frameAddress = frameAddress;
    PIN_MENU_REGISTER(u32, empty, "r3", 0);
    PIN_MENU_REGISTER(int, lastSummary, "r2", 1); lastSummary = -lastSummary; KEEP_MENU_REGISTER(lastSummary);
    do { *summary = empty; summary += 128; KEEP_MENU_REGISTER(summary); --summariesRemaining; KEEP_MENU_REGISTER(summariesRemaining); } while (summariesRemaining != lastSummary);
    PIN_MENU_REGISTER(u32, flagOffset, "r0", 0xcc); flagOffset <<= 1; KEEP_MENU_REGISTER(flagOffset);
    PIN_MENU_REGISTER(u32 *, saveFlags, "r4", reinterpret_cast<u32 *>(task + flagOffset));
    PIN_MENU_REGISTER(int, flagsRemaining, "r5", 1);
    PIN_MENU_REGISTER(u32, animationOffset, "r1", 0x1c);
    PIN_MENU_REGISTER(void *, resourceAnimation, "r1", reinterpret_cast<void *>(animationOffset + reinterpret_cast<u32>(task)));
    PIN_MENU_HIGH_REGISTER(void *, spriteAnimation, "r10", resourceAnimation);
    PIN_MENU_REGISTER(u32, tileOffset, "r2", 0x4c);
    PIN_MENU_REGISTER(NameEntryTileHandle *, tileBase, "r2", reinterpret_cast<NameEntryTileHandle *>(tileOffset + reinterpret_cast<u32>(task)));
    PIN_MENU_HIGH_REGISTER(NameEntryTileHandle *, tileHandle, "r8", tileBase);
    MENU_TASK_FIELD_ADDRESS(MenuResourceHandle, resourceHandle, "r3", 0x54);
    work.resourcesHandle = resourceHandle;
    PIN_MENU_REGISTER(u32, headerOffset, "r0", 0x90);
    PIN_MENU_REGISTER(void *, headerAddress, "r0", reinterpret_cast<void *>(headerOffset + reinterpret_cast<u32>(task)));
    PIN_MENU_HIGH_REGISTER(void *, header, "r9", headerAddress);
    MENU_TASK_FIELD_ADDRESS(u16, tileIndex, "r1", 0x60); work.tileIndex = tileIndex;
    MENU_TASK_FIELD_ADDRESS(u8, paletteIndex, "r2", 0x61); work.paletteIndex = paletteIndex;
    PIN_MENU_REGISTER(u8 *, priority, "r3", reinterpret_cast<u8 *>(resourceHandle) + 9); work.priority = priority;
    MENU_TASK_FIELD_ADDRESS(u8, diary, "r0", 0x84); work.diary = diary;
    PIN_MENU_REGISTER(u8 *, selectedSlot, "r1", reinterpret_cast<u8 *>(tileIndex) + 0x25); work.selectedSlot = selectedSlot;
    paletteIndex += 0x25; KEEP_MENU_REGISTER(paletteIndex); work.controls = paletteIndex;
    priority += 0x2a; KEEP_MENU_REGISTER(priority); work.clock = priority;
    diary += 4; KEEP_MENU_REGISTER(diary); work.portrait = diary;
    selectedSlot += 4; KEEP_MENU_REGISTER(selectedSlot); work.speakerName = selectedSlot;
    PIN_MENU_REGISTER(int, flagsDone, "r6", 1); flagsDone = -flagsDone; KEEP_MENU_REGISTER(flagsDone);
    do { ResetMenuSaveFlags(saveFlags); ++saveFlags; KEEP_MENU_REGISTER(saveFlags); --flagsRemaining; KEEP_MENU_REGISTER(flagsRemaining); } while (flagsRemaining != flagsDone);
    ReadMenuSpriteFrame(work.frameAddress, spriteAnimation, 0);
    // Load the first animation frame’s OAM attribute pointer.
    register void * objects asm("r0");
    asm("ldr %0, [sp, #20]" : "=l"(objects) : : "memory");
    PIN_MENU_REGISTER(u32, frameTile, "r1", reinterpret_cast<u32 *>(objects)[1]);
    PIN_MENU_REGISTER(u32, frameShape, "r0", reinterpret_cast<u32 *>(objects)[0]);
    MENU_TASK_FIELD(u32, 0x5c) = frameShape;
    MENU_TASK_FIELD(u32, 0x60) = frameTile;
    PIN_MENU_REGISTER(NameEntryTileHandle *, tileWithId, "r2", tileHandle);
    PIN_MENU_REGISTER(u32, tile, "r0", TileHandle_GetTileIndex(tileHandle, tileWithId->handle));
    MENU_LITERAL(u32, tileMask, "r3", tileMask);
    PIN_MENU_REGISTER(u32, tileBits, "r1", tileMask); tile &= tileBits; KEEP_MENU_REGISTER(tile);
    PIN_MENU_REGISTER(u16 *, tileAddress, "r1", work.tileIndex);
    PIN_MENU_REGISTER(u32, oldTile, "r2", *tileAddress);
    MENU_LITERAL(u32, oldTileMask, "r1", oldTileMask); oldTileMask &= oldTile; KEEP_MENU_REGISTER(oldTileMask);
    oldTileMask |= tile; KEEP_MENU_REGISTER(oldTileMask);
    PIN_MENU_REGISTER(u16 *, tileOutput, "r2", work.tileIndex); *tileOutput = oldTileMask;
    PIN_MENU_REGISTER(MenuResourceHandle *, paletteOwner, "r3", work.resourcesHandle);
    PIN_MENU_REGISTER(u32, palette, "r0", GetMenuResourceIndex(paletteOwner, paletteOwner->handle));
    palette <<= 4; KEEP_MENU_REGISTER(palette);
    PIN_MENU_REGISTER(u8 *, paletteAddress, "r1", work.paletteIndex);
    PIN_MENU_REGISTER(u32, oldPalette, "r2", *paletteAddress);
    PIN_MENU_REGISTER(u32, paletteMask, "r1", 15); paletteMask &= oldPalette; KEEP_MENU_REGISTER(paletteMask);
    paletteMask |= palette; KEEP_MENU_REGISTER(paletteMask);
    PIN_MENU_REGISTER(u8 *, paletteOutput, "r2", work.paletteIndex); *paletteOutput = paletteMask;
    PIN_MENU_REGISTER(u8 *, priorityOutput, "r3", work.priority);
    PIN_MENU_REGISTER(u32, oldPriority, "r0", *priorityOutput);
    PIN_MENU_REGISTER(u32, priorityFlag, "r1", 0x10); oldPriority |= priorityFlag; KEEP_MENU_REGISTER(oldPriority); *priorityOutput = oldPriority;
    PIN_MENU_REGISTER(u32, initialShape, "r0", MENU_TASK_FIELD(u32, 0x5c));
    PIN_MENU_REGISTER(u32, initialTile, "r1", MENU_TASK_FIELD(u32, 0x60));
    MENU_TASK_FIELD(u32, 0x78) = initialShape;
    MENU_TASK_FIELD(u32, 0x7c) = initialTile;
    PIN_MENU_REGISTER(u32, slot, "r4", 0);
    do {
        PIN_MENU_REGISTER(u32, used, "r0", SaveHeader_GetUsedSlots(header));
        PIN_MENU_REGISTER(u32, occupied, "r1", 1); occupied <<= slot; KEEP_MENU_REGISTER(occupied); occupied &= used; KEEP_MENU_REGISTER(occupied);
        PIN_MENU_REGISTER(int, isUsed, "r0", -occupied); isUsed |= occupied; KEEP_MENU_REGISTER(isUsed);
        PIN_MENU_REGISTER(u32, followingSlot, "r1", slot + 1);
        PIN_MENU_HIGH_REGISTER(u32, nextSlot, "r10", followingSlot);
        if (isUsed < 0) {
            PIN_MENU_HIGH_REGISTER(u32, sramOffset, "r8", SaveSlot_GetSramOffset(header, slot));
            PIN_MENU_REGISTER(u32, noError, "r0", 0); work.error = noError;
            PIN_MENU_REGISTER(int, retries, "r5", 3);
            MENU_STACK_ADDRESS(u32, errorAddress, "r6", 0x3c);
            do {
                MENU_LITERAL(size_t, saveSize, "r0", saveSize);
                u8 * save = static_cast<u8 *>(__builtin_new(saveSize));
                PIN_MENU_REGISTER(u8 *, loaded, "r2", SaveData_LoadFromStorage(save, header, sramOffset, *errorAddress));
                work.loaded = loaded;
                // On load failure, branch past the inline constants to the retry path.
                asm volatile(".macro bne target\n\t.syntax unified\n\tbne.n .LMenuCreate_retry\n\t.syntax divided\n\t.purgem bne\n\t.endm");
                if (work.error == 0) {
                    PIN_MENU_REGISTER(u32, textOffset, "r1", slot << 7); textOffset += 0x98; KEEP_MENU_REGISTER(textOffset);
                    // Add the selected slot’s summary offset to the task address.
                    register char * text asm("r1");
                    asm("add %0, %1, %2" : "=l"(text) : "l"(task), "l"(textOffset));
                    NewGameMenu_FormatSaveSummary(task, text, loaded);
                    PIN_MENU_REGISTER(u8 *, saved, "r2", work.loaded);
                    PIN_MENU_REGISTER(u32, slotOffset, "r0", slot << 2); slotOffset += reinterpret_cast<u32>(task); KEEP_MENU_REGISTER(slotOffset);
                    PIN_MENU_REGISTER(u32, flagsOffset, "r3", 0xcc); flagsOffset <<= 1; KEEP_MENU_REGISTER(flagsOffset); slotOffset += flagsOffset; KEEP_MENU_REGISTER(slotOffset);
                    MENU_LITERAL(u32, progressOffset, "r3", progressOffset);
                    PIN_MENU_REGISTER(u32 *, flags, "r1", reinterpret_cast<u32 *>(saved + progressOffset));
                    *reinterpret_cast<u32 *>(slotOffset) = *flags;
                    // Destroy the loaded game state if it is present.
                    asm volatile("cmp r2, #0\n\tbeq 1f\n\tadd r0, r2, #0\n\tmov r1, #3\n\tbl GameState_Destroy\n1:" : "+l"(saved) : : "r0", "r1", "r3", "lr", "cc", "memory");
                    break;
                }
                // Place the sprite setup literals before the retry path.
                asm volatile(".balign 4,0\n"
                    ".LMenuCreate_vtable: .word vtable_unk_080E5A5C\n"
                    ".LMenuCreate_animation: .word gUnk_08728208\n"
                    ".LMenuCreate_tileMask: .word 0x3ff\n"
                    ".LMenuCreate_oldTileMask: .word 0xfffffc00\n"
                    ".LMenuCreate_retry:");
                PIN_MENU_REGISTER(u8 *, failedSave, "r0", nullptr); work.loaded = failedSave;
                __builtin_delete(loaded);
                PIN_MENU_REGISTER(u8 *, leftover, "r0", work.loaded);
                // Release any game state still owned after a failed load.
                asm volatile("cmp r0, #0\n\tbeq 1f\n\tmov r1, #3\n\tbl GameState_Destroy\n1:" : "+l"(leftover) : : "r1", "r2", "r3", "lr", "cc", "memory");
                --retries; KEEP_MENU_REGISTER(retries);
            } while (retries != -1);
        }
        slot = nextSlot; KEEP_MENU_REGISTER(slot);
    } while (slot <= 1);
    PIN_MENU_REGISTER(int, selected, "r2", SaveHeader_GetSelectedSlot(header));
    if (MENU_TASK_FIELD(void *, 8)) {
        PIN_MENU_REGISTER(u32, diaryOff, "r0", 0);
        PIN_MENU_REGISTER(u8 *, diaryOut, "r1", work.diary); *diaryOut = diaryOff;
        PIN_MENU_REGISTER(u32, notZero, "r0", -selected); notZero |= selected; KEEP_MENU_REGISTER(notZero); notZero >>= 31; KEEP_MENU_REGISTER(notZero);
        PIN_MENU_REGISTER(u8 *, selectedSlotOut, "r2", work.selectedSlot); *selectedSlotOut = notZero;
        PIN_MENU_REGISTER(u8 *, currentGame, "r0", MENU_TASK_FIELD(u8 *, 8));
        MENU_LITERAL(u32, progressOffset, "r3", progressOffset);
        PIN_MENU_REGISTER(u32 *, progressFlags, "r5", reinterpret_cast<u32 *>(currentGame + progressOffset));
        APPLY_MENU_OPTIONS(progressFlags, "r0", PIN_MENU_REGISTER(u32, one, "r4", 1));
        // Skip the save-slot initialization and its preceding literal pool.
        asm volatile("b .LMenuCreate_optionsDone\n\t.balign 4,0\n"
            ".LMenuCreate_saveSize: .word 0x34f4\n"
            ".LMenuCreate_progressOffset: .word 0x2210");
    }
    {
        // Address the menu selection field before setting save-slot mode.
        register u32 * selection asm("r0");
        asm volatile("add %0, %1, #0\n\tadd %0, #128" : "=l"(selection) : "l"(task));
        PIN_MENU_REGISTER(u32, saveMode, "r1", 1); *selection = saveMode;
        PIN_MENU_REGISTER(u32, one, "r5", 1);
        PIN_MENU_REGISTER(u8 *, diaryOut, "r0", work.diary); *diaryOut = saveMode;
        PIN_MENU_REGISTER(u32, notZero, "r0", -selected); notZero |= selected; KEEP_MENU_REGISTER(notZero); notZero >>= 31; KEEP_MENU_REGISTER(notZero);
        PIN_MENU_REGISTER(u8 *, selectedSlotOut, "r1", work.selectedSlot);
        *selectedSlotOut = notZero;
        PIN_MENU_REGISTER(u32, flagIndex, "r0", *reinterpret_cast<u8 volatile *>(selectedSlotOut)); flagIndex <<= 2; KEEP_MENU_REGISTER(flagIndex);
        PIN_MENU_REGISTER(u32, flagsAddress, "r4", flagIndex + reinterpret_cast<u32>(task));
        PIN_MENU_REGISTER(u32, flagsOffset, "r2", 0xcc); flagsOffset <<= 1; KEEP_MENU_REGISTER(flagsOffset);
        flagsAddress += flagsOffset; KEEP_MENU_REGISTER(flagsAddress);
        u32 * progressFlags = reinterpret_cast<u32 *>(flagsAddress);
        APPLY_MENU_OPTIONS(progressFlags, "r3", KEEP_MENU_REGISTER(one));
    }
    asm volatile(".LMenuCreate_optionsDone:");
    AUnk_0800080C ** pending = work.owner;
    delete *pending;
    u8 * result;
    // Keep the task pointer in r7 through the final call.
    register u32 s0 asm("r0"), s1 asm("r1"), s2 asm("r2"), s3 asm("r3"), s4 asm("r4"), s5 asm("r5"), s6 asm("r6");
    asm("" : "=l"(s0), "=l"(s1), "=l"(s2), "=l"(s3), "=l"(s4), "=l"(s5), "=l"(s6));
    asm volatile("" : "=&l"(result) : "0"(task), "l"(s0), "l"(s1), "l"(s2), "l"(s3), "l"(s4), "l"(s5), "l"(s6));
    return reinterpret_cast<NewGameRenderTask *>(result);
}

asm(".pushsection .text.func_080041DC,\"ax\",%progbits\n.balign 4,0\n.popsection");

#undef KEEP_MENU_REGISTER
#undef KEEP_MENU_HIGH_REGISTER
#undef PIN_MENU_REGISTER
#undef PIN_MENU_HIGH_REGISTER
#undef MENU_TASK_FIELD_ADDRESS
#undef MENU_STACK_ADDRESS
#undef MENU_STACK_ADDRESS_IN_TWO_STEPS
#undef MENU_TASK_FIELD
#undef MENU_LITERAL
#undef POSITION_MENU_OPTION
#undef APPLY_MENU_OPTIONS
