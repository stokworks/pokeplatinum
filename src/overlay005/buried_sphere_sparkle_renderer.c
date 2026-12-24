#include "overlay005/buried_sphere_sparkle_renderer.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/field_effect_renderer.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct BuriedSphereSparkleResources {
    int unused;
    FieldEffectManager *fieldEffMan;
    Simple3DModel model;
    Simple3DAnimation animation;
} BuriedSphereSparkleResources;

typedef struct BuriedSphereSparkleUserData {
    FieldEffectManager *fieldEffMan;
    BuriedSphereSparkleResources *resources;
} BuriedSphereSparkleUserData;

typedef struct BuriedSphereSparkleRenderer {
    Simple3DAnimation animation;
    Simple3DRenderObj renderObj;
    BuriedSphereSparkleUserData userData;
} BuriedSphereSparkleRenderer;

static void BuriedSphereSparkleResources_Init(BuriedSphereSparkleResources *resources);
static void BuriedSphereSparkleResources_Free(BuriedSphereSparkleResources *resources);

static const OverworldAnimManagerFuncs sBuriedSphereSparkleRendererAnimFuncs;

void *BuriedSphereSparkleRenderer_New(FieldEffectManager *fieldEffMan)
{
    BuriedSphereSparkleResources *resources = FieldEffectManager_HeapAllocInit(fieldEffMan, sizeof(BuriedSphereSparkleResources), FALSE, 0);
    resources->fieldEffMan = fieldEffMan;

    BuriedSphereSparkleResources_Init(resources);
    return resources;
}

void BuriedSphereSparkleRenderer_Free(void *context)
{
    BuriedSphereSparkleResources *resources = context;

    BuriedSphereSparkleResources_Free(resources);
    FieldEffectManager_HeapFree(resources);
}

static void BuriedSphereSparkleResources_Init(BuriedSphereSparkleResources *resources)
{
    FieldEffectManager_LoadModel(resources->fieldEffMan, &resources->model, 0, gflash_nsbmd, FALSE);
    FieldEffectManager_LoadAnimation(resources->fieldEffMan, &resources->animation, 0, gflash_nsbtp, FALSE);
}

static void BuriedSphereSparkleResources_Free(BuriedSphereSparkleResources *resources)
{
    Simple3D_FreeModel(&resources->model);
    Simple3D_FreeAnimation(&resources->animation);
}

void BuriedSphereSparkleRenderer_CreateSparkle(FieldSystem *fieldSystem, int x, int z)
{
    BuriedSphereSparkleUserData userData;
    userData.fieldEffMan = fieldSystem->fieldEffMan;
    userData.resources = FieldEffectManager_GetRendererContext(userData.fieldEffMan, FIELD_EFFECT_RENDERER_BURIED_SPHERE_SPARKLE);

    VecFx32 sparklePos;
    sparklePos.x = MAP_OBJECT_COORD_CENTER_TO_FX32(x);
    sparklePos.y = 0;
    sparklePos.z = MAP_OBJECT_COORD_CENTER_TO_FX32(z);

    FieldEffectManager_InitAnimManager(userData.fieldEffMan, &sBuriedSphereSparkleRendererAnimFuncs, &sparklePos, 0, &userData, 0xff);
}

static BOOL BuriedSphereSparkleRenderer_AnimInit(OverworldAnimManager *animMan, void *context)
{
    BuriedSphereSparkleRenderer *renderer = context;
    const BuriedSphereSparkleUserData *userData = OverworldAnimManager_GetUserData(animMan);

    renderer->userData = *userData;

    FieldEffectManager_ApplyAnimCopyToModel(renderer->userData.fieldEffMan, &renderer->animation, &renderer->userData.resources->model, &renderer->userData.resources->animation, 0);
    Simple3D_CreateRenderObjectWithAnim(&renderer->renderObj, &renderer->userData.resources->model, &renderer->animation);

    return TRUE;
}

static void BuriedSphereSparkleRenderer_AnimExit(OverworldAnimManager *animMan, void *context)
{
    BuriedSphereSparkleRenderer *renderer = context;
    Simple3D_FreeAnimation(&renderer->animation);
}

static void BuriedSphereSparkleRenderer_AnimTick(OverworldAnimManager *animMan, void *context)
{
    BuriedSphereSparkleRenderer *renderer = context;

    if (Simple3D_HasAnimationReachedEnd(&renderer->animation) == TRUE) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    Simple3D_UpdateAnim(&renderer->animation, FX32_ONE, FALSE);
}

static void BuriedSphereSparkleRenderer_AnimRender(OverworldAnimManager *animMan, void *context)
{
    BuriedSphereSparkleRenderer *renderer = context;

    VecFx32 position;
    OverworldAnimManager_GetPosition(animMan, &position);
    Simple3D_DrawRenderObjWithPos(&renderer->renderObj, &position);
}

static const OverworldAnimManagerFuncs sBuriedSphereSparkleRendererAnimFuncs = {
    sizeof(BuriedSphereSparkleRenderer),
    BuriedSphereSparkleRenderer_AnimInit,
    BuriedSphereSparkleRenderer_AnimExit,
    BuriedSphereSparkleRenderer_AnimTick,
    BuriedSphereSparkleRenderer_AnimRender
};
