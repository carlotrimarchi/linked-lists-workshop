#include <stdio.h>
#include <stdlib.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

int	main(void)
{
	t_node	*task1;
	t_node	*task2;
	t_node	*task3;
	t_node	*current;

	task1 = malloc(sizeof(t_node));
	task2 = malloc(sizeof(t_node));
	task3 = malloc(sizeof(t_node));
	if (task1 == NULL || task2 == NULL || task3 == NULL)
	{
		free(task1);
		free(task2);
		free(task3);
		return (1);
	}
	task1->content = "buy food";
	task2->content = "solve ft_split";
	task3->content = "MORE C!";
	task1->next = task2;
	task2->next = task3;
	task3->next = NULL;
	current = task1;
	while (current != NULL)
	{
		printf("- %s\n", current->content);
		current = current->next;
	}
	free(task1);
	free(task2);
	free(task3);
	return (0);
}
