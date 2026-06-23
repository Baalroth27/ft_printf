NAME = 		libftprintf.a
SRCS = 		ft_printf.c \
			ft_printhex.c \
			ft_printnbr.c \
			ft_printptr.c \
			ft_printstr.c
OBJS =		$(SRCS:.c=.o)
COMP =		cc
FLAGS =		-Wall -Werror -Wextra -g
RM =		rm -f
INCLUDE =	ft_printf.h

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)
	@echo "Library compiled \n"

%.o: %.c $(INCLUDE)
	$(COMP) $(FLAGS) -c $< -o $@
	@echo "Compilation successful \n";

clean:
	$(RM) $(OBJS)
	@echo "Object files removed \n"

fclean: clean
	$(RM) $(NAME)
	@echo "Executable file removed \n"

re: fclean all

.PHONY: all clean fclean re