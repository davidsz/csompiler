// C17 6.10.3.5 EXAMPLE 5: placemarker tokens.
#define t(x,y,z) x ## y ## z
int main(void)
{
    int j[8] = { t(1,2,3), t(,4,5), t(6,,7), t(8,9,),
                 t(10,,), t(,11,), t(,,12), t(,,) };
    // 123, 45, 67, 89, 10, 11, 12
    return (j[0] + j[1] + j[2] + j[3] + j[4] + j[5] + j[6]) % 256;
}
