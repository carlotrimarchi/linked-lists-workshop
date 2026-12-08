#ifndef TODO_H
# define TODO_H

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

t_node	*ft_create_task(char *str);
void	ft_append_task(t_node **head, t_node *new_task);
void	ft_free_list(t_node **head);
void	ft_print_tasks(t_node *head);

#endif
