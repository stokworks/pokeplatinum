#ifndef POKEPLATINUM_SWAMP_RIPPLE_RENDERER_H
#define POKEPLATINUM_SWAMP_RIPPLE_RENDERER_H

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

void *SwampRippleRenderer_New(FieldEffectManager *fieldEffMan);
void SwampRippleRenderer_Free(void *context);
void SwampRippleRenderer_CreateRipple(MapObject *mapObj, int x, int y, int z);

#endif // POKEPLATINUM_SWAMP_RIPPLE_RENDERER_H
