#include <stdio.h>
#include "todo.h"

void	ft_print_tasks(t_node *head)
{
	t_node	*current;

	current = head;
	while (current != NULL)
	{
		printf("- %s\n", current->content);
		current = current->next;
	}
}

int	main(int argc, char **argv)
{
	t_node	*head;
	int		i;

	if (argc < 2)
	{
		printf("usage: %s \"task\" [\"task\" ...]\n", argv[0]);
		return (1);
	}
	head = NULL;
	i = 1;
	while (i < argc)
	{
		ft_append_task(&head, ft_create_task(argv[i]));
		i++;
	}
	printf("My tasks:\n");
	ft_print_tasks(head);
	ft_free_list(&head);
	return (0);
}
