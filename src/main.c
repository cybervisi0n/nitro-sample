#include <nitro.h>

void NitroMain(void)
{
    OS_Printf("Hello, world!\n");
    while (1)
    {
        OS_WaitVBlankIntr();
    }
}
