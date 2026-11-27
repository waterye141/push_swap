#include "push_swap.h"
#include <stdio.h>
#include <unistd.h>

int	main(int ac, const char** av)
{
	t_context ctx;

	if (!ft_init_context(&ctx))
		return (write(2, "Error\n", 6), 1);
	if (!ft_parser(++av, ac, &ctx))
		return (write(2, "Error\n", 6), 1);
	size_t i = 0;
	while (i < ctx.size)
		printf("%d\n", ctx.arr[i++]);
	printf("%d\n", ctx.strategy);
	printf("%d\n", ctx.has_bench);
	return (0);
}
