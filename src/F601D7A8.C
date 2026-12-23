#define SLOT_REG(n, r) (*(volatile short *)(0x05b00000 + (n) * 32 + (r)))

/* reset one SCSP slot */
void func_0601d7a8(int n)
{
    SLOT_REG(n, 2) = 0;
    SLOT_REG(n, 4) = 0;
    SLOT_REG(n, 6) = 0;
    SLOT_REG(n, 8) = 31;
    SLOT_REG(n, 10) = 15;
    SLOT_REG(n, 12) = 0;
    SLOT_REG(n, 14) = 0;
    SLOT_REG(n, 16) = 0;
    SLOT_REG(n, 18) = 0x8000;
    SLOT_REG(n, 20) = 0;
    SLOT_REG(n, 22) = 0xe000;
}
