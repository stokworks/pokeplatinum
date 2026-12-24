#include "overlay005/swamp_ripple_renderer.h"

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

typedef struct SwampRippleResources {
    FieldEffectManager *fieldEffMan;
    Simple3DModel model;
    Simple3DAnimation animation;
} SwampRippleResources;

typedef struct SwampRippleUserData {
    FieldEffectManager *fieldEffMan;
    SwampRippleResources *resources;
} SwampRippleUserData;

typedef struct SwampRippleRenderer {
    Simple3DAnimation animation;
    Simple3DRenderObj renderObj;
    SwampRippleUserData userData;
} SwampRippleRenderer;

static void SwampRippleResources_Init(SwampRippleResources *resources);
static void SwampRippleResources_Free(SwampRippleResources *resources);

static const OverworldAnimManagerFuncs sSwampRippleRendererAnimFuncs;

void *SwampRippleRenderer_New(FieldEffectManager *fieldEffMan)
{
    SwampRippleResources *resources = FieldEffectManager_HeapAllocInit(fieldEffMan, sizeof(SwampRippleResources), FALSE, 0);
    resources->fieldEffMan = fieldEffMan;

    SwampRippleResources_Init(resources);
    return resources;
}

void SwampRippleRenderer_Free(void *context)
{
    SwampRippleResources *resources = context;

    SwampRippleResources_Free(resources);
    FieldEffectManager_HeapFree(resources);
}

static void SwampRippleResources_Init(SwampRippleResources *resources)
{
    FieldEffectManager_LoadModel(resources->fieldEffMan, &resources->model, 0, swamp_ripple_nsbmd, FALSE);
    FieldEffectManager_LoadAnimation(resources->fieldEffMan, &resources->animation, 0, swamp_ripple_nsbtp, FALSE);
}

static void SwampRippleResources_Free(SwampRippleResources *resources)
{
    Simple3D_FreeModel(&resources->model);
    Simple3D_FreeAnimation(&resources->animation);
}

void SwampRippleRenderer_CreateRipple(MapObject *mapObj, int x, int y, int z)
{
    SwampRippleUserData userData;
    userData.fieldEffMan = MapObject_GetFieldEffectManager(mapObj);
    userData.resources = FieldEffectManager_GetRendererContext(userData.fieldEffMan, FIELD_EFFECT_RENDERER_SWAMP_RIPPLE);

    VecFx32 ripplePos;
    VecFx32_SetPosFromMapCoords(x, z, &ripplePos);

    ripplePos.z += (y << 3);
    ripplePos.y = ((MapObject_GetYPrev(mapObj) << 3) * FX32_ONE) + (-FX32_ONE * 8);

    int taskPriority = MapObject_CalculateTaskPriority(mapObj, 2);

    FieldEffectManager_InitAnimManager(userData.fieldEffMan, &sSwampRippleRendererAnimFuncs, &ripplePos, 0, &userData, taskPriority);
}

static BOOL SwampRippleRenderer_AnimInit(OverworldAnimManager *animMan, void *context)
{
    SwampRippleRenderer *renderer = context;

    const SwampRippleUserData *userData = OverworldAnimManager_GetUserData(animMan);
    renderer->userData = *userData;

    FieldEffectManager_ApplyAnimCopyToModel(renderer->userData.fieldEffMan, &renderer->animation, &renderer->userData.resources->model, &renderer->userData.resources->animation, 0);
    Simple3D_CreateRenderObjectWithAnim(&renderer->renderObj, &renderer->userData.resources->model, &renderer->animation);

    return TRUE;
}

static void SwampRippleRenderer_AnimExit(OverworldAnimManager *animMan, void *context)
{
    SwampRippleRenderer *renderer = context;

    Simple3D_FreeAnimation(&renderer->animation);
}

static void SwampRippleRenderer_AnimTick(OverworldAnimManager *animMan, void *context)
{
    SwampRippleRenderer *renderer = context;

    if (Simple3D_HasAnimationReachedEnd(&renderer->animation) == TRUE) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    Simple3D_UpdateAnim(&renderer->animation, FX32_ONE, FALSE);
}

static void SwampRippleRenderer_AnimRender(OverworldAnimManager *animMan, void *context)
{
    SwampRippleRenderer *renderer = context;

    VecFx32 position;
    OverworldAnimManager_GetPosition(animMan, &position);
    Simple3D_DrawRenderObjWithPos(&renderer->renderObj, &position);
}

static const OverworldAnimManagerFuncs sSwampRippleRendererAnimFuncs = {
    sizeof(SwampRippleRenderer),
    SwampRippleRenderer_AnimInit,
    SwampRippleRenderer_AnimExit,
    SwampRippleRenderer_AnimTick,
    SwampRippleRenderer_AnimRender
};
