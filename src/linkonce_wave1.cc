#include "unknown_types.hh"
#include <stdlib.h>

struct ActivityGame
{
    virtual ~ActivityGame();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual u32 vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual i32 vfunc_2C(u32 map_id);
    virtual i32 vfunc_30(u32 map_id);
    virtual UnkMap GetMap(u32 map_id);
    virtual void vfunc_38();
    virtual void vfunc_3C();
    virtual u8 * FindActor(u32 id);
};

struct ActivityMotion
{
    u32 facing;
    i16 x;
    i16 y;
    i32 fixedX;
    i32 fixedY;
    i16 timer;
    i8 phase;
};

struct NpcActivitySprite
{
    ActivityGame * game;
    u16 animation;
    STRUCT_PAD(0x06, 0x30);
    u8 animator[0x14];
    u8 redraw;
    u8 reserved45;
    u8 frame;
    u8 newAnimation;
    STRUCT_PAD(0x48, 0x4C);
    void const * methods;
    ActivityMotion motion;
};

struct ActivityCollision
{
    i32 down, up, left, right;
    STRUCT_PAD(0x10, 0x14);
    UnkMap map;
    Box bounds;
    i32 step;
    i32 horizontalLookahead;
    i32 verticalLookahead;

    ActivityCollision(UnkMap const & a_map, Box const & box, i32 radius, i32 extra_x = 0, i32 extra_y = 0)
        : down(radius + 1), up(-radius - 1), left(-radius - 1), right(radius + 1), map(a_map), bounds(box),
          step(radius), horizontalLookahead(extra_x), verticalLookahead(extra_y)
    {
    }
};

EC void SetActivityAnimation(void *, u32) asm("func_0805E860");
EC u32 UpdateActivityNpcWandering(NpcActivitySprite *, ActivityMotion *, i32);
EC u32 ChooseEntityFacingAwayFromPoint(i32, i32, i32, i32, ActivityCollision *, u32);

static inline void SetSpriteAnimation(NpcActivitySprite * sprite, u32 animation)
{
    if (sprite->animation == animation)
        return;
    SetActivityAnimation(sprite->animator, animation);
    sprite->redraw = 1;
    sprite->frame = 0;
    sprite->newAnimation = 1;
    sprite->animation = animation;
}

EC void UpdateAvoidingActivitySprite(NpcActivitySprite *)
    asm("func_080DD5E4") SECTION(".text.linkonce.after_npc_wrappers.080DD5E4");

EC void UpdateAvoidingActivitySprite(NpcActivitySprite * sprite)
{
    ActivityGame * game = sprite->game;
    u8 * player = game->FindActor(0);
    if (player)
    {
        i32 playerY;
        i32 playerX = *reinterpret_cast<i16 *>(player + 0xA);
        playerY = *reinterpret_cast<i16 *>(player + 0xE);
        if (abs(playerX - sprite->motion.x) <= 15 && abs(playerY - sprite->motion.y) <= 15)
        {
            UnkMap map = game->GetMap(0);
            ActivityCollision collision(map, Box(sprite->motion.x, sprite->motion.y, 16, 16), 32);
            u32 oldFacing = sprite->motion.facing;
            sprite->motion.facing = ChooseEntityFacingAwayFromPoint(sprite->motion.x, sprite->motion.y, playerX, playerY, &collision, oldFacing);
            if (oldFacing != sprite->motion.facing || sprite->motion.phase == 0)
                SetSpriteAnimation(sprite, 0x8F9 + sprite->motion.facing);
            sprite->motion.phase = 1;
            sprite->motion.timer = 60;
        }
    }
    if (UpdateActivityNpcWandering(sprite, &sprite->motion, 0x8000))
    {
        if (sprite->motion.phase == 0)
            SetSpriteAnimation(sprite, 0x8F5 + sprite->motion.facing);
        else
            SetSpriteAnimation(sprite, 0x8F9 + sprite->motion.facing);
    }
}

EC u32 RollEntityMovementRandom(u32);
EC u32 GetActivityAnimationFlags(void *) asm("func_0805E8F0");

static inline void UpdateAnimationRedraw(NpcActivitySprite * sprite)
{
    if (!sprite->newAnimation)
    {
        if (i32(GetActivityAnimationFlags(sprite->animator) << 30) < 0)
            sprite->redraw = 1;
    }
    else
        sprite->newAnimation = 0;
}

