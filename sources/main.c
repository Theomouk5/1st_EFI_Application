#include <efi.h>

void print_message(SIMPLE_TEXT_OUTPUT_INTERFACE *ConOut, SIMPLE_INPUT_INTERFACE *ConIn, EFI_INPUT_KEY key, CHAR16 *message, UINTN attr)
{
    ConOut->ClearScreen(ConOut);
    ConOut->SetAttribute(ConOut, attr);

    ConOut->OutputString(ConOut, message);
    ConOut->OutputString(ConOut, L"Appuyez sur une touche pour continuer ...");

    while (ConIn->ReadKeyStroke(ConIn, &key) != EFI_SUCCESS);

    ConOut->SetAttribute(ConOut, EFI_TEXT_ATTR(EFI_WHITE, EFI_BLACK));
    ConOut->ClearScreen(ConOut);
}

EFI_STATUS efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    SIMPLE_TEXT_OUTPUT_INTERFACE *ConOut = SystemTable->ConOut;
    SIMPLE_INPUT_INTERFACE *ConIn = SystemTable->ConIn;
    EFI_INPUT_KEY key;

    CHAR16 *menu = 
        L"\r\n============= MENU ==============\r\n"
        L"1) Print Hello World\r\n"
        L"2) WarmReset\r\n"
        L"3) ColdReset\r\n"
        L"4) Shutdown\r\n"
        L"5) Exit\r\n";

    ConOut->ClearScreen(ConOut);
    ConOut->OutputString(ConOut, menu);

    while (1)
    {
        EFI_STATUS status = ConIn->ReadKeyStroke(ConIn, &key);

        if (status == EFI_SUCCESS)
        {
            CHAR16 c = key.UnicodeChar;

            if (c == L'1')
            {
                print_message(ConOut, ConIn, key, L"Hello World !\r\n", EFI_TEXT_ATTR(EFI_LIGHTGREEN, EFI_BLACK));
                ConOut->OutputString(ConOut, menu);
            }
            else if (c == L'2')
            {
                print_message(ConOut, ConIn, key, L"WarmReset\r\n", EFI_TEXT_ATTR(EFI_LIGHTMAGENTA, EFI_BLACK));
                SystemTable->RuntimeServices->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
            }
            else if (c == L'3')
            {
                print_message(ConOut, ConIn, key, L"ColdReset\r\n", EFI_TEXT_ATTR(EFI_LIGHTBLUE, EFI_BLACK));
                SystemTable->RuntimeServices->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
            }
            else if (c == L'4')
            {
                print_message(ConOut, ConIn, key, L"Shutdown\r\n", EFI_TEXT_ATTR(EFI_LIGHTRED, EFI_BLACK));
                SystemTable->RuntimeServices->ResetSystem(EfiResetShutdown, EFI_SUCCESS, 0, NULL);
            }
            else if (c == L'5')
            {
                print_message(ConOut, ConIn, key, L"Exit\r\n", EFI_TEXT_ATTR(EFI_YELLOW, EFI_BLACK));
                return EFI_SUCCESS;
            }
            else
            {
                ConOut->ClearScreen(ConOut);
                ConOut->OutputString(ConOut, menu);
                ConOut->SetAttribute(ConOut, EFI_TEXT_ATTR(EFI_LIGHTRED, EFI_BLACK));
                ConOut->OutputString(ConOut, L"Enter a right number !");
                ConOut->SetAttribute(ConOut, EFI_TEXT_ATTR(EFI_WHITE, EFI_BLACK));
            }
        }
    }
}