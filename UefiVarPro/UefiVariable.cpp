#include <windows.h>

#include <stdio.h>

#include "UefiVariable.h"

BOOL 
SetPrivilege(
    HANDLE hToken,          // access token handle
    LPCTSTR lpszPrivilege,  // name of privilege to enable/disable
    BOOL bEnablePrivilege   // to enable or disable privilege
)
{
    TOKEN_PRIVILEGES tp;
    LUID luid;

    if (!LookupPrivilegeValue(
        NULL,            // lookup privilege on local system
        lpszPrivilege,   // privilege to lookup 
        &luid))        // receives LUID of privilege
    {
        printf("LookupPrivilegeValue error: %u\n", GetLastError());
        return FALSE;
    }

    tp.PrivilegeCount = 1;
    tp.Privileges[0].Luid = luid;
    if (bEnablePrivilege)
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    else
        tp.Privileges[0].Attributes = 0;

    // Enable the privilege or disable all privileges.

    if (!AdjustTokenPrivileges(
        hToken,
        FALSE,
        &tp,
        sizeof(TOKEN_PRIVILEGES),
        (PTOKEN_PRIVILEGES)NULL,
        (PDWORD)NULL))
    {
        printf("AdjustTokenPrivileges error: %u\n", GetLastError());
        return FALSE;
    }

    if (GetLastError() == ERROR_NOT_ALL_ASSIGNED)

    {
        printf("The token does not have the specified privilege. \n");
        return FALSE;
    }

    return TRUE;
}

BOOL VariableAccessInit()
{
    HANDLE   hToken;
    PHANDLE  phToken = &hToken;
    if (!OpenProcessToken(GetCurrentProcess(),
        TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, phToken))
    {
        printf("OpenProcessToken failed!\n");
        return 0;
    }
    if (!SetPrivilege(hToken, SE_SYSTEM_ENVIRONMENT_NAME, TRUE))
    {
        printf("Please Try run as Administrator.\n");
        return 0;
    }
    return 1;
}




DWORD
GetVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _Out_writes_bytes_to_opt_(nSize, return) PVOID pBuffer,
    _In_ DWORD    nSize
) 
{
    DWORD Status;
    DWORD VariableSize = 0;
    //
    // Read Variable
    //
    VariableSize = GetFirmwareEnvironmentVariable(
        lpName,
        lpGuid,
        pBuffer,
        nSize
    );

    Status = GetLastError();
    if (Status == ERROR_SUCCESS) {
        //printf("Get %s success.\n", lpName);
    }
    else if (Status == ERROR_INVALID_FUNCTION) {
        printf("System in Lagency Mode.\n");
    }
    else if (Status == ERROR_ENVVAR_NOT_FOUND) {
        //printf("Variable Not Find.\n");
    }
    else if (Status == ERROR_INSUFFICIENT_BUFFER) {
        printf("Variable Size too small.\n");
    }
    else {
        printf("Error: 0x%x\n", Status);
        UINT8* pBuff;
        FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
            NULL,
            Status,
            0,
            (LPTSTR)&pBuff,
            0,
            NULL);
        printf("%s\n", pBuff);
    }
    return VariableSize;
}


BOOL
SetVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _In_reads_bytes_opt_(nSize) PVOID pValue,
    _In_ DWORD    nSize
) 
{
    DWORD Status;
    //
    // Write Variable
    //
    SetFirmwareEnvironmentVariable(
        lpName,
        lpGuid,
        pValue,
        nSize
    );

    Status = GetLastError();
    if (Status == ERROR_SUCCESS) {
        // wprintf(L"Set %s success.\n", lpName);
        return TRUE;
    }
    else if (Status == ERROR_INVALID_FUNCTION) {
        printf("System in Lagency Mode.\n");
    }
    else if (Status == ERROR_ENVVAR_NOT_FOUND) {
        printf("Variable Not Find.\n");
    }
    else {
        printf("Error: 0x%x\n", Status);
        UINT8* pBuff;
        FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
            NULL,
            Status,
            0,
            (LPTSTR)&pBuff,
            0,
            NULL);
        printf("%s\n", pBuff);
    }
    return FALSE;
}

