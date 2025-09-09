#pragma once


#define EFI_GLOBAL_VARIABLE \
  { \
    0x8BE4DF61, 0x93CA, 0x11d2, {0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C } \
  }
#define EFI_GLOBAL_VARIABLE_STR  L"{8BE4DF61-93CA-11d2-AA0D-00E098032B8C}"



#define EFI_QCOM_TOKEN_SPACE_VARIABLE \
  { \
    0x882f8c2b, 0x9646, 0x435f, { 0x8d, 0xe5, 0xf2, 0x08, 0xff, 0x80, 0xc1, 0xbd } \
  }
#define EFI_QCOM_TOKEN_SPACE_VARIABLE_STR  L"{882f8C2B-9646-435F-8DE5-F208FF80C1BD}"

#define EFI_SHIPMODE_VARIABLE_NAME                L"ShipMode"

// SetFirstUseDate, Change variable names to human unreadable to make decompilation more difficult
#define EFI_BATTERY_DATE_SET_VARIABLE_NAME        L"B6CFF6BFDD91"
#define EFI_BATTERY_DATE_CHECK_VARIABLE_NAME        L"dQRivtZ8uCkj9"


//gLfcVariableGuid
#define EFI_LFC_TOKN_SPACE_VARIABLE \
  { \
    0x6acce65d, 0xda35, 0x4b39, { 0xb6, 0x4b, 0x5e, 0xd9, 0x27, 0xa7, 0xdc, 0x7e } \
  }
#define EFI_LFC_TOKN_SPACE_VARIABLE_STR  L"{6acce65d-da35-4b39-b64b-5ed927a7dc7e}"

#define EFI_SECUREKEY_KEY_NAME                L"SecureKey"

#define EFI_MFG_MODE_NAME                     L"LmnMjhFcxG7"

BOOL 
VariableAccessInit();

DWORD
GetVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _Out_writes_bytes_to_opt_(nSize, return) PVOID pBuffer,
    _In_ DWORD    nSize
);

BOOL
SetVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _In_reads_bytes_opt_(nSize) PVOID pValue,
    _In_ DWORD    nSize
);

DWORD
GetUEFIVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _Out_writes_bytes_to_opt_(nSize, return) PVOID pBuffer,
    _In_ DWORD    nSize,
    _Out_opt_ DWORD* nReturnSize
);

DWORD
SetUEFIVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _In_reads_bytes_opt_(nSize) PVOID pValue,
    _In_ DWORD    nSize
);

// 通用的变量属性定义
#define EFI_VARIABLE_NON_VOLATILE                          0x00000001
#define EFI_VARIABLE_BOOTSERVICE_ACCESS                    0x00000002
#define EFI_VARIABLE_RUNTIME_ACCESS                        0x00000004
#define EFI_VARIABLE_HARDWARE_ERROR_RECORD                 0x00000008
#define EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS            0x00000010
#define EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS 0x00000020
#define EFI_VARIABLE_APPEND_WRITE                          0x00000040

DWORD ReadVariable(const wchar_t* varName, PVOID buffer, PULONG bufferSize, PULONG attributes);

DWORD WriteVariable(const wchar_t* varName, PVOID data, ULONG dataSize, ULONG attributes);
