//
// Created by msullivan on 2/14/26.
//

#pragma once
#include "../IEngineObject.h"

class IEngineAsset : public IEngineObject
{
public:
    IEngineAsset() = default;
    ~IEngineAsset() override = 0;
};
