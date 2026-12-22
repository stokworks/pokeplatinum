#ifndef POKEPLATINUM_RIPPLE_RENDERER_H
#define POKEPLATINUM_RIPPLE_RENDERER_H

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

void *RippleRenderer_New(FieldEffectManager *fieldEffMan);
void RippleRenderer_Free(void *context);
void RippleRenderer_CreateRipple(MapObject *mapObj, int x, int y, int z);

#endif // POKEPLATINUM_RIPPLE_RENDERER_H
