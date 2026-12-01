#include "g5_inventory.hh"
#include "held_item.hh"
#include "dog.hh"
#include "coop.hh"
#include "unknown_inlines.hh"
#include <string.h>
EC Food func_0800F20C(HeldItem const *);
EC Article func_0800F258(HeldItem const *);
EC int func_0800F344(HeldItem const *);
EC bool func_0800F388(HeldItem const *);
EC u32 ItemCollection_GetByteCount(void const *);
EC void FormatMessageInteger(i32,char *,u32);
EC char const gUnk_08117A0C[],gUnk_08117A14[],gUnk_08117A1C[],gUnk_08117A28[],gUnk_08117A30[],gUnk_08117A38[],gUnk_08117A44[],gUnk_08117A50[],gUnk_08117A5C[],gUnk_08117A78[],gUnk_08117A84[];
EC char const * const gUnk_08117AA4;
static inline void CopyDescription(char *destination,char const *source)
{
    u32 length=min_inl<u32>(strlen(source),99);
    memcpy(destination,source,length);
    register char *end asm("r1")=destination+length;
    asm ("" : "+l"(end));
    register u32 zero asm("r0")=0;
    asm ("" : "+l"(zero));
    *end=zero;
}
static inline u32 CopyWrappedDescription(char *destination,char const *source)
{
    u32 length=min_inl<u32>(strlen(source),99);
    memcpy(destination,source,length);
    register char *end asm("r0")=destination+length;
    asm ("" : "+l"(end));
    register u32 zero asm("r1")=0;
    asm ("" : "+l"(zero));
    register u32 saved_zero asm("r9")=zero;
    asm ("" : "+r"(saved_zero));
    *end=zero;
    return saved_zero;
}
static inline void AppendDescription(char *destination,char const *input)
{
    register char const *source asm("r8")=input;
    asm ("" : "+r"(source));
    u32 length=strlen(destination);
    char *end=destination+length;
    register u32 limit asm("r1")=99;
    asm ("" : "+l"(limit));
    register u32 remaining asm("r5")=limit-length;
    asm ("" : "+l"(remaining));
    if(remaining)
    {
        register u32 copied asm("r4")=strlen(source);
        asm ("" : "+l"(copied));
        if(copied>remaining)copied=remaining;
        register char *copy_end asm("r0")=end;
        asm ("" : "+l"(copy_end));
        memcpy(copy_end,source,copied);
        register char *tail asm("r1")=end+copied;
        asm ("" : "+l"(tail));
        register u32 last asm("r0")=0;
        asm ("" : "+l"(last));
        *tail=last;
    }
}
static inline void AppendNameDescription(char *destination,char const *input)
{
    register char const *source asm("r8")=input;
    asm ("" : "+r"(source));
    register char const *length_source asm("r4")=source;
    asm ("" : "+l"(length_source));
    u32 length=strlen(destination);
    char *end=destination+length;
    register u32 limit asm("r1")=99;
    asm ("" : "+l"(limit));
    register u32 remaining asm("r5")=limit-length;
    asm ("" : "+l"(remaining));
    if(remaining)
    {
        register u32 copied asm("r4")=strlen(length_source);
        asm ("" : "+l"(copied));
        if(copied>remaining)copied=remaining;
        register char *copy_end asm("r0")=end;
        asm ("" : "+l"(copy_end));
        memcpy(copy_end,source,copied);
        register char *tail asm("r1")=end+copied;
        asm ("" : "+l"(tail));
        register u32 last asm("r0")=0;
        asm ("" : "+l"(last));
        *tail=last;
    }
}
static inline void AppendWrappedDescription(char *destination,char const *input,u32 terminator)
{
    register char const *source asm("r8")=input;
    asm ("" : "+r"(source));
    register u32 zero asm("r9")=terminator;
    asm ("" : "+r"(zero));
    u32 length=strlen(destination);
    char *end=destination+length;
    register u32 limit asm("r1")=99;
    asm ("" : "+l"(limit));
    register u32 remaining asm("r5")=limit-length;
    asm ("" : "+l"(remaining));
    if(remaining)
    {
        register u32 copied asm("r4")=strlen(source);
        asm ("" : "+l"(copied));
        if(copied>remaining)copied=remaining;
        register char *copy_end asm("r0")=end;
        asm ("" : "+l"(copy_end));
        memcpy(copy_end,source,copied);
        register char *tail asm("r0")=end+copied;
        asm ("" : "+l"(tail));
        register u32 last asm("r1")=zero;
        asm ("" : "+l"(last));
        *tail=last;
    }
}
static inline void AppendUnhappyDescription(char *destination,char const *input,u32 terminator)
{
    register char const *source asm("r8")=input;
    asm ("" : "+r"(source));
    register u32 zero asm("r10")=terminator;
    asm ("" : "+r"(zero));
    u32 length=strlen(destination);
    char *end=destination+length;
    register u32 limit asm("r1")=99;
    asm ("" : "+l"(limit));
    register u32 remaining asm("r5")=limit-length;
    asm ("" : "+l"(remaining));
    if(remaining)
    {
        register u32 copied asm("r4")=strlen(source);
        asm ("" : "+l"(copied));
        if(copied>remaining)copied=remaining;
        register char *copy_end asm("r0")=end;
        asm ("" : "+l"(copy_end));
        memcpy(copy_end,source,copied);
        register char *tail asm("r0")=end+copied;
        asm ("" : "+l"(tail));
        register u32 last asm("r1")=zero;
        asm ("" : "+l"(last));
        *tail=last;
    }
}
static inline void AppendHealthyDescription(char *destination,char const *input,u32 terminator)
{
    register char const *source asm("r9")=input;
    asm ("" : "+r"(source));
    register u32 zero asm("r8")=terminator;
    asm ("" : "+r"(zero));
    u32 length=strlen(destination);
    char *end=destination+length;
    register u32 limit asm("r1")=99;
    asm ("" : "+l"(limit));
    register u32 remaining asm("r5")=limit-length;
    asm ("" : "+l"(remaining));
    if(remaining)
    {
        register u32 copied asm("r4")=strlen(source);
        asm ("" : "+l"(copied));
        if(copied>remaining)copied=remaining;
        register char *copy_end asm("r0")=end;
        asm ("" : "+l"(copy_end));
        memcpy(copy_end,source,copied);
        register char *tail asm("r0")=end+copied;
        asm ("" : "+l"(tail));
        register u32 last asm("r1")=zero;
        asm ("" : "+l"(last));
        *tail=last;
    }
}
static inline void AppendNumberDescription(char *destination,char const *source)
{
    u32 length=strlen(destination);
    register char *end asm("r8")=destination+length;
    asm ("" : "+r"(end));
    register u32 limit asm("r1")=99;
    asm ("" : "+l"(limit));
    register u32 remaining asm("r5")=limit-length;
    asm ("" : "+l"(remaining));
    if(remaining)
    {
        register u32 copied asm("r4")=strlen(source);
        asm ("" : "+l"(copied));
        if(copied>remaining)copied=remaining;
        register char *copy_end asm("r0")=end;
        asm ("" : "+l"(copy_end));
        memcpy(copy_end,source,copied);
        register char *end_low asm("r0")=end;
        asm ("" : "+l"(end_low));
        register char *tail asm("r1")=end_low+copied;
        asm ("" : "+l"(tail));
        register u32 zero asm("r0")=0;
        asm ("" : "+l"(zero));
        *tail=zero;
    }
}
EC SECTION(".text.g5_080CF67C") char const *InventoryMenu_GetHeldItemDescription(u8 *menu,char *description,HeldItem const *item) // 0x080CF67C
{
    {
        register char *pinned asm("r6")=description;
        asm ("" : "+l"(pinned));
        asm ("" : "=l"(description):"0"(pinned));
    }
    char const *result=0;
    register char const *wrapped_name asm("r0");
    char *shared_end;
    register char const *shared_source asm("r8");
    register u32 shared_remaining asm("r5");
    register char const *shared_measure asm("r0");
    u32 shared_length;
    description[0]=0;
    switch(func_0800F204(item))
    {
        case HeldItem::KIND_FOOD:   if(func_0800F388(item))
        {
            wrapped_name=func_0800F20C(item).GetName();
            goto wrapped;
        }
        else result=func_0800F20C(item).GetDesc();
        break;
        case HeldItem::KIND_ARTICLE:   if(func_0800F388(item))
        {
            wrapped_name=func_0800F258(item).GetName();
            wrapped:    asm ("" : "+l"(wrapped_name));
            u32 wrapped_zero=CopyWrappedDescription(description,wrapped_name);
            AppendWrappedDescription(description,gUnk_08117AA4,wrapped_zero);
            result=description;
        }
        else result=func_0800F258(item).GetDesc();
        break;
        case HeldItem::KIND_2:   CopyDescription(description,((Dog *)(*(u8 **)(menu+8)+0x1c70))->GetGrowthStage()==Dog::STAGE_1?(
        {
            register char const *prefix asm("r5")=gUnk_08117A0C;
            asm ("" : "+l"(prefix));
            prefix;
        }):(
        {
            register char const *prefix asm("r5")=gUnk_08117A14;
            asm ("" : "+l"(prefix));
            prefix;
        }));
        shared_source=((Dog *)(*(u8 **)(menu+8)+0x1c70))->GetName();
        asm ("" : "+r"(shared_source));
        {
            register char const *measure asm("r4")=shared_source;
            asm ("" : "+l"(measure));
            shared_length=strlen(description);
            shared_end=description+shared_length;
            register u32 limit asm("r1")=99;
            asm ("" : "+l"(limit));
            shared_remaining=limit-shared_length;
            asm ("" : "+l"(shared_remaining));
            if(shared_remaining)
            {
                shared_measure=measure;
                asm ("" : "+l"(shared_measure));
                goto shared_append;
            }
        }
        result=description;
        break;
        case HeldItem::KIND_3:
        {
            register Chicken *chicken asm("r9")=((Coop *)(*(u8 **)(menu+8)+0x410))->GetChicken(func_0800F344(item));
            int chicken_stage=chicken->GetGrowthStage();
            asm ("" : : "r"(chicken));
            CopyDescription(description,chicken_stage==Chicken::STAGE_1?(
            {
                register char const *prefix asm("r5")=gUnk_08117A1C;
                asm ("" : "+l"(prefix));
                prefix;
            }):(
            {
                register char const *prefix asm("r5")=gUnk_08117A28;
                asm ("" : "+l"(prefix));
                prefix;
            }));
            AppendNameDescription(description,chicken->GetName());
            register u32 sick asm("r10")=chicken->IsSick();
            if(sick)
            {
                asm ("" : : "r"(sick));
                register char const *sick_text asm("r1")=gUnk_08117A30;
                asm ("" : "+l"(sick_text));
                shared_source=sick_text;
                asm ("" : "+r"(shared_source));
                shared_length=strlen(description);
                shared_end=description+shared_length;
                goto shared_remaining_length;
            }
            else
            {
                asm ("" : : "r"(sick));
                register u32 unhappy asm("r8")=chicken->IsUnhappy();
                if(unhappy)
                {
                    asm ("" : : "r"(unhappy));
                    register char const *unhappy_text asm("r0")=gUnk_08117A38;
                    asm ("" : "+l"(unhappy_text));
                    AppendUnhappyDescription(description,unhappy_text,sick);
                }
                else
                {
                    asm ("" : : "r"(unhappy));
                    register char const *healthy_text asm("r0")=gUnk_08117A44;
                    asm ("" : "+l"(healthy_text));
                    AppendHealthyDescription(description,healthy_text,unhappy);
                }
            }
            result=description;
        }
        break;
        case HeldItem::KIND_4:
        {
            char number[12];
            register u32 collection_zero asm("r9")=CopyWrappedDescription(description,gUnk_08117A50);
            FormatMessageInteger(ItemCollection_GetByteCount(*(u8 **)(menu+8)+0x1ca0),number,0);
            AppendWrappedDescription(description,gUnk_08117A5C,collection_zero);
            register char *saved_description asm("r9")=description;
            asm ("" : "+r"(saved_description));
            {
                register char const *collection_text asm("r0")=gUnk_08117A78;
                asm ("" : "+l"(collection_text));
                AppendDescription(description,collection_text);
            }
            char *number_description=saved_description;
            asm ("" : "+l"(number_description));
            AppendNumberDescription(number_description,number);
            {
                register char const *last_text asm("r1")=gUnk_08117A84;
                asm ("" : "+l"(last_text));
                shared_source=last_text;
                asm ("" : "+r"(shared_source));
            }
            shared_length=strlen(number_description);
            shared_end=number_description+shared_length;
            goto shared_remaining_length;
        }
        break;
        case HeldItem::KIND_5:break;
    }
    goto done;
    shared_remaining_length:
    {
        register u32 limit asm("r1")=99;
        asm ("" : "+l"(limit));
        shared_remaining=limit-shared_length;
        asm ("" : "+l"(shared_remaining));
    }
    if(shared_remaining)
    {
        shared_measure=shared_source;
        asm ("" : "+l"(shared_measure));
        shared_append:
        {
            register u32 copied asm("r4")=strlen(shared_measure);
            asm ("" : "+l"(copied));
            if(copied>shared_remaining)copied=shared_remaining;
            register char *copy_end asm("r0")=shared_end;
            asm ("" : "+l"(copy_end));
            memcpy(copy_end,shared_source,copied);
            register char *tail asm("r1")=shared_end+copied;
            asm ("" : "+l"(tail));
            register u32 zero asm("r0")=0;
            asm ("" : "+l"(zero));
            *tail=zero;
        }
    }
    result=description;
    done:  return result;
}
