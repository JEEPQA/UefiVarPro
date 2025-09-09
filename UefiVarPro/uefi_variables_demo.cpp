// UEFI Variables 访问示例代码
// 演示在不同环境下如何访问和修改 UEFI 全局变量

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#include <winternl.h>
#pragma comment(lib, "ntdll.lib")

// 通用的变量属性定义
#define EFI_VARIABLE_NON_VOLATILE                          0x00000001
#define EFI_VARIABLE_BOOTSERVICE_ACCESS                    0x00000002
#define EFI_VARIABLE_RUNTIME_ACCESS                        0x00000004
#define EFI_VARIABLE_HARDWARE_ERROR_RECORD                 0x00000008
#define EFI_VARIABLE_AUTHENTICATED_WRITE_ACCESS            0x00000010
#define EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS 0x00000020
#define EFI_VARIABLE_APPEND_WRITE                          0x00000040

// Windows 下的 UEFI 变量访问
typedef struct _SYSTEM_ENVIRONMENT_VALUE_EX {
    UNICODE_STRING Name;
    GUID VendorGuid;
    ULONG Attributes;
    ULONG ValueLength;
    UCHAR Value[1];
} SYSTEM_ENVIRONMENT_VALUE_EX, *PSYSTEM_ENVIRONMENT_VALUE_EX;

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

class WindowsUEFIVariables {
private:
    // EFI Global Variable GUID
    static const GUID EFI_GLOBAL_VARIABLE_GUID;
    
public:
    // 读取 UEFI 变量
    static NTSTATUS ReadVariable(const wchar_t* varName, PVOID buffer, PULONG bufferSize, PULONG attributes) {
        UNICODE_STRING name;
        RtlInitUnicodeString(&name, varName);
        
        GUID guid = EFI_GLOBAL_VARIABLE_GUID;
        
        return NtQuerySystemEnvironmentValueEx(&name, &guid, buffer, bufferSize, attributes);
    }
    
