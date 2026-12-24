#ifndef POKEPLATINUM_BURIED_SPHERE_SPARKLE_RENDERER_H
#define POKEPLATINUM_BURIED_SPHERE_SPARKLE_RENDERER_H

#include "field/field_system_decl.h"
#include "overlay005/field_effect_manager.h"

void *BuriedSphereSparkleRenderer_New(FieldEffectManager *fieldEffMan);
void BuriedSphereSparkleRenderer_Free(void *context);
void BuriedSphereSparkleRenderer_CreateSparkle(FieldSystem *fieldSystem, int x, int z);

#endif // POKEPLATINUM_BURIED_SPHERE_SPARKLE_RENDERER_H
