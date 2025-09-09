#include <windows.h>
#include <stdio.h>
#include "UefiVariable.h"
#include "GlobalVariable.h"
#include <string>

int test()
{
    int Status;

    UINT16           BootOrderList[128] = { 0 };
    DWORD            BootOrderSize = 0;
    UINT16           PhyBootOrderList[128] = { 0 };
    DWORD            PhyBootOrderSize = 0;

    //UINT8           BootNext[128] = { '0','0','0','1'};
    UINT8           BootNext[4] = { '0','0','0','1' };
    DWORD            BootNextSize = 0;

    UINT16           BootCurrent[128] = { 0 };
    DWORD            BootCurrentSize = 0;

    if (!VariableAccessInit())
    {
        printf("Fail: Variable Init Fail.\n");
        return 1;
    }

    Status = GetUEFIVariable(EFI_BOOT_ORDER_VARIABLE_NAME, EFI_GLOBAL_VARIABLE_STR, &BootOrderList, sizeof(BootOrderList), &BootOrderSize);
    if (Status != ERROR_SUCCESS)
    {
        printf("Fail: Get Variable PhysicalBootOrder Fail: %d\n", Status);
    }
    //Status = GetUEFIVariable(L"PhysicalBootOrder", EFI_GLOBAL_VARIABLE_STR, &PhyBootOrderList, sizeof(PhyBootOrderList), &PhyBootOrderSize);
    //if (Status != ERROR_SUCCESS)
    //{
    //    printf("Fail: Get Variable PhysicalBootOrder Fail: %d\n", Status);
    //}

    //Status = SetUEFIVariable(EFI_BOOT_NEXT_VARIABLE_NAME, EFI_GLOBAL_VARIABLE_STR, BootNext, 4);
    //if (Status != 0) {
    //    printf("SetVariable Error %d\n", Status);
    //    return 3;
    //}
    //printf("SetVariable Success %d\n", Status);

    Status = WriteVariable(EFI_BOOT_NEXT_VARIABLE_NAME, BootNext, 4, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS);
    if (Status != 0) {
        printf("SetVariable Error %lld\n", Status);
        return 3;
    }
    printf("SetVariable Success %d\n", Status);



    Status = GetUEFIVariable(EFI_BOOT_CURRENT_VARIABLE_NAME, EFI_GLOBAL_VARIABLE_STR, BootCurrent, sizeof(BootCurrent), &BootCurrentSize);
    if (Status != ERROR_SUCCESS)
    {
        printf("Fail: Get Variable BootCurrent Fail: %d\n", Status);
    }
    printf("BootCurrent:");
    for (int i = 0; i < BootCurrentSize / sizeof(UINT16); i++)
    {
        printf("%04X ", BootCurrent[i]);
    }
    printf("\n");

    WCHAR        BootString[10] = { 0 };
    UINT8        BootOrderCount = 0;
    UINT8        BootOrderIndex = 0;

    BootOrderCount = (UINT8)(BootOrderSize / sizeof(UINT16));
    for (BootOrderIndex = 0; BootOrderIndex < BootOrderCount; BootOrderIndex++)
    {
        wsprintf(BootString, L"%04X ", BootOrderList[BootOrderIndex]);
        wprintf(L"%s", BootString);
    }
    printf("\n");
    printf("BootOrder Size: %d\n", BootOrderSize);

    UINT8           BootStringTemp[256] = { 0 };
    DWORD            BootStringTempSize = 256;
    Status = GetUEFIVariable(L"Boot2003", EFI_GLOBAL_VARIABLE_STR, &BootStringTemp, sizeof(BootStringTemp), &BootStringTempSize);
    if (Status != ERROR_SUCCESS)
    {
        printf("Fail: Get Variable BootString Fail: %d\n", Status);
    }


    //ULONG attributes = 0;
    //Status = ReadVariable(L"Boot2003", BootStringTemp, &BootStringTempSize, &attributes);
    //if (Status != ERROR_SUCCESS)
    //{
    //    printf("Fail: Get Variable BootString Fail: %lld\n", Status);
    //}
    wprintf(L"BootString:%d", BootStringTemp[0]);
    wprintf(L" %d\n", BootStringTemp[1]);
    wprintf(L"BootString Size:%d\n", BootStringTempSize);


    //printf("PhysicalBootOrder Size: %d\n", PhyBootOrderSize);
    //wprintf(L"PhysicalBootOrder:%s\n", PhyBootOrderList);

}

//int  Printf(const char* format, ...)
//{
//    va_list args;
//    va_start(args, format);
//    int result = vprintf(format, args);
//    va_end(args);
//    return result;
//}

