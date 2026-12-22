#include "overlay005/ripple_renderer.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/field_effect_renderer.h"

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct RippleResources {
    FieldEffectManager *fieldEffMan;
    Simple3DModel model;
    Simple3DAnimation animation;
} RippleResources;

typedef struct RippleUserData {
    FieldEffectManager *fieldEffMan;
    RippleResources *resources;
} RippleUserData;

typedef struct RippleRenderer {
    Simple3DAnimation animation;
    Simple3DRenderObj renderObj;
    RippleUserData userData;
} RippleRenderer;

static void RippleResources_Init(RippleResources *resources);
static void RippleResources_Free(RippleResources *resources);

static const OverworldAnimManagerFuncs sRippleRendererAnimFuncs;

void *RippleRenderer_New(FieldEffectManager *fieldEffMan)
{
    RippleResources *resources = FieldEffectManager_HeapAllocInit(fieldEffMan, sizeof(RippleResources), FALSE, 0);
    resources->fieldEffMan = fieldEffMan;

    RippleResources_Init(resources);
    return resources;
}

void RippleRenderer_Free(void *context)
{
    RippleResources *resources = context;

    RippleResources_Free(resources);
    FieldEffectManager_HeapFree(resources);
}

static void RippleResources_Init(RippleResources *resources)
{
    FieldEffectManager_LoadModel(resources->fieldEffMan, &resources->model, 0, ripple_nsbmd, FALSE);
    FieldEffectManager_LoadAnimation(resources->fieldEffMan, &resources->animation, 0, ripple_nsbtp, FALSE);
}

static void RippleResources_Free(RippleResources *resources)
{
    Simple3D_FreeModel(&resources->model);
    Simple3D_FreeAnimation(&resources->animation);
}

void RippleRenderer_CreateRipple(MapObject *mapObj, int x, int y, int z)
{
    RippleUserData userData;
    userData.fieldEffMan = MapObject_GetFieldEffectManager(mapObj);
    userData.resources = FieldEffectManager_GetRendererContext(userData.fieldEffMan, FIELD_EFFECT_RENDERER_RIPPLE);

    VecFx32 ripplePos;
    VecFx32_SetPosFromMapCoords(x, z, &ripplePos);

    ripplePos.z += (y << 3) + (FX32_ONE * 1);
    ripplePos.y = ((MapObject_GetYPrev(mapObj) << 3) * FX32_ONE) + (-FX32_ONE * 8);

    int taskPriority = MapObject_CalculateTaskPriority(mapObj, 2);

    FieldEffectManager_InitAnimManager(userData.fieldEffMan, &sRippleRendererAnimFuncs, &ripplePos, 0, &userData, taskPriority);
}

static BOOL RippleRenderer_AnimInit(OverworldAnimManager *animMan, void *context)
{
    RippleRenderer *renderer = context;

    const RippleUserData *userData = OverworldAnimManager_GetUserData(animMan);
    renderer->userData = *userData;

    FieldEffectManager_ApplyAnimCopyToModel(renderer->userData.fieldEffMan, &renderer->animation, &renderer->userData.resources->model, &renderer->userData.resources->animation, 0);
    Simple3D_CreateRenderObjectWithAnim(&renderer->renderObj, &renderer->userData.resources->model, &renderer->animation);

    return TRUE;
}

static void RippleRenderer_AnimExit(OverworldAnimManager *animMan, void *context)
{
    RippleRenderer *renderer = context;

    Simple3D_FreeAnimation(&renderer->animation);
}

static void RippleRenderer_AnimTick(OverworldAnimManager *animMan, void *context)
{
    RippleRenderer *renderer = context;

    if (Simple3D_HasAnimationReachedEnd(&renderer->animation) == TRUE) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    Simple3D_UpdateAnim(&renderer->animation, FX32_ONE, FALSE);
}

static void RippleRenderer_AnimRender(OverworldAnimManager *animMan, void *context)
{
    RippleRenderer *renderer = context;

    VecFx32 position;
    OverworldAnimManager_GetPosition(animMan, &position);
    Simple3D_DrawRenderObjWithPos(&renderer->renderObj, &position);
}

static const OverworldAnimManagerFuncs sRippleRendererAnimFuncs = {
    sizeof(RippleRenderer),
    RippleRenderer_AnimInit,
    RippleRenderer_AnimExit,
    RippleRenderer_AnimTick,
    RippleRenderer_AnimRender
};
