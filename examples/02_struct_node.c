#include <stdio.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

int	main(void)
{
	t_node	my_node;

	my_node.content = "first node";
	my_node.next = NULL;
	printf("%s\n", my_node.content);
	return (0);
}