void PrintBootVar(UINT8* Buffer, DWORD BufferSize)
{
    //打印数组buffer 16个字节换行
    for (int i = 0; i < BufferSize; i++)
    {
        printf("%02X ", ((UINT8*)Buffer)[i]);
        if ((i + 1) % 16 == 0)
        {
            printf("\n");
        }
    }
    printf("\n");
    //打印数组buffer 用ascii码显示 16个字节换行
    for (int i = 0; i < BufferSize; i++)
    {
        if (((UINT8*)Buffer)[i] >= 32 && ((UINT8*)Buffer)[i] <= 126)
        {
            printf("%c", ((UINT8*)Buffer)[i]);
        }
        else
        {
            printf(".");
        }
        if ((i + 1) % 16 == 0)
        {
            printf("\n");
        }
    }
    printf("\n");
}


int SetEfiPxeOneTime()
{
    int              Status = 0;
    ULONG            attributes = 0;
    UINT16           BootOrderList[128] = { 0 };
    DWORD            BootOrderSize = sizeof(BootOrderList);
    UINT16           PhyBootOrderList[128] = { 0 };
    DWORD            PhyBootOrderSize = sizeof(PhyBootOrderList);

    if (!VariableAccessInit())
    {
        printf("Fail: Variable Init Fail.\n");
        return 1;
    }

    Status = ReadVariable(EFI_BOOT_ORDER_VARIABLE_NAME, BootOrderList, &BootOrderSize, &attributes);
    if (Status != ERROR_SUCCESS)
    {
        printf("fail: get variable BootOrder fail: %lld\n", Status);
        return 2;
    }
    for (int i = 0; i < BootOrderSize; i++)
    {
        printf("%02X ", ((UINT8*)BootOrderList)[i]);
        if ((i + 1) % 16 == 0)
        {
            printf("\n");
        }
    }
    printf("\n");

    //Status = ReadVariable(L"PhysicalBootOrder", PhyBootOrderList, &PhyBootOrderSize, &attributes);
    //if (Status != ERROR_SUCCESS)
    //{
    //    printf("fail: get variable PhysicalBootOrder fail: %lld\n", Status);
    //}

    UINT8                  BootOrderCount = 0;
    UINT8                  BootOrderIndex = 0;
    WCHAR                  BootString[10];
    UINT8                  Buffer[512];
    DWORD                  BufferSize = 512;

    UINT16*       LfcBootNext = (UINT16*)malloc(sizeof(UINT16));
    UINT32        LfcBootNextSize = sizeof(UINT16);

    BootOrderCount = (UINT8)(BootOrderSize / sizeof(UINT16));
    printf("BootOrder Count: %d\n", BootOrderCount);

    for (BootOrderIndex = 0; BootOrderIndex < BootOrderCount; BootOrderIndex++)
    {
        wsprintf(BootString, L"Boot%04x", BootOrderList[BootOrderIndex]);
        wprintf(L"%s\n", BootString);
        Status = ReadVariable(BootString, Buffer, &BufferSize, &attributes);
        if (Status != ERROR_SUCCESS)
        {
            printf("fail: get variable %s fail: %lld\n", BootString,Status);
            continue;
        }
        //PrintBootVar(Buffer, BufferSize);

        UINT8* Ptr = (UINT8*)Buffer;
        Ptr += sizeof(UINT32);   // skip Load Option Attributes
        Ptr += sizeof(UINT16);   // skip File Path List Length
        WCHAR DescriptionPxe[] = L"EFI PXE 0 for IPv4";
        WCHAR* Description = (WCHAR*)Ptr;
        wprintf(L"Description:%s\n", Description);

       // 简单的前缀匹配，忽略结尾空字符
        if (wcsstr(Description, DescriptionPxe) == Description)
        {
            printf("Find PXE Boot Option %s\n", BootString);
            *LfcBootNext = BootOrderList[BootOrderIndex];
        }

        //清空buffer
        ZeroMemory(Buffer, sizeof(Buffer));
        BufferSize = 512;
    }

    Status = WriteVariable(EFI_BOOT_NEXT_VARIABLE_NAME, LfcBootNext, LfcBootNextSize, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS);
    if (Status != 0) {
        printf("SetVariable Error %lld\n", Status);
        return 3;
    }
    printf("SetVariable Success %d\n", Status);

}


int main(int argc, char* argv[])
{
    int Status;
    if (argc == 1)
    {
#if 0
        test();
#endif
        return 0;
    }

    if (argc == 2 && std::string(argv[1]) == "/otpxe")
    {
        SetEfiPxeOneTime();
        return 0;
    }
}