DWORD
GetUEFIVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _Out_writes_bytes_to_opt_(nSize, return) PVOID pBuffer,
    _In_ DWORD    nSize,
    _Out_opt_ DWORD* nReturnSize
)
{
    DWORD Status;
    DWORD VariableSize = 0;
    //
    // Read Variable
    //
    VariableSize = GetFirmwareEnvironmentVariable(
        lpName,
        lpGuid,
        pBuffer,
        nSize
    );

    Status = GetLastError();
    if (Status == ERROR_SUCCESS) {
        //wprintf(L"Get %s success.\n", lpName);
    }
    else if (Status == ERROR_INVALID_FUNCTION) {
        printf("System in Lagency Mode.\n");
    }
    else if (Status == ERROR_ENVVAR_NOT_FOUND) {
        //printf("Variable Not Find.\n");
    }
    else if (Status == ERROR_INSUFFICIENT_BUFFER) {
        printf("Variable Size too small.\n");
    }
    else {
        printf("Other Error: 0x%x\n", Status);
    }

    if (nReturnSize != NULL)
    {
        *nReturnSize = VariableSize;
    }
    SetLastError(0);
    return Status;
}


DWORD
SetUEFIVariable(
    _In_ LPCTSTR lpName,
    _In_ LPCTSTR lpGuid,
    _In_reads_bytes_opt_(nSize) PVOID pValue,
    _In_ DWORD    nSize
)
{
    DWORD Status;
    //
    // Write Variable
    //
    SetFirmwareEnvironmentVariable(
        lpName,
        lpGuid,
        pValue,
        nSize
    );

    Status = GetLastError();
    if (Status == ERROR_SUCCESS) {
        // wprintf(L"Set %s success.\n", lpName);
        return ERROR_SUCCESS;
    }
    else if (Status == ERROR_INVALID_FUNCTION) {
        printf("System in Lagency Mode.\n");
    }
    else if (Status == ERROR_ENVVAR_NOT_FOUND) {
        printf("Variable Not Find.\n");
    }
    else {
        printf("Other Error: 0x%x\n", Status);
    }
    SetLastError(0);
    return Status;
}

//#include "ntdll.h"
#include <winternl.h>
#include <ntstatus.h>
//#pragma comment(lib, "ntdll64.lib")

// Windows 下的 UEFI 变量访问
typedef struct _SYSTEM_ENVIRONMENT_VALUE_EX {
    UNICODE_STRING Name;
    GUID VendorGuid;
    ULONG Attributes;
    ULONG ValueLength;
    UCHAR Value[1];
} SYSTEM_ENVIRONMENT_VALUE_EX, * PSYSTEM_ENVIRONMENT_VALUE_EX;

// 函数声明
extern "C" NTSTATUS NTAPI NtQuerySystemEnvironmentValueEx(
    PUNICODE_STRING VariableName,
    LPGUID VendorGuid,
    PVOID Value,
    PULONG ValueLength,
    PULONG Attributes
);

extern "C" NTSTATUS NTAPI NtSetSystemEnvironmentValueEx(
    PUNICODE_STRING VariableName,
    LPGUID VendorGuid,
    PVOID Value,
    ULONG ValueLength,
    ULONG Attributes
);

// 在文件顶部添加函数指针类型定义
typedef NTSTATUS(NTAPI* PNtQuerySystemEnvironmentValueEx)(
    PUNICODE_STRING VariableName,
    LPGUID VendorGuid,
    PVOID Value,
    PULONG ValueLength,
    PULONG Attributes
    );

typedef NTSTATUS(NTAPI* PNtSetSystemEnvironmentValueEx)(
    PUNICODE_STRING VariableName,
    LPGUID VendorGuid,
    PVOID Value,
    ULONG ValueLength,
    ULONG Attributes
    );

typedef VOID(NTAPI* PRtlInitUnicodeString)(
    PUNICODE_STRING DestinationString,
    PCWSTR SourceString
    );

class WindowsUEFIVariables {
private:
    // EFI Global Variable GUID
    static const GUID EFI_GLOBAL_VARIABLE_GUID;
    static HMODULE hNtdll;
    static PNtQuerySystemEnvironmentValueEx pNtQuerySystemEnvironmentValueEx;
    static PNtSetSystemEnvironmentValueEx pNtSetSystemEnvironmentValueEx;
    static PRtlInitUnicodeString pRtlInitUnicodeString;

