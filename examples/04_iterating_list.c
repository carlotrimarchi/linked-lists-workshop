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
	// a pointer to save the start of the list
	t_node	*head;
	// a pointer we use to iterate the list
	t_node	*current;

	task1.content = "buy food";
	task1.next = &task2;
	task2.content = "solve atoi";
	task2.next = &task3;
	task3.content = "study C";
	task3.next = NULL;
	// head points to the first task
	head = &task1;
	// start from the head of the list
	current = head;
	while (current != NULL)
	{
		printf("- %s\n", current->content);
		current = current->next;
	}
	return (0);
}
