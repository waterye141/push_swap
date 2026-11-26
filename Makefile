NAME = push_swap

	BONUS = checker

		SRCS = push_swap.c ft_compute_disorder.c ft_parser.c ft_validator.c ft_context_utils.c CC = cc CFLAGS =
			-Wall - Werror - Wextra - fsanitize = address - g OBJS = $(SRCS
																																											:
																																												%.c =
																																												%.o)

																																												all : $(NAME)

																																														$(NAME)
	: $(OBJS) $(CC) $(CFLAGS) - c $ ^
	-o $ @

				%.c.o : %.c push_swap.h $(CC) $(CFLAGS) -
			c $ <
		-o $ @

			clean : rm -
			f $(OBJS)

				fclean : clean rm -
							f $(NAME)

								re : fclean all

										.PHONY : clean
