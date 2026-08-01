#include "HideGrass.h"
#include "../framework.h"
#include "../dllmain.h"
#include "../Cache.h"
#include "../Logger.h"
#include "../Constants.h"
#include "HooksShared.h"

#include <string>

typedef Il2CppString* (*GetNameFn)(void*);

void HideGrass::Initialize()
{
    if (g_pEnv->Offsets.GetName)
    {
        getName = GetFunctionAddress(g_pEnv->Offsets.GetName);
    }
}

bool HideGrass::IsEnabled()
{
    return g_pEnv->HideGrass != FALSE;
}

bool HideGrass::FilterSetActive(void* pThis, bool active)
{
    if (g_pEnv->HideGrass && !CheckResistInBeyd() && active && getName)
    {
        GetNameFn getNameFunc = (GetNameFn)getName;
        Il2CppString* name = getNameFunc(pThis);
        if (name)
        {
            if (wcsstr(name->chars, L"_Grass_"))
            {
                for (std::wstring prefix : GrassPrefix)
                {
                    if (wcsstr(name->chars, prefix.c_str()))
                    {
                        Log(name);
                        return true;
                    }
                }
            }
        }
    }

    return false;
}