struct SingerActivitySprite : NpcActivitySprite
{
    u32 reserved64;
    i16 destinationX;
    i16 destinationY;
    i32 fixedDestinationX;
    i32 fixedDestinationY;
    STRUCT_PAD(0x74, 0x78);
    i8 currentStop;
    i8 nextStop;
    STRUCT_PAD(0x7A, 0x7C);
    i32 velocityX;
    i32 velocityY;
    i8 verticalOffset;
    u8 reserved85;
    i16 songTimer;
};

EC i32 SelectActivitySpriteAnimationPair(NpcActivitySprite *, void *, i32);
EC void PlaySideEntitySong(NpcActivitySprite *, u32);

EC void UpdateTravelingSingerActivitySprite(SingerActivitySprite *)
    asm("func_080DD9CC") SECTION(".text.linkonce.after_npc_wrappers.080DD9CC");

EC void UpdateTravelingSingerActivitySprite(SingerActivitySprite * singer)
{
    enum { StartRest, Rest, ChooseDestination, Travel };
    switch (singer->motion.phase)
    {
    case StartRest:
        singer->motion.timer = (RollEntityMovementRandom(2) + 30) * 60;
        singer->songTimer = 0;
        singer->motion.phase = Rest;
        break;
    case Rest:
        if (--singer->motion.timer < 0)
            singer->motion.phase = ChooseDestination;
        else if (singer->motion.timer > 360 && --singer->songTimer <= 0)
        {
            singer->songTimer = 360;
            if ((rand() >> 4) & 3)
                PlaySideEntitySong(singer, 0xCE);
        }
        break;
    case ChooseDestination:
    {
        if (singer->nextStop == -1)
            singer->nextStop = (singer->currentStop + 1) & 3;
        SelectActivitySpriteAnimationPair(singer, &singer->reserved64, singer->nextStop);
        singer->fixedDestinationX = i32(singer->destinationX) * 65536;
        singer->fixedDestinationY = i32(singer->destinationY) * 65536;
        singer->velocityX = singer->fixedDestinationX - singer->motion.fixedX;
        singer->velocityY = singer->fixedDestinationY - singer->motion.fixedY;
        i32 velocityX = singer->velocityX;
        i32 horizontalTicks = abs(velocityX) >> 17;
        i32 verticalTicks = abs(singer->velocityY) >> 17;
        if (horizontalTicks > verticalTicks)
        {
            if (velocityX < 0)
                singer->motion.facing = 2;
            else
                singer->motion.facing = 3;
            singer->velocityX /= horizontalTicks;
            singer->velocityY /= horizontalTicks;
            singer->motion.timer = horizontalTicks;
        }
        else
        {
            if (singer->velocityY < 0)
                singer->motion.facing = 1;
            else
                singer->motion.facing = 0;
            singer->velocityX /= verticalTicks;
            singer->velocityY /= verticalTicks;
            singer->motion.timer = verticalTicks;
        }
        SetSpriteAnimation(singer, 0x2A9);
        singer->motion.phase = Travel;
        singer->verticalOffset = 8;
    }
    case Travel:
        singer->motion.fixedX += singer->velocityX;
        singer->motion.fixedY += singer->velocityY;
        if (--singer->motion.timer <= 0)
        {
            singer->currentStop = singer->nextStop;
            singer->nextStop = -1;
            singer->motion.fixedX = singer->fixedDestinationX;
            singer->motion.fixedY = singer->fixedDestinationY;
            singer->motion.phase = StartRest;
            singer->verticalOffset = -8;
            SetSpriteAnimation(singer, 0x2A4);
        }
        break;
    }
    singer->motion.x = singer->motion.fixedX >> 16;
    singer->motion.y = singer->motion.fixedY >> 16;
    UpdateAnimationRedraw(singer);
}

struct ResourceTreeNodeBase
{
    u8 color;
    ResourceTreeNodeBase * parent;
    ResourceTreeNodeBase * left;
    ResourceTreeNodeBase * right;
};

EC ResourceTreeNodeBase * IncrementResourceTreeNode(ResourceTreeNodeBase *) asm("AdvanceMenuResourceIndex");
EC ResourceTreeNodeBase * DecrementResourceTreeNode(ResourceTreeNodeBase *) asm("RetreatMenuResourceIndex");

template <typename Value>
struct ResourceTreeNode : ResourceTreeNodeBase
{
    Value value;
};

