#include "new_game.hh"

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
EC NewGameRenderTask * NewGameMenu_CreateTask(void * storage, void * gameData, void * transitionOwner) __asm__("func_080041DC");
EC NewGameRenderTask * NewGameChoiceDialog_CreateTask(void * storage, void * farmerName, void * packedBirthday, u32 farmNameAddress, u32 dogNameAddress) __asm__("func_08004EFC");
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
EC void NameEntryScene_MoveCursor(NameEntrySceneTask * self) __asm__("func_080069F4");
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
    self->task = NewGameChoiceDialog_CreateTask(__builtin_new(0x1A78), farmerName, packedBirthday, farmNameAddress, dogNameAddress);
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
EC void RunNewGameChoiceDialogTask(AUnk_0800080C ** result, NewGameChoiceDialogTask * task) asm("func_080050F8");
EC void RunNameEntryTask(AUnk_0800080C ** result, NameEntrySceneTask * task) asm("func_08005B68");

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
DEFINE_NEW_GAME_SCENE_RUN(NameEntryScene_Run, ".text.func_080070D4", NameEntryScene, RunNameEntryTask)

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
    u32 slots[4];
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