    // 写入 UEFI 变量
    static NTSTATUS WriteVariable(const wchar_t* varName, PVOID data, ULONG dataSize, ULONG attributes) {
        UNICODE_STRING name;
        RtlInitUnicodeString(&name, varName);
        
        GUID guid = EFI_GLOBAL_VARIABLE_GUID;
        
        return NtSetSystemEnvironmentValueEx(&name, &guid, data, dataSize, attributes);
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

// Windows 使用示例
void WindowsExample() {
    printf("=== Windows UEFI Variables Example ===\n");
    
    // 检查 Secure Boot 状态
    if (WindowsUEFIVariables::IsSecureBootEnabled()) {
        printf("Secure Boot is ENABLED\n");
    } else {
        printf("Secure Boot is DISABLED\n");
    }
    
    // 获取启动顺序
    UINT16 bootOrder[16];
    ULONG bootCount = 16;
    
    if (WindowsUEFIVariables::GetBootOrder(bootOrder, &bootCount)) {
        printf("Current Boot Order: ");
        for (ULONG i = 0; i < bootCount; i++) {
            printf("Boot%04X ", bootOrder[i]);
        }
        printf("\n");
    }
    
    // 读取特定变量示例
    ULONG timeout = 0;
    ULONG timeoutSize = sizeof(timeout);
    ULONG attributes = 0;
    
    NTSTATUS status = WindowsUEFIVariables::ReadVariable(L"Timeout", &timeout, &timeoutSize, &attributes);
    if (NT_SUCCESS(status)) {
        printf("Boot Timeout: %lu seconds\n", timeout);
    }
}

#elif defined(__linux__)

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>

class LinuxUEFIVariables {
private:
    static const char* EFIVARFS_PATH;
    
    // 构建变量文件路径
    static std::string BuildVarPath(const char* varName, const char* guid) {
        return std::string(EFIVARFS_PATH) + "/" + varName + "-" + guid;
    }
    
public:
    // 读取 UEFI 变量
    static bool ReadVariable(const char* varName, const char* guid, void* buffer, size_t* bufferSize) {
        std::string path = BuildVarPath(varName, guid);
        
        int fd = open(path.c_str(), O_RDONLY);
        if (fd < 0) {
            return false;
        }
        
        // 跳过属性字节（前4字节）
        lseek(fd, 4, SEEK_SET);
        
        ssize_t bytesRead = read(fd, buffer, *bufferSize);
        close(fd);
        
        if (bytesRead > 0) {
            *bufferSize = bytesRead;
            return true;
        }
        
        return false;
    }
    
    // 写入 UEFI 变量
    static bool WriteVariable(const char* varName, const char* guid, const void* data, size_t dataSize, uint32_t attributes) {
        std::string path = BuildVarPath(varName, guid);
        
        int fd = open(path.c_str(), O_WRONLY);
        if (fd < 0) {
            return false;
        }
        
        // 先写入属性
        if (write(fd, &attributes, sizeof(attributes)) != sizeof(attributes)) {
            close(fd);
            return false;
        }
        
        // 写入数据
        ssize_t bytesWritten = write(fd, data, dataSize);
        close(fd);
        
        return (bytesWritten == dataSize);
    }
    
    // 列出所有 UEFI 变量
    static void ListVariables() {
        DIR* dir = opendir(EFIVARFS_PATH);
        if (!dir) {
            printf("Cannot open efivarfs directory\n");
            return;
        }
        
        struct dirent* entry;
        while ((entry = readdir(dir)) != nullptr) {
            if (entry->d_type == DT_REG) {
                printf("Variable: %s\n", entry->d_name);
            }
        }
        
        closedir(dir);
    }
    
    // 检查 Secure Boot 状态
    static bool IsSecureBootEnabled() {
        uint8_t secureBootValue = 0;
        size_t valueSize = sizeof(secureBootValue);
        
        bool success = ReadVariable("SecureBoot", "8be4df61-93ca-11d2-aa0d-00e098032b8c", 
                                   &secureBootValue, &valueSize);
        
        return (success && secureBootValue == 1);
    }
    
    // 获取启动顺序
    static bool GetBootOrder(uint16_t* bootOrder, size_t* count) {
        size_t bufferSize = *count * sizeof(uint16_t);
        
        bool success = ReadVariable("BootOrder", "8be4df61-93ca-11d2-aa0d-00e098032b8c",
                                   bootOrder, &bufferSize);
        
        if (success) {
            *count = bufferSize / sizeof(uint16_t);
        }
        
        return success;
    }
};

const char* LinuxUEFIVariables::EFIVARFS_PATH = "/sys/firmware/efi/efivars";

// Linux 使用示例
void LinuxExample() {
    printf("=== Linux UEFI Variables Example ===\n");
    
    // 检查 efivarfs 是否挂载
    struct stat st;
    if (stat(LinuxUEFIVariables::EFIVARFS_PATH, &st) != 0) {
        printf("efivarfs not mounted. Run: sudo mount -t efivarfs efivarfs /sys/firmware/efi/efivars\n");
        return;
    }
    
    // 检查 Secure Boot 状态
    if (LinuxUEFIVariables::IsSecureBootEnabled()) {
        printf("Secure Boot is ENABLED\n");
    } else {
        printf("Secure Boot is DISABLED\n");
    }
    
    // 获取启动顺序
    uint16_t bootOrder[16];
    size_t bootCount = 16;
    
    if (LinuxUEFIVariables::GetBootOrder(bootOrder, &bootCount)) {
        printf("Current Boot Order: ");
        for (size_t i = 0; i < bootCount; i++) {
            printf("Boot%04X ", bootOrder[i]);
        }
        printf("\n");
    }
    
    // 列出部分变量
    printf("\nAvailable UEFI Variables:\n");
    LinuxUEFIVariables::ListVariables();
}

#endif



// 检查变量是否可写
bool IsVariableWritable(const char* varName) {
    // 只读变量列表
    const char* readOnlyVars[] = {
        "PK",           // Platform Key
        "KEK",          // Key Exchange Key
        "db",           // Signature Database
        "dbx",          // Forbidden Signature Database
        "SecureBoot",   // Secure Boot Status (通常只读)
        "SetupMode",    // Setup Mode Status
        "AuditMode",    // Audit Mode Status
        "DeployedMode", // Deployed Mode Status
        nullptr
    };
    
    for (int i = 0; readOnlyVars[i] != nullptr; i++) {
        if (strcmp(varName, readOnlyVars[i]) == 0) {
            return false;
        }
    }
    
    return true;
}

// 安全检查函数
bool CanModifySecureBootVariables() {
    // 检查是否在 Setup Mode
    // 只有在 Setup Mode 下才能修改 Secure Boot 相关变量
    
#ifdef _WIN32
    UCHAR setupMode = 0;
    ULONG valueSize = sizeof(setupMode);
    ULONG attributes = 0;
    
    NTSTATUS status = WindowsUEFIVariables::ReadVariable(L"SetupMode", &setupMode, &valueSize, &attributes);
    return (NT_SUCCESS(status) && setupMode == 1);
    
#elif defined(__linux__)
    uint8_t setupMode = 0;
    size_t valueSize = sizeof(setupMode);
    
    bool success = LinuxUEFIVariables::ReadVariable("SetupMode", "8be4df61-93ca-11d2-aa0d-00e098032b8c",
                                                   &setupMode, &valueSize);
    return (success && setupMode == 1);
#endif
    
    return false;
}

// 主函数
int main() {
    printf("UEFI Global Variables Access Demo\n");
    printf("==================================\n\n");
    
    // 检查权限
    printf("Checking permissions...\n");
    if (!CanModifySecureBootVariables()) {
        printf("WARNING: Not in Setup Mode. Secure Boot variables are read-only.\n");
    }
    
#ifdef _WIN32
    WindowsExample();
#elif defined(__linux__)
    LinuxExample();
#else
    printf("Unsupported platform\n");
#endif

    return 0;
}

/*
编译说明：

Windows (Visual Studio):
cl /EHsc uefi_variables_demo.cpp

Linux (GCC):
g++ -o uefi_variables_demo uefi_variables_demo.cpp -std=c++11

运行要求：
- Windows: 需要管理员权限
- Linux: 需要 root 权限，且 efivarfs 已挂载

注意事项：
1. 修改 UEFI 变量有风险，可能导致系统无法启动
2. 某些变量受硬件保护，即使有权限也无法修改
3. Secure Boot 相关变量只能在 Setup Mode 下修改
4. 建议在虚拟机中测试代码
*/
