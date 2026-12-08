#include "prelude.h"
#include <stdlib.h>

struct PolymorphicObject
{
    void const * vtable;
};

EC u8 const gMessageWindowPrintVTable[] asm("vtable_unk_080E7908");
EC u8 const gJoybusLinkVTable[] asm("vtable_unk_080E7F0C");
EC void FinalizeJoybusLinkState() asm("func_080D02EC");
EC void DestroyJoybusLinkBase(PolymorphicObject *, u32) asm("func_08094268");

struct TreeFreeNode
{
    u32 prefix[2];
    TreeFreeNode * left;
    TreeFreeNode * right;
};

#define LINKONCE_END(section) asm(".pushsection " section ",\"ax\",%progbits\n.balign 4,0\n.popsection");

#define DESTROY_TREE_SUBTREE(section, name) \
    EC SECTION(section) void name(void * tree, TreeFreeNode * node) \
    { \
        while (node) \
        { \
            name(tree, node->right); \
            TreeFreeNode * next = node->left; \
            if (node) \
                free(node); \
            node = next; \
        } \
    } \
    LINKONCE_END(section)

DESTROY_TREE_SUBTREE(".text.linkonce.before_npc_wrappers.080DC57C", DestroyMapTileCacheSubtree)
DESTROY_TREE_SUBTREE(".text.linkonce.after_farm_report.080E2B5C", DestroyMenuEntryIndexSubtree)
DESTROY_TREE_SUBTREE(".text.linkonce.after_farm_report.080E2B88", DestroyMenuResourceIndexSubtree)
DESTROY_TREE_SUBTREE(".text.linkonce.after_farm_report.080E2E78", DestroyFarmReportIndexSubtree)
DESTROY_TREE_SUBTREE(".text.linkonce.after_farm_report.080E54C4", DestroyInventoryMenuIndexSubtree)

#undef DESTROY_TREE_SUBTREE

EC SECTION(".text.linkonce.after_script_search.080E10EC") bool MessageChoicePrintContext_AlwaysReady(PolymorphicObject *)
{
    return true;
}
LINKONCE_END(".text.linkonce.after_script_search.080E10EC")

EC SECTION(".text.linkonce.after_script_search.080E1128") void DestroyBaseMessagePrintContext(PolymorphicObject * object, u32 flags)
{
    object->vtable = gMessageWindowPrintVTable;
    if (flags & 1)
        delete reinterpret_cast<u8 *>(object);
}
LINKONCE_END(".text.linkonce.after_script_search.080E1128")

EC SECTION(".text.linkonce.after_farm_report.080E3B60") void DestroyJoybusLink(PolymorphicObject * link, u32 flags)
{
    link->vtable = gJoybusLinkVTable;
    FinalizeJoybusLinkState();
    DestroyJoybusLinkBase(link, flags);
}
LINKONCE_END(".text.linkonce.after_farm_report.080E3B60")

EC void func_080DC57C(void *, TreeFreeNode *) ALIAS(DestroyMapTileCacheSubtree);
EC void func_080E2B5C(void *, TreeFreeNode *) ALIAS(DestroyMenuEntryIndexSubtree);
EC void func_080E2B88(void *, TreeFreeNode *) ALIAS(DestroyMenuResourceIndexSubtree);
EC void func_080E54C4(void *, TreeFreeNode *) ALIAS(DestroyInventoryMenuIndexSubtree);

#undef LINKONCE_END
