#include "field.hh"
#include "g5_graphics.hh"
EC SECTION(".text.g5_080CFFC0") void MapGraphics_UpdateFieldPlotAndVerticalNeighbors(u8 *input,int input_x,int input_y,FieldPlot const *value) // 0x080CFFC0
{
    u32 center_row_twice;
    register u8 * renderer asm("r10")=input;
    asm("" : "+r"(renderer));
    register int x asm("r5")=input_x;
    asm("" : "+l"(x));
    register int y asm("r6")=input_y;
    asm("" : "+l"(y));
    register FieldPlot * initial asm("r2")=(FieldPlot *)(renderer+0x94);
    asm("" : "+l"(initial));
    register u32 destination_offset asm("r0")=y*2;
    asm("" : "+l"(destination_offset));
    destination_offset+=y;
    asm("" : "+l"(destination_offset));
    destination_offset*=4;
    asm("" : "+l"(destination_offset));
    destination_offset=x+destination_offset;
    asm("" : "+l"(destination_offset));
    destination_offset*=4;
    asm("" : "+l"(destination_offset));
    register FieldPlot * destination asm("r0");
    destination=(FieldPlot *)((u8 *)initial+destination_offset);
    asm("" : "+l"(destination));
    *destination=*value;
    register int first_previous_row asm("r1")=y-1;
    asm("" : "+l"(first_previous_row));
    FieldPlot *above=(
    {
        u32 above_valid=(
        {
            register u32 above_valid_register asm("r0")=0;
            asm("" : "+l"(above_valid_register));
            if(x>=0&&first_previous_row>=0&&x<=11&&first_previous_row<=6)above_valid_register=1;
            asm("" : "+l"(above_valid_register));
            above_valid_register;
        });
        register FieldPlot * above_result asm("r0");
        if(above_valid)
        {
            register u32 above_offset asm("r0")=first_previous_row*2;
            asm("" : "+l"(above_offset));
            above_offset+=first_previous_row;
            asm("" : "+l"(above_offset));
            above_offset*=4;
            asm("" : "+l"(above_offset));
            above_offset=x+above_offset;
            asm("" : "+l"(above_offset));
            above_offset*=4;
            asm("" : "+l"(above_offset));
            above_result=(FieldPlot *)((u8 *)initial+above_offset);
            asm("" : "+l"(above_result));
        }
        else
        {
            above_result=0;
        }
        asm("" : "+l"(above_result));
        above_result;
    });
    asm("" : "+l"(first_previous_row));
    FieldPlot *plots=(FieldPlot *)(renderer+0x94);
    asm("" : "+l"(plots));
    register int previous_row_low asm("r1")=y-1;
    asm("" : "+l"(previous_row_low));
    register int previous_row asm("r8")=previous_row_low;
    asm("" : "+r"(previous_row));
    register int draw_x asm("r4")=x*2;
    asm("" : "+l"(draw_x));
    if(above)
    {
        register u32 upper_plot_offset asm("r0")=previous_row_low*2;
        asm("" : "+l"(upper_plot_offset));
        upper_plot_offset+=previous_row;
        asm("" : "+l"(upper_plot_offset));
        upper_plot_offset*=4;
        asm("" : "+l"(upper_plot_offset));
        upper_plot_offset=x+upper_plot_offset;
        asm("" : "+l"(upper_plot_offset));
        upper_plot_offset*=4;
        asm("" : "+l"(upper_plot_offset));
        register FieldPlot * upper_plot asm("r9");
        upper_plot=(FieldPlot *)((u8 *)plots+upper_plot_offset);
        asm("" : "+r"(upper_plot));
        register FieldPlot * upper_base asm("r2")=plots;
        asm("" : "+l"(upper_base));
        register int upper_north_row asm("r3")=previous_row;
        asm("" : "+l"(upper_north_row));
        register FieldPlot * upper_receiver asm("r4")=upper_plot;
        asm("" : "+l"(upper_receiver));
        register int upper_south_index asm("r1")=y;
        asm("" : "+l"(upper_south_index));
        u32 upper_south_valid=(
        {
            register u32 upper_south_valid_register asm("r0")=0;
            asm("" : "+l"(upper_south_valid_register));
            if(x>=0&&y>=0&&x<=11&&y<=6)upper_south_valid_register=1;
            asm("" : "+l"(upper_south_valid_register));
            upper_south_valid_register;
        });
        register FieldPlot * upper_south asm("r1");
        if(upper_south_valid)
        {
            register u32 upper_south_offset asm("r0")=upper_south_index*2;
            asm("" : "+l"(upper_south_offset));
            upper_south_offset+=upper_south_index;
            asm("" : "+l"(upper_south_offset));
            upper_south_offset*=4;
            asm("" : "+l"(upper_south_offset));
            upper_south_offset=x+upper_south_offset;
            asm("" : "+l"(upper_south_offset));
            upper_south_offset*=4;
            asm("" : "+l"(upper_south_offset));
            upper_south=(FieldPlot *)((u8 *)upper_base+upper_south_offset);
            asm("" : "+l"(upper_south));
        }
        else
        {
            upper_south=0;
        }
        asm("" : "+l"(upper_south));
        --upper_north_row;
        asm("" : "+l"(upper_north_row));
        u32 upper_north_valid=(
        {
            register u32 upper_north_valid_register asm("r0")=0;
            asm("" : "+l"(upper_north_valid_register));
            if(x>=0&&upper_north_row>=0&&x<=11&&upper_north_row<=6)upper_north_valid_register=1;
            asm("" : "+l"(upper_north_valid_register));
            upper_north_valid_register;
        });
        register FieldPlot * upper_north asm("r2");
        if(upper_north_valid)
        {
            register u32 upper_north_offset asm("r0")=upper_north_row*2;
            asm("" : "+l"(upper_north_offset));
            upper_north_offset+=upper_north_row;
            asm("" : "+l"(upper_north_offset));
            upper_north_offset*=4;
            asm("" : "+l"(upper_north_offset));
            upper_north_offset=x+upper_north_offset;
            asm("" : "+l"(upper_north_offset));
            upper_north_offset*=4;
            asm("" : "+l"(upper_north_offset));
            upper_north=(FieldPlot *)((u8 *)upper_base+upper_north_offset);
            asm("" : "+l"(upper_north));
        }
        else
        {
            upper_north=0;
        }
        asm("" : "+l"(upper_north));
        register Unk_Something const * upper_variant asm("r0")=upper_receiver->method_0800AF5C(upper_south,upper_north);
        asm("" : "+l"(upper_variant));
        draw_x=x*2;
        asm("" : "+l"(draw_x));
        register int draw_previous_row asm("r1")=previous_row;
        asm("" : "+l"(draw_previous_row));
        register int draw_previous_y asm("r2")=draw_previous_row*2;
        asm("" : "+l"(draw_previous_y));
        draw_previous_y+=7;
        asm("" : "+l"(draw_previous_y));
        MapGraphics_DrawFieldPlot(renderer,draw_x,draw_previous_y,upper_plot,upper_variant);
    }
    register int twice_row asm("r1")=y*2;
    asm("" : "+l"(twice_row));
    register u32 center_offset asm("r0")=twice_row+y;
    asm("" : "+l"(center_offset));
    center_offset*=4;
    asm("" : "+l"(center_offset));
    center_offset=x+center_offset;
    asm("" : "+l"(center_offset));
    center_offset*=4;
    asm("" : "+l"(center_offset));
    register FieldPlot * center_plot asm("r9")=(FieldPlot *)((u8 *)plots+center_offset);
    asm("" : "+r"(center_plot));
    register FieldPlot * center_base asm("r3")=plots;
    asm("" : "+l"(center_base));
    register FieldPlot * center_receiver asm("r12")=center_plot;
    asm("" : "+r"(center_receiver));
    register int next_row asm("r2")=y+1;
    asm("" : "+l"(next_row));
    register u32 center_south_valid_register asm("r0")=0;
    asm volatile("" : "+l"(center_south_valid_register) : : "memory");
    center_row_twice=twice_row;
    asm("" : "+m"(center_row_twice));
    y=next_row;
    asm("" : "+l"(y));
    u32 center_south_valid=(
    {
        if(x>=0&&y>=0&&x<=11&&y<=6)center_south_valid_register=1;
        asm("" : "+l"(center_south_valid_register));
        center_south_valid_register;
    });
    register FieldPlot * center_south asm("r1");
    if(center_south_valid)
    {
        register u32 center_south_offset asm("r0")=next_row*2;
        asm("" : "+l"(center_south_offset));
        center_south_offset+=next_row;
        asm("" : "+l"(center_south_offset));
        center_south_offset*=4;
        asm("" : "+l"(center_south_offset));
        center_south_offset=x+center_south_offset;
        asm("" : "+l"(center_south_offset));
        center_south_offset*=4;
        asm("" : "+l"(center_south_offset));
        center_south=(FieldPlot *)((u8 *)center_base+center_south_offset);
        asm("" : "+l"(center_south));
    }
    else
    {
        center_south=0;
    }
    asm("" : "+l"(center_south));
    register int center_north_row asm("r2")=previous_row;
    asm("" : "+l"(center_north_row));
    u32 center_north_valid=(
    {
        register u32 center_north_valid_register asm("r0")=0;
        asm("" : "+l"(center_north_valid_register));
        if(x>=0&&center_north_row>=0&&x<=11&&center_north_row<=6)center_north_valid_register=1;
        asm("" : "+l"(center_north_valid_register));
        center_north_valid_register;
    });
    register FieldPlot * center_north asm("r2");
    if(center_north_valid)
    {
        register u32 center_north_offset asm("r0")=center_north_row*2;
        asm("" : "+l"(center_north_offset));
        center_north_offset+=center_north_row;
        asm("" : "+l"(center_north_offset));
        center_north_offset*=4;
        asm("" : "+l"(center_north_offset));
        center_north_offset=x+center_north_offset;
        asm("" : "+l"(center_north_offset));
        center_north_offset*=4;
        asm("" : "+l"(center_north_offset));
        center_north=(FieldPlot *)((u8 *)center_base+center_north_offset);
        asm("" : "+l"(center_north));
    }
    else
    {
        center_north=0;
    }
    asm("" : "+l"(center_north));
    register Unk_Something const * center_variant asm("r0")=center_receiver->method_0800AF5C(center_south,center_north);
    asm("" : "+l"(center_variant));
    register int center_draw_y asm("r2")=center_row_twice;
    asm("" : "+l"(center_draw_y));
    center_draw_y+=7;
    asm("" : "+l"(center_draw_y));
    MapGraphics_DrawFieldPlot(renderer,draw_x,center_draw_y,center_plot,center_variant);
    register FieldPlot * lower_check_base asm("r2")=plots;
    asm("" : "+l"(lower_check_base));
    register int lower_check_row asm("r1")=y;
    asm("" : "+l"(lower_check_row));
    FieldPlot *below=(
    {
        u32 below_valid=(
        {
            register u32 below_valid_register asm("r0")=0;
            asm("" : "+l"(below_valid_register));
            if(x>=0&&y>=0&&x<=11&&y<=6)below_valid_register=1;
            asm("" : "+l"(below_valid_register));
            below_valid_register;
        });
        register FieldPlot * below_result asm("r0");
        if(below_valid)
        {
            register u32 below_offset asm("r0")=lower_check_row*2;
            asm("" : "+l"(below_offset));
            below_offset+=lower_check_row;
            asm("" : "+l"(below_offset));
            below_offset*=4;
            asm("" : "+l"(below_offset));
            below_offset=x+below_offset;
            asm("" : "+l"(below_offset));
            below_offset*=4;
            asm("" : "+l"(below_offset));
            below_result=(FieldPlot *)((u8 *)lower_check_base+below_offset);
            asm("" : "+l"(below_result));
        }
        else
        {
            below_result=0;
        }
        asm("" : "+l"(below_result));
        below_result;
    });
    if(below)
    {
        register u32 lower_plot_offset asm("r0")=y*2;
        asm("" : "+l"(lower_plot_offset));
        lower_plot_offset+=y;
        asm("" : "+l"(lower_plot_offset));
        lower_plot_offset*=4;
        asm("" : "+l"(lower_plot_offset));
        lower_plot_offset=x+lower_plot_offset;
        asm("" : "+l"(lower_plot_offset));
        lower_plot_offset*=4;
        asm("" : "+l"(lower_plot_offset));
        register FieldPlot * lower_plot asm("r8");
        lower_plot=(FieldPlot *)((u8 *)plots+lower_plot_offset);
        asm("" : "+r"(lower_plot));
        register FieldPlot * lower_base asm("r2")=plots;
        asm("" : "+l"(lower_base));
        register int lower_north_row asm("r3")=y;
        asm("" : "+l"(lower_north_row));
        register FieldPlot * lower_receiver asm("r7")=lower_plot;
        asm("" : "+l"(lower_receiver));
        register int lower_south_row asm("r1")=y+1;
        asm("" : "+l"(lower_south_row));
        u32 lower_south_valid=(
        {
            register u32 lower_south_valid_register asm("r0")=0;
            asm("" : "+l"(lower_south_valid_register));
            if(x>=0&&lower_south_row>=0&&x<=11&&lower_south_row<=6)lower_south_valid_register=1;
            asm("" : "+l"(lower_south_valid_register));
            lower_south_valid_register;
        });
        register FieldPlot * lower_south asm("r1");
        if(lower_south_valid)
        {
            register u32 lower_south_offset asm("r0")=lower_south_row*2;
            asm("" : "+l"(lower_south_offset));
            lower_south_offset+=lower_south_row;
            asm("" : "+l"(lower_south_offset));
            lower_south_offset*=4;
            asm("" : "+l"(lower_south_offset));
            lower_south_offset=x+lower_south_offset;
            asm("" : "+l"(lower_south_offset));
            lower_south_offset*=4;
            asm("" : "+l"(lower_south_offset));
            lower_south=(FieldPlot *)((u8 *)lower_base+lower_south_offset);
            asm("" : "+l"(lower_south));
        }
        else
        {
            lower_south=0;
        }
        asm("" : "+l"(lower_south));
        --lower_north_row;
        asm("" : "+l"(lower_north_row));
        u32 lower_north_valid=(
        {
            register u32 lower_north_valid_register asm("r0")=0;
            asm("" : "+l"(lower_north_valid_register));
            if(x>=0&&lower_north_row>=0&&x<=11&&lower_north_row<=6)lower_north_valid_register=1;
            asm("" : "+l"(lower_north_valid_register));
            lower_north_valid_register;
        });
        register FieldPlot * lower_north asm("r2");
        if(lower_north_valid)
        {
            register u32 lower_north_offset asm("r0")=lower_north_row*2;
            asm("" : "+l"(lower_north_offset));
            lower_north_offset+=lower_north_row;
            asm("" : "+l"(lower_north_offset));
            lower_north_offset*=4;
            asm("" : "+l"(lower_north_offset));
            lower_north_offset=x+lower_north_offset;
            asm("" : "+l"(lower_north_offset));
            lower_north_offset*=4;
            asm("" : "+l"(lower_north_offset));
            lower_north=(FieldPlot *)((u8 *)lower_base+lower_north_offset);
            asm("" : "+l"(lower_north));
        }
        else
        {
            lower_north=0;
        }
        asm("" : "+l"(lower_north));
        register Unk_Something const * lower_variant asm("r0")=lower_receiver->method_0800AF5C(lower_south,lower_north);
        asm("" : "+l"(lower_variant));
        register int lower_draw_y asm("r2")=y*2;
        asm("" : "+l"(lower_draw_y));
        lower_draw_y+=7;
        asm("" : "+l"(lower_draw_y));
        MapGraphics_DrawFieldPlot(renderer,draw_x,lower_draw_y,lower_plot,lower_variant);
    }
}