    static bool InitializeNtdllFunctions() {
        if (hNtdll == nullptr) {
            hNtdll = GetModuleHandle(L"ntdll.dll");
            if (hNtdll == nullptr) {
                return false;
            }

            pNtQuerySystemEnvironmentValueEx = (PNtQuerySystemEnvironmentValueEx)
                GetProcAddress(hNtdll, "NtQuerySystemEnvironmentValueEx");
            pNtSetSystemEnvironmentValueEx = (PNtSetSystemEnvironmentValueEx)
                GetProcAddress(hNtdll, "NtSetSystemEnvironmentValueEx");
            pRtlInitUnicodeString = (PRtlInitUnicodeString)
                GetProcAddress(hNtdll, "RtlInitUnicodeString");

            return (pNtQuerySystemEnvironmentValueEx != nullptr &&
                pNtSetSystemEnvironmentValueEx != nullptr &&
                pRtlInitUnicodeString != nullptr);
        }
        return true;
    }

public:
    // 读取 UEFI 变量
    static NTSTATUS ReadVariable(const wchar_t* varName, PVOID buffer, PULONG bufferSize, PULONG attributes) {
        if (!InitializeNtdllFunctions()) {
            return STATUS_UNSUCCESSFUL;
        }

        UNICODE_STRING name;
        pRtlInitUnicodeString(&name, varName);
        GUID guid = EFI_GLOBAL_VARIABLE_GUID;

        return pNtQuerySystemEnvironmentValueEx(&name, &guid, buffer, bufferSize, attributes);
    }

    // 写入 UEFI 变量
    static NTSTATUS WriteVariable(const wchar_t* varName, PVOID data, ULONG dataSize, ULONG attributes) {
        if (!InitializeNtdllFunctions()) {
            return STATUS_UNSUCCESSFUL;
        }

        UNICODE_STRING name;
        pRtlInitUnicodeString(&name, varName);

        GUID guid = EFI_GLOBAL_VARIABLE_GUID;

        return pNtSetSystemEnvironmentValueEx(&name, &guid, data, dataSize, attributes);
    }

    // 检查 Secure Boot 状态
    static bool IsSecureBootEnabled() {
        UCHAR secureBootValue = 0;
        ULONG valueSize = sizeof(secureBootValue);
        ULONG attributes = 0;

        NTSTATUS status = ReadVariable(L"SecureBoot", &secureBootValue, &valueSize, &attributes);

        return (NT_SUCCESS(status) && secureBootValue == 1);
    }

    // 获取启动顺序
    static bool GetBootOrder(UINT16* bootOrder, ULONG* count) {
        ULONG bufferSize = *count * sizeof(UINT16);
        ULONG attributes = 0;

        NTSTATUS status = ReadVariable(L"BootOrder", bootOrder, &bufferSize, &attributes);

        if (NT_SUCCESS(status)) {
            *count = bufferSize / sizeof(UINT16);
            return true;
        }

        return false;
    }

    // 设置启动顺序
    static bool SetBootOrder(const UINT16* bootOrder, ULONG count) {
        ULONG attributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
        ULONG dataSize = count * sizeof(UINT16);

        NTSTATUS status = WriteVariable(L"BootOrder", (PVOID)bootOrder, dataSize, attributes);

        return NT_SUCCESS(status);
    }
};
// EFI Global Variable GUID: 8BE4DF61-93CA-11D2-AA0D-00E098032B8C
const GUID WindowsUEFIVariables::EFI_GLOBAL_VARIABLE_GUID =
{ 0x8BE4DF61, 0x93CA, 0x11D2, { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C } };

HMODULE WindowsUEFIVariables::hNtdll = nullptr;
PNtQuerySystemEnvironmentValueEx WindowsUEFIVariables::pNtQuerySystemEnvironmentValueEx = nullptr;
PNtSetSystemEnvironmentValueEx WindowsUEFIVariables::pNtSetSystemEnvironmentValueEx = nullptr;
PRtlInitUnicodeString WindowsUEFIVariables::pRtlInitUnicodeString = nullptr;

DWORD ReadVariable(const wchar_t* varName, PVOID buffer, PULONG bufferSize, PULONG attributes)
{
    return WindowsUEFIVariables::ReadVariable(varName, buffer, bufferSize, attributes);
}

DWORD WriteVariable(const wchar_t* varName, PVOID data, ULONG dataSize, ULONG attributes)
{
    return WindowsUEFIVariables::WriteVariable(varName, data, dataSize, attributes);
}