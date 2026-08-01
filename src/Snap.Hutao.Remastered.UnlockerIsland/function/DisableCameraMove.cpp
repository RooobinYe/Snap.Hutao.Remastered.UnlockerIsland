#include "DisableCameraMove.h"
#include "../framework.h"
#include "../dllmain.h"
#include "../Cache.h"
#include "../Logger.h"
#include "HooksShared.h"

typedef bool(*EventCameraMoveFn)(void*, void*);
typedef Il2CppString* (*GetNameFn)(void*);

const char disableCameraMoveExPatchBytes[] = { 0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3, 0x90 };

void DisableCameraMove::Initialize()
{
    if (g_pEnv->Offsets.CameraMoveEx)
    {
        LPVOID eventCameraMoveExAddr = GetFunctionAddress(g_pEnv->Offsets.CameraMoveEx);
        if (eventCameraMoveExAddr && IsMovOpcode((BYTE*)eventCameraMoveExAddr))
		{
            this->patch = new Patch(eventCameraMoveExAddr, disableCameraMoveExPatchBytes, 7);
            this->patch->Apply();
            Log("DisableCameraMove: Patched CameraMoveEx call.");
            return;
		}

        Log("DisableCameraMove: CameraMoveEx failed.Use CameraMove instead.");
    }

    if (g_pEnv->Offsets.CameraMove)
    {
        LPVOID eventCameraMoveAddr = GetFunctionAddress(g_pEnv->Offsets.CameraMove);
        if (eventCameraMoveAddr)
        {
            MH_CreateHook(eventCameraMoveAddr, &DisableCameraMove::HookEventCameraMove, &originalEventCameraMove);
        }
    }
}

void DisableCameraMove::OnUpdate()
{
    if (this->patch != nullptr)
    {
        this->patch->SetIsPatched(g_pEnv->DisableCameraMove);
    }
}

void* DisableCameraMove::GetHookFunction()
{
    return (void*)&DisableCameraMove::HookEventCameraMove;
}

bool DisableCameraMove::IsEnabled()
{
    return g_pEnv->DisableCameraMove != FALSE;
}

bool DisableCameraMove::HookEventCameraMove(void* pThis, void* event)
{
    if (g_pEnv->DisableCameraMove && !CheckResistInBeyd())
    {
        return true;
    }

    if (originalEventCameraMove)
    {
        EventCameraMoveFn original = (EventCameraMoveFn)originalEventCameraMove;
        return original(pThis, event);
    }
}

bool DisableCameraMove::FilterSetActive(void* pThis, bool active)
{
    if (g_pEnv->DisableCameraMove && !CheckResistInBeyd() && active && getName)
    {
        GetNameFn getNameFunc = (GetNameFn)getName;
        Il2CppString* name = getNameFunc(pThis);
        if (name)
        {
            if (wcsstr(name->chars, L"ElementalBurst") && wcsstr(name->chars, L"Eff_Avatar") && !wcsstr(name->chars, L"Field") && !wcsstr(name->chars, L"Start"))
            {
                Log(name);
                return true;
            }
        }
    }

    return false;
}
