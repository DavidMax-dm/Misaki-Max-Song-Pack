#pragma once
#include <d3d11.h>
void ReflectionFilterInit(ID3D11Device* device);
void ReflectionFilterTrack(ID3D11PixelShader* shader, bool environment = false);
void ReflectionFilterInvalidate();

// Experimental test entry; production initialization leaves this disabled.
void ReflectionFilterSetLinearWorkingForValidation(bool enabled);

void ReflectionFilterConfigureLinearFloor(bool enabled);
