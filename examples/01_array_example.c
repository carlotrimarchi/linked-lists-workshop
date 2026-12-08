#include <stdio.h>

int	main(void)
{
	char	arr[5] = {'a', 'b', 'c', 'd', 'e'};	

	// access elements using an index
	printf("%c\n", arr[0]);
	printf("%c\n", arr[1]);
	printf("%c\n", arr[2]);
	// or through a pointer
	char *ptr;
	ptr = arr;
	printf("%c\n", *ptr);
	ptr++;
	printf("%c\n", *ptr);
	return (0);
}
