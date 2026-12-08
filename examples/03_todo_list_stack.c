#include <stdio.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

int	main(void)
{
	t_node	task1;
	t_node	task2;
	t_node	task3;

	task1.content = "buy food";
	task1.next = &task2;
	task2.content = "solve atoi";
	task2.next = &task3;
	task3.content = "study C";
	task3.next = NULL;
	printf("- %s\n", task1.content);
	printf("- %s\n", task2.content);
	printf("- %s\n", task3.content);
	return (0);
}