struct ResourceTreeIteratorBase
{
    ResourceTreeNodeBase * node;
};

template <typename Value>
struct ResourceTreeIterator : ResourceTreeIteratorBase
{
    ResourceTreeIterator() {}
    ResourceTreeIterator(ResourceTreeNodeBase * a_node) { node = a_node; }
    ResourceTreeIterator(ResourceTreeIterator const & other) { node = other.node; }

    ResourceTreeIterator & operator++()
    {
        node = IncrementResourceTreeNode(node);
        return *this;
    }

    ResourceTreeIterator & operator--()
    {
        node = DecrementResourceTreeNode(node);
        return *this;
    }
};

template <typename Value>
struct ResourceTreeInsertResult
{
    ResourceTreeIterator<Value> first;
    bool second;
};

template <typename Key, typename Value, typename KeyOfValue, typename Compare>
struct ResourceTree
{
    typedef ResourceTreeNodeBase * BasePtr;
    typedef ResourceTreeNode<Value> * Link;
    typedef ResourceTreeIterator<Value> iterator;

    Compare compare;
    ResourceTreeNodeBase * header;
    u32 count;

    static Value & ValueOf(Link node) { return node->value; }
    static Key const & KeyOf(Link node) { return KeyOfValue()(ValueOf(node)); }
    static Value & ValueOf(BasePtr node) { return static_cast<Link>(node)->value; }
    static Key const & KeyOf(BasePtr node) { return KeyOfValue()(ValueOf(Link(node))); }
    static BasePtr & Right(BasePtr node) { return node->right; }
    BasePtr & Rightmost() const { return header->right; }
    u32 size() const { return count; }
};

struct MenuResourceKey
{
    u32 index;
    u32 resource;
};

struct MenuResourceIndexOf
{
    u32 const & operator()(MenuResourceKey const & value) const { return value.index; }
};

struct UnsignedLess
{
    bool operator()(u32 const & a, u32 const & b) const { return a < b; }
};

