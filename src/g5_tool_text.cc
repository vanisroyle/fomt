#include "g5_inventory.hh"
#include "item.hh"
#include "farmer.hh"
#include <string.h>
EC void FormatMessageInteger(i32,char *,u32);
EC char const gUnk_081179AC[],gUnk_081179BC[],gUnk_081179C4[],gUnk_081179C8[],gUnk_081179CC[],gUnk_081179D8[],gUnk_081179E0[],gUnk_081179F0[],gUnk_081179F8[],gUnk_081179FC[];
EC SECTION(".text.g5_080CF05C") char const *InventoryMenu_GetToolDescription(u8 *input,char *output,Tool const *held,u32 show_condition)
{
    char text[24];
    register u8 * menu asm("r9")=input;
    asm volatile("" : "+r"(menu));
    register char *input_description asm("r1")=output;
    asm volatile("" : "+l"(input_description) : "r"(menu));
    char *description=input_description;
    asm volatile("" : "+l"(description));
    register Tool const * tool asm("r4")=held;
    asm volatile("" : "+l"(tool));
    register u32 raw_show asm("r3")=show_condition;
    asm volatile("" : "+l"(raw_show));
    raw_show<<=24;
    asm volatile("" : "+l"(raw_show));
    register u32 show asm("r5")=raw_show>>24;
    asm volatile("" : "+l"(show));
    register int id asm("r1")=tool->GetId();
    asm volatile("" : "+l"(id));
    register u32 low_zero asm("r0")=0;
    asm volatile("" : "+l"(low_zero));
    register char const * result asm("r10")=(char const *)low_zero;
    asm volatile("" : "+r"(result));
    register u32 store_zero asm("r0")=(u32)result;
    asm volatile("" : "+l"(store_zero));
    *description=store_zero;
    register char * final_end asm("r6");
    register u32 final_copied asm("r4");
    register char * final_destination asm("r0");
    register char const * final_source asm("r1");
    register char const * pending_source asm("r0");
    if(id==80)
    {
        if(!show)goto Default;
        {
            register u32 farmer_offset asm("r4");
            register u32 stamina asm("r5");
            register u32 fatigue asm("r6");
            register u32 maximum asm("r4");
            {
                register u8 * menu_low asm("r1")=menu;
                asm volatile("" : "+l"(menu_low));
                register u8 * owner asm("r0")=*(u8 **)(menu_low+8);
                asm volatile("" : "+l"(owner));
                farmer_offset=0x1bd8;
                asm volatile("" : "+l"(farmer_offset));
                owner+=farmer_offset;
                asm volatile("" : "+l"(owner));
                stamina=func_0800E4F0(*(Farmer *)owner);
                asm volatile("" : "+l"(stamina));
            }
            {
                register u8 * menu_low asm("r1")=menu;
                asm volatile("" : "+l"(menu_low));
                register u8 * owner asm("r0")=*(u8 **)(menu_low+8);
                asm volatile("" : "+l"(owner));
                owner+=farmer_offset;
                asm volatile("" : "+l"(owner));
                fatigue=func_0800E4FC(*(Farmer *)owner);
                asm volatile("" : "+l"(fatigue));
            }
            {
                register u8 * menu_low asm("r1")=menu;
                asm volatile("" : "+l"(menu_low));
                register u8 * owner asm("r0")=*(u8 **)(menu_low+8);
                asm volatile("" : "+l"(owner));
                owner+=farmer_offset;
                asm volatile("" : "+l"(owner));
                maximum=func_0800E51C(*(Farmer *)owner);
                asm volatile("" : "+l"(maximum));
            }
            FormatMessageInteger(stamina,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),3);
            FormatMessageInteger(fatigue,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+8;}),3);
            FormatMessageInteger(maximum,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+16;}),3);
        }
        {
            register char const * source_low asm("r0")=gUnk_081179AC;
            register char const * source asm("r8")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * tail asm("r0")=end+copied;
                register u32 zero asm("r1")=(u32)result;
                *tail=zero;
            }
        }
        register char * saved_description asm("r9")=description;
        asm volatile("" : "+r"(saved_description));
        {
            register char const * source_low asm("r0")=gUnk_081179BC;
            register char const * source asm("r8")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * tail asm("r1")=end+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        register char * gem_description asm("r6")=saved_description;
        asm volatile("" : "+l"(gem_description));
        {
            register u32 length asm("r0")=strlen(gem_description);
            register char * end_low asm("r1")=gem_description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}));
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                memcpy(end,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),copied);
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        {
            register char const * source_low asm("r1")=gUnk_081179C4;
            register char const * source asm("r9")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(gem_description);
            register char * end_low asm("r1")=gem_description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        {
            register u32 length asm("r0")=strlen(gem_description);
            register char * end_low asm("r1")=gem_description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+16;}));
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                memcpy(end,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+16;}),copied);
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        {
            register char const * source_low asm("r1")=gUnk_081179C8;
            register char const * source asm("r9")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(gem_description);
            register char * end_low asm("r1")=gem_description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        {
            register char const * source_low asm("r1")=gUnk_081179CC;
            register char const * source asm("r9")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(gem_description);
            register char * end_low asm("r1")=gem_description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        {
            register u32 length asm("r0")=strlen(gem_description);
            register char * end_low asm("r1")=gem_description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+8;}));
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                memcpy(end,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+8;}),copied);
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        {
            register char const * source_low asm("r1")=gUnk_081179D8;
            register char const * source asm("r8")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(gem_description);
            register char * end asm("r6")=gem_description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                final_end=end;
                asm volatile("" : "+l"(final_end));
                final_copied=copied;
                asm volatile("" : "+l"(final_copied));
                final_destination=final_end;
                asm volatile("" : "+l"(final_destination));
                final_source=source;
                asm volatile("" : "+l"(final_source));
                goto FinalCopy;
            }
            else goto Done;
        }
    }
    if(id==76)
    {
        u32 steps;
        {
            register u8 * menu_low asm("r1")=menu;
            asm volatile("" : "+l"(menu_low));
            register u8 * owner asm("r0")=*(u8 **)(menu_low+8);
            asm volatile("" : "+l"(owner));
            register u32 offset asm("r1")=0x1bd8;
            asm volatile("" : "+l"(offset));
            owner+=offset;
            asm volatile("" : "+l"(owner));
            steps=func_0800E958(*(Farmer *)owner);
        }
        FormatMessageInteger(steps,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),10);
        {
            register char const * source_low asm("r0")=gUnk_081179E0;
            register char const * source asm("r8")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * tail asm("r0")=end+copied;
                register u32 zero asm("r1")=(u32)result;
                *tail=zero;
            }
        }
        register char * suffix_description asm("r8")=description;
        asm volatile("" : "+r"(suffix_description));
        {
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}));
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                memcpy(end,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),copied);
                register char * tail asm("r1")=end+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        pending_source=gUnk_081179F0;
        asm volatile("" : "+l"(pending_source));
        goto CommonSuffix;
    }
    if(id==0||id==8||id==16||id==24||id==40)
    {
        Tool selected_tool=({register u8 * selection_menu asm("r1")=menu;
        asm volatile("" : "+l"(selection_menu));
        register u8 * selection_owner asm("r0")=*(u8 **)(selection_menu+8);
        asm volatile("" : "+l"(selection_owner));
        register u32 selection_offset asm("r1")=0x1bd8;
        asm volatile("" : "+l"(selection_offset));
        selection_owner+=selection_offset;asm volatile("" : "+l"(selection_owner));
        func_0800E550(*(Farmer *)selection_owner,*tool);});
        register char const * cursor asm("r6")=selected_tool.GetDesc();
        {
            register char const * source_low asm("r0")=gUnk_081179F8;
            register char const * source asm("r9")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(description);
            register char * end_low asm("r1")=description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        if(*cursor!=13)
        {
            register u32 zero asm("r5")=0;
            do
            {
                register u32 value asm("r4")=*cursor;
                ++cursor;
                if(value)
                {
                    register u32 length asm("r0")=strlen(description);
                    register u32 next asm("r1")=length+1;
                    if(next<=99)
                    {
                        register char * place asm("r0")=description+length;
                        *place=value;
                        register char * end asm("r0")=description+next;
                        *end=zero;
                    }
                }
            }
            while(*cursor!=13);
        }
        {
            register char const * source_low asm("r1")=gUnk_081179F8;
            register char const * source asm("r9")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(description);
            register char * end_low asm("r1")=description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        if(*cursor!=0)
        {
            register u32 zero asm("r5")=0;
            do
            {
                register u32 value asm("r4")=*cursor;
                ++cursor;
                if(value)
                {
                    register u32 length asm("r0")=strlen(description);
                    register u32 next asm("r1")=length+1;
                    if(next<=99)
                    {
                        register char * place asm("r0")=description+length;
                        *place=value;
                        register char * end asm("r0")=description+next;
                        *end=zero;
                    }
                }
            }
            while(*cursor!=0);
        }
        goto Done;
    }
    if(id==32)
    {
        Tool selected_tool=({register u8 * selection_menu asm("r1")=menu;
        asm volatile("" : "+l"(selection_menu));
        register u8 * selection_owner asm("r0")=*(u8 **)(selection_menu+8);
        asm volatile("" : "+l"(selection_owner));
        register u32 selection_offset asm("r1")=0x1bd8;
        asm volatile("" : "+l"(selection_offset));
        selection_owner+=selection_offset;asm volatile("" : "+l"(selection_owner));
        func_0800E550(*(Farmer *)selection_owner,*tool);});
        register char const * cursor asm("r6")=selected_tool.GetDesc();
        {
            register u32 length asm("r0")=strlen(description);
            register char * end_low asm("r1")=description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(gUnk_081179F8);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                memcpy(end,gUnk_081179F8,copied);
                register char * end_read asm("r1")=end;
                register char * tail asm("r0")=end_read+copied;
                register u32 zero asm("r1")=(u32)result;
                *tail=zero;
            }
        }
        if(*cursor!=13)
        {
            register u32 zero asm("r5")=0;
            do
            {
                register u32 value asm("r4")=*cursor;
                ++cursor;
                if(value)
                {
                    register u32 length asm("r0")=strlen(description);
                    register u32 next asm("r1")=length+1;
                    if(next<=99)
                    {
                        register char * place asm("r0")=description+length;
                        *place=value;
                        register char * end asm("r0")=description+next;
                        *end=zero;
                    }
                }
            }
            while(*cursor!=13);
        }
        {
            register char const * source_low asm("r0")=gUnk_081179F8;
            register char const * source asm("r10")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(description);
            register char * end_low asm("r1")=description+length;
            register char * end asm("r8")=end_low;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * end_read asm("r0")=end;
                register char * tail asm("r1")=end_read+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        if(*cursor!=0)
        {
            register u32 zero asm("r5")=0;
            do
            {
                register u32 value asm("r4")=*cursor;
                ++cursor;
                if(value)
                {
                    register u32 length asm("r0")=strlen(description);
                    register u32 next asm("r1")=length+1;
                    if(next<=99)
                    {
                        register char * place asm("r0")=description+length;
                        *place=value;
                        register char * end asm("r0")=description+next;
                        *end=zero;
                    }
                }
            }
            while(*cursor!=0);
        }
        u32 water;
        {
            register u8 * menu_low asm("r1")=menu;
            asm volatile("" : "+l"(menu_low));
            register u8 * owner asm("r0")=*(u8 **)(menu_low+8);
            asm volatile("" : "+l"(owner));
            register u32 offset asm("r1")=0x1bd8;
            asm volatile("" : "+l"(offset));
            owner+=offset;
            asm volatile("" : "+l"(owner));
            water=func_0800E94C(*(Farmer *)owner);
        }
        FormatMessageInteger(water,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),3);
        {
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}));
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                memcpy(end,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),copied);
                register char * tail asm("r1")=end+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        {
            register char const * source_low asm("r0")=gUnk_081179FC;
            register char const * source asm("r8")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            // Full descriptions skip the shared final copy.
            asm volatile("cmp %0, #0\n\tbeq .LToolDescriptionDone" : : "l"(remaining) : "cc", "memory");
            {
                register u32 copied asm("r4")=strlen(source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                final_end=end;
                asm volatile("" : "+l"(final_end));
                final_copied=copied;
                asm volatile("" : "+l"(final_copied));
                final_destination=final_end;
                asm volatile("" : "+l"(final_destination));
                final_source=source;
                asm volatile("" : "+l"(final_source));
                goto FinalCopy;
            }
        }
    }
    if((unsigned)(id-33)<=3||id==38||id==39)
    {
        u32 water;
        {
            register u8 * menu_low asm("r1")=menu;
            asm volatile("" : "+l"(menu_low));
            register u8 * owner asm("r0")=*(u8 **)(menu_low+8);
            asm volatile("" : "+l"(owner));
            register u32 offset asm("r1")=0x1bd8;
            asm volatile("" : "+l"(offset));
            owner+=offset;
            asm volatile("" : "+l"(owner));
            water=func_0800E94C(*(Farmer *)owner);
        }
        FormatMessageInteger(water,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),3);
        {
            register char const * source_low asm("r0")=tool->GetDesc();
            register char const * source asm("r8")=source_low;
            asm volatile("" : "+l"(source_low),"+r"(source));
            register char const * length_source asm("r4")=source;
            asm volatile("" : "+l"(length_source));
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(length_source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                {
                    register char *copy_destination asm("r0")=end;
                    memcpy(copy_destination,source,copied);
                }
                register char * tail asm("r1")=end+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        register char * suffix_description asm("r8")=description;
        asm volatile("" : "+r"(suffix_description));
        {
            register u32 length asm("r0")=strlen(description);
            register char * end asm("r6")=description+length;
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}));
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                memcpy(end,({register char *stack asm("sp");asm volatile("" : "=r"(stack));stack+0;}),copied);
                register char * tail asm("r1")=end+copied;
                register u32 zero asm("r0")=0;
                *tail=zero;
            }
        }
        pending_source=gUnk_081179FC;
        asm volatile("" : "+l"(pending_source));
        goto CommonSuffix;
    }
    goto Default;
    CommonSuffix:
    {
        register char const * suffix_source asm("r9")=pending_source;
        asm volatile("" : "+r"(suffix_source));
        register char *suffix_destination asm("r8");
        asm volatile("" : "=r"(suffix_destination));
        {
            register u32 length asm("r0")=strlen(suffix_destination);
            asm volatile("" : "+l"(length));
            register char * destination_low asm("r1")=suffix_destination;
            asm volatile("" : "+l"(destination_low));
            register char *end asm("r6")=destination_low+length;
            asm volatile("" : "+l"(end));
            register u32 limit asm("r1")=99;
            asm volatile("" : "+l"(limit));
            register u32 remaining asm("r5")=limit-length;
            if(remaining)
            {
                register u32 copied asm("r4")=strlen(suffix_source);
                asm volatile("" : "+l"(copied));
                if(copied>remaining)copied=remaining;
                final_end=end;
                asm volatile("" : "+l"(final_end));
                final_copied=copied;
                asm volatile("" : "+l"(final_copied));
                final_destination=final_end;
                asm volatile("" : "+l"(final_destination));
                final_source=suffix_source;
                asm volatile("" : "+l"(final_source));
                goto FinalCopy;
            }
            else goto Done;
        }
    }
    FinalCopy:memcpy(final_destination,final_source,final_copied);
    {
        register char * tail asm("r1")=final_end+final_copied;
        asm volatile("" : "+l"(tail));
        register u32 zero asm("r0")=0;
        asm volatile("" : "+l"(zero));
        *tail=zero;
    }
    Done:asm volatile(".LToolDescriptionDone:" : : : "memory");
    result=description;
    asm volatile("" : "+r"(result));
    goto Return;
    Default:result=tool->GetDesc();
    asm volatile("" : "+r"(result));
    Return:register char const * return_value asm("r0")=result;
    asm volatile("" : "+l"(return_value));
    return return_value;
}
