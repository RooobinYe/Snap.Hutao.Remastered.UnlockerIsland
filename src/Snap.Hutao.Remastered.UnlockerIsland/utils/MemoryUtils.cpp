#include "MemoryUtils.h"

VoidFunc GetFunctionAddress(DWORD offset)
{
	if (g_hModule == NULL)
	{
		InitializeModuleHandle();
	}

	if (offset == 0)
	{
		return 0;
	}

	return (VoidFunc)((DWORD_PTR)g_hModule + offset);
}

INT64 GetVirtualAddress(INT64 realAddress)
{
	if (g_hModule == NULL)
	{
		InitializeModuleHandle();
	}

	return (INT64)(realAddress - (DWORD_PTR)g_hModule);
}

void InitializeModuleHandle()
{
	g_hModule = GetModuleHandleW(L"YuanShen.exe");
	if (g_hModule == NULL)
	{
		g_hModule = GetModuleHandleW(L"GenshinImpact.exe");
	}
}

bool IsCallOpcode(BYTE* address)
{
	return *address == 0xE8;
}

bool IsMovOpcode(BYTE* address)
{
    BYTE first = address[0];
    BYTE opcode;

    // 跳过 REX 前缀（0x40~0x4F）
    if (first >= 0x40 && first <= 0x4F) {
        opcode = address[1];
    }
    else {
        opcode = first;
    }

    // 立即数 -> 寄存器（B0~BF）
    if (opcode >= 0xB0 && opcode <= 0xBF)
        return true;

    // 内存/累加器传送（A0~A3）
    if (opcode >= 0xA0 && opcode <= 0xA3)
        return true;

    // 其他常用 MOV 操作码
    switch (opcode) {
    case 0x88: // mov r/m8, r8
    case 0x89: // mov r/m16/32/64, r16/32/64
    case 0x8A: // mov r8, r/m8
    case 0x8B: // mov r16/32/64, r/m16/32/64
    case 0x8C: // mov r/m16, segreg（段寄存器）
    case 0x8E: // mov segreg, r/m16
    case 0xC6: // mov r/m8, imm8
    case 0xC7: // mov r/m16/32/64, imm16/32（REX.W 时 imm64 符号扩展）
        return true;
    default:
        return false;
    }
}

HMODULE g_hModule = NULL;