// Hinted unique insertion, following the STLport _Rb_tree::insert_unique(iterator, value) algorithm.
#define DEFINE_HINTED_RESOURCE_INSERT(address, name, Key, Value, KeyOfValue, Compare, insertNode, insertUnique) \
    typedef ResourceTree<Key, Value, KeyOfValue, Compare> name##Tree; \
    EC name##Tree::iterator insertNode(name##Tree *, ResourceTreeNodeBase *, ResourceTreeNodeBase *, Value const &, \
        ResourceTreeNodeBase *); \
    EC ResourceTreeInsertResult<Value> insertUnique(name##Tree *, Value const &); \
    EC name##Tree::iterator name(name##Tree *, name##Tree::iterator, Value const &) \
        asm("func_" #address) SECTION(".text.linkonce.after_farm_report." #address); \
    EC name##Tree::iterator name(name##Tree * tree, name##Tree::iterator position, Value const & value) \
    { \
        typedef name##Tree Tree; \
        typedef Tree::iterator iterator; \
        if (position.node == tree->header->left) \
        { \
            if (tree->size() <= 0) \
                return insertUnique(tree, value).first; \
            if (tree->compare(KeyOfValue()(value), Tree::KeyOf(position.node))) \
                return insertNode(tree, position.node, position.node, value, 0); \
            else \
            { \
                bool positionBeforeValue = tree->compare(Tree::KeyOf(position.node), KeyOfValue()(value)); \
                if (positionBeforeValue == false) \
                    return position; \
                iterator after = position; \
                ++after; \
                if (after.node == tree->header) \
                    return insertNode(tree, 0, position.node, value, position.node); \
                if (tree->compare(KeyOfValue()(value), Tree::KeyOf(after.node))) \
                { \
                    if (Tree::Right(position.node) == 0) \
                        return insertNode(tree, 0, position.node, value, position.node); \
                    else \
                        return insertNode(tree, after.node, after.node, value, 0); \
                } \
                else \
                    return insertUnique(tree, value).first; \
            } \
        } \
        else if (position.node == tree->header) \
        { \
            if (tree->compare(Tree::KeyOf(tree->Rightmost()), KeyOfValue()(value))) \
                return insertNode(tree, 0, tree->Rightmost(), value, position.node); \
            else \
                return insertUnique(tree, value).first; \
        } \
        else \
        { \
            iterator before = position; \
            --before; \
            bool valueBeforePosition = tree->compare(KeyOfValue()(value), Tree::KeyOf(position.node)); \
            if (valueBeforePosition && tree->compare(Tree::KeyOf(before.node), KeyOfValue()(value))) \
            { \
                if (Tree::Right(before.node) == 0) \
                    return insertNode(tree, 0, before.node, value, before.node); \
                else \
                    return insertNode(tree, position.node, position.node, value, 0); \
            } \
            else \
            { \
                iterator after = position; \
                ++after; \
                bool positionBeforeValue = !valueBeforePosition; \
                if (!valueBeforePosition) \
                    positionBeforeValue = tree->compare(Tree::KeyOf(position.node), KeyOfValue()(value)); \
                if ((!valueBeforePosition) && positionBeforeValue \
                    && (after.node == tree->header || tree->compare(KeyOfValue()(value), Tree::KeyOf(after.node)))) \
                { \
                    if (Tree::Right(position.node) == 0) \
                        return insertNode(tree, 0, position.node, value, position.node); \
                    else \
                        return insertNode(tree, after.node, after.node, value, 0); \
                } \
                else \
                { \
                    if (valueBeforePosition == positionBeforeValue) \
                        return position; \
                    else \
                        return insertUnique(tree, value).first; \
                } \
            } \
        } \
    }

DEFINE_HINTED_RESOURCE_INSERT(080E2444, InsertFarmReportResourceWithHint, u32, MenuResourceKey, MenuResourceIndexOf, UnsignedLess,
    InsertFarmReportResourceNode, InsertUniqueFarmReportResource)
DEFINE_HINTED_RESOURCE_INSERT(080E2970, InsertFarmReportDetailResourceWithHint, u32, MenuResourceKey, MenuResourceIndexOf,
    UnsignedLess, InsertFarmReportDetailResourceNode, InsertUniqueFarmReportDetailResource)
DEFINE_HINTED_RESOURCE_INSERT(080E5664, InsertScanlineMenuResourceWithHint, u32, MenuResourceKey, MenuResourceIndexOf,
    UnsignedLess, InsertScanlineMenuResourceNode, InsertUniqueScanlineMenuResource)

struct MenuCategory
{
    u8 category;
    u8 variant;
};

inline bool operator<(MenuCategory const & a, MenuCategory const & b)
{
    return a.category < b.category || (!(b.category < a.category) && a.variant < b.variant);
}

struct CategoryMenuResourceKey
{
    MenuCategory key;
    u32 resource;
};

struct MenuCategoryOf
{
    MenuCategory const & operator()(CategoryMenuResourceKey const & value) const { return value.key; }
};

struct MenuCategoryLess
{
    bool operator()(MenuCategory const & a, MenuCategory const & b) const { return a < b; }
};

DEFINE_HINTED_RESOURCE_INSERT(080E3054, InsertCategoryMenuResourceWithHint, MenuCategory, CategoryMenuResourceKey,
    MenuCategoryOf, MenuCategoryLess, InsertCategoryMenuResourceNode, InsertUniqueCategoryMenuResource)

enum { ResourceTreeRed, ResourceTreeBlack };

EC void RotateResourceTreeLeft(ResourceTreeNodeBase *, ResourceTreeNodeBase * &) asm("RotateFarmReportIndexLeft");
EC void RotateResourceTreeRight(ResourceTreeNodeBase *, ResourceTreeNodeBase * &) asm("RotateFarmReportIndexRight");

static inline ResourceTreeNodeBase * ResourceTreeMinimum(ResourceTreeNodeBase * node)
{
    while (node->left != 0)
        node = node->left;
    return node;
}

static inline ResourceTreeNodeBase * ResourceTreeMaximum(ResourceTreeNodeBase * node)
{
    while (node->right != 0)
        node = node->right;
    return node;
}

template <typename T>
inline void Swap(T & a, T & b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

// Unlinks a node and restores the red-black invariants, following STLport's _Rb_global::_Rebalance_for_erase.
EC ResourceTreeNodeBase * DetachFarmReportResourceNode(ResourceTreeNodeBase *, ResourceTreeNodeBase * &,
    ResourceTreeNodeBase * &, ResourceTreeNodeBase * &)
    asm("func_080E25FC") SECTION(".text.linkonce.after_farm_report.080E25FC");

EC ResourceTreeNodeBase * DetachFarmReportResourceNode(ResourceTreeNodeBase * node, ResourceTreeNodeBase * & root,
    ResourceTreeNodeBase * & leftmost, ResourceTreeNodeBase * & rightmost)
{
    ResourceTreeNodeBase * removed = node;
    ResourceTreeNodeBase * child = 0;
    ResourceTreeNodeBase * childParent = 0;
    if (removed->left == 0)
        child = removed->right;
    else if (removed->right == 0)
        child = removed->left;
    else
    {
        removed = removed->right;
        while (removed->left != 0)
            removed = removed->left;
        child = removed->right;
    }
    if (removed != node)
    {
        node->left->parent = removed;
        removed->left = node->left;
        if (removed != node->right)
        {
            childParent = removed->parent;
            if (child)
                child->parent = removed->parent;
            removed->parent->left = child;
            removed->right = node->right;
            node->right->parent = removed;
        }
        else
            childParent = removed;
        if (root == node)
            root = removed;
        else if (node->parent->left == node)
            node->parent->left = removed;
        else
            node->parent->right = removed;
        removed->parent = node->parent;
        Swap(removed->color, node->color);
        removed = node;
    }
    else
    {
        childParent = removed->parent;
        if (child)
            child->parent = removed->parent;
        if (root == node)
            root = child;
        else if (node->parent->left == node)
            node->parent->left = child;
        else
            node->parent->right = child;
        if (leftmost == node)
        {
            if (node->right == 0)
                leftmost = node->parent;
            else
                leftmost = ResourceTreeMinimum(child);
        }
        if (rightmost == node)
        {
            if (node->left == 0)
                rightmost = node->parent;
            else
                rightmost = ResourceTreeMaximum(child);
        }
    }
    if (removed->color != ResourceTreeRed)
    {
        while (child != root && (child == 0 || child->color == ResourceTreeBlack))
            if (child == childParent->left)
            {
                ResourceTreeNodeBase * sibling = childParent->right;
                if (sibling->color == ResourceTreeRed)
                {
                    sibling->color = ResourceTreeBlack;
                    childParent->color = ResourceTreeRed;
                    RotateResourceTreeLeft(childParent, root);
                    sibling = childParent->right;
                }
                if ((sibling->left == 0 || sibling->left->color == ResourceTreeBlack) &&
                    (sibling->right == 0 || sibling->right->color == ResourceTreeBlack))
                {
                    sibling->color = ResourceTreeRed;
                    child = childParent;
                    childParent = childParent->parent;
                }
                else
                {
                    if (sibling->right == 0 || sibling->right->color == ResourceTreeBlack)
                    {
                        if (sibling->left)
                            sibling->left->color = ResourceTreeBlack;
                        sibling->color = ResourceTreeRed;
                        RotateResourceTreeRight(sibling, root);
                        sibling = childParent->right;
                    }
                    sibling->color = childParent->color;
                    childParent->color = ResourceTreeBlack;
                    if (sibling->right)
                        sibling->right->color = ResourceTreeBlack;
                    RotateResourceTreeLeft(childParent, root);
                    break;
                }
            }
            else
            {
                ResourceTreeNodeBase * sibling = childParent->left;
                if (sibling->color == ResourceTreeRed)
                {
                    sibling->color = ResourceTreeBlack;
                    childParent->color = ResourceTreeRed;
                    RotateResourceTreeRight(childParent, root);
                    sibling = childParent->left;
                }
                if ((sibling->right == 0 || sibling->right->color == ResourceTreeBlack) &&
                    (sibling->left == 0 || sibling->left->color == ResourceTreeBlack))
                {
                    sibling->color = ResourceTreeRed;
                    child = childParent;
                    childParent = childParent->parent;
                }
                else
                {
                    if (sibling->left == 0 || sibling->left->color == ResourceTreeBlack)
                    {
                        if (sibling->right)
                            sibling->right->color = ResourceTreeBlack;
                        sibling->color = ResourceTreeRed;
                        RotateResourceTreeLeft(sibling, root);
                        sibling = childParent->left;
                    }
                    sibling->color = childParent->color;
                    childParent->color = ResourceTreeBlack;
                    if (sibling->left)
                        sibling->left->color = ResourceTreeBlack;
                    RotateResourceTreeRight(childParent, root);
                    break;
                }
            }
        if (child)
            child->color = ResourceTreeBlack;
    }
    return removed;
}
