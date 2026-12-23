extern int D_06074a40[], D_06032498[];
#define OWN(bit) (D_06074a40[0] & (bit))

/* best weapon the player has ammunition for */
int func_0600d5dc(void)
{
    if (D_06074a40[15] > 0 && OWN(0x8000))
        return 7;
    if (D_06074a40[12] > 1 && OWN(0x1000))
        return 4;
    if (D_06074a40[10] > 1 && OWN(0x400))
        return 2;
    if (D_06074a40[11] > 0 && OWN(0x800))
        return 3;
    if (D_06074a40[9] > 0 && OWN(0x200))
        return 1;
    return 0;
}

/* pick up n rounds of the ammunition that thing 'kind' holds; returns the ammunition type, 0 if full */
int func_0600d65c(unsigned kind, int n)
{
    switch (kind) {
    case 1: case 9: case 29:
        if (D_06074a40[9] < D_06032498[1]) {
            D_06074a40[9] += n;
            if (D_06074a40[9] > D_06032498[1])
                D_06074a40[9] = D_06032498[1];
            D_06074a40[10] = D_06074a40[9];
            return 1;
        }
        break;
    case 3: case 4: case 12: case 47:
        if (D_06074a40[11] < D_06032498[3]) {
            D_06074a40[11] += n;
            if (D_06074a40[11] > D_06032498[3])
                D_06074a40[11] = D_06032498[3];
            D_06074a40[12] = D_06074a40[11];
            return 2;
        }
        break;
    case 0: case 2: case 6: case 7:
        if (D_06074a40[13] < D_06032498[5]) {
            D_06074a40[13] += n;
            if (D_06074a40[13] > D_06032498[5])
                D_06074a40[13] = D_06032498[5];
            D_06074a40[14] = D_06074a40[13];
            return 3;
        }
        break;
    case 10: case 11: case 48:
        if (D_06074a40[15] < D_06032498[7]) {
            D_06074a40[15] += n;
            if (D_06074a40[15] > D_06032498[7])
                D_06074a40[15] = D_06032498[7];
            return 4;
        }
        break;
    }
    return 0;
}
