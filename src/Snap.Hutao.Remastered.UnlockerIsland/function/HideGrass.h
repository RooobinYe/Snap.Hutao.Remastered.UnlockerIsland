#pragma once

#include "IFunction.h"
#include "FunctionType.h"

class HideGrass : public IFunction
{
public:
    void Initialize() override;
    void OnUpdate() override {}
    void* GetHookFunction() override { return nullptr; }
    bool IsEnabled() override;
    void SetEnabled(bool enabled) override { (void)enabled; }
    FunctionType GetFunctionType() override { return FunctionType::HIDE_GRASS; }

    static bool FilterSetActive(void* pThis, bool active);
};
