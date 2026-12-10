// Whitespace is allowed before '#' and between '#' and the name.
int main(void)
{
    #if 1
  #   define V 12
	#	endif
    return V;
}
