#include <stdio.h>
#include <stdlib.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

t_node	*ft_create_task(char *str)
{
	t_node	*task;

	task = malloc(sizeof(t_node));
	if (task == NULL)
		return (NULL);
	task->content = str;
	task->next = NULL;
	return (task);
}

void	ft_append_task(t_node *head, t_node *new_task)
{
	t_node	*last;

	last = head;
	while (last->next != NULL)
		last = last->next;
	last->next = new_task;
}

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

int	main(void)
{
	t_node	*head;
	t_node	*task1;
	t_node	*task2;
	t_node	*task3;

	task1 = ft_create_task("buy food");
	task2 = ft_create_task("study pointers (again)");
	task3 = ft_create_task("still more C");
	if (task1 == NULL || task2 == NULL || task3 == NULL)
	{
		free(task1);
		free(task2);
		free(task3);
		return (1);
	}
	head = task1;
	ft_append_task(head, task2);
	ft_append_task(head, task3);
	ft_print_tasks(head);
	free(task1);
	free(task2);
	free(task3);
	return (0);
}
