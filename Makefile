NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
AR			= ar rcs
RM			= rm -f

# Directories
SRC_DIR		= src
INC_DIR		= includes
LIBFT_DIR	= libft

# Source files using wildcards
SRCS		= $(SRC_DIR)/error_handling.c \
			  $(SRC_DIR)/init_a.c \
			  $(SRC_DIR)/init_b.c \
			  $(SRC_DIR)/init_stack.c \
			  $(SRC_DIR)/main.c \
			  $(SRC_DIR)/sort_three.c \
			  $(SRC_DIR)/sort.c \
			  $(SRC_DIR)/stack_utils.c \
			  $(SRC_DIR)/commands/push.c \
			  $(SRC_DIR)/commands/rev_rotate.c \
			  $(SRC_DIR)/commands/rotate.c \
			  $(SRC_DIR)/commands/swap.c

# Object files
OBJS		= $(SRCS:.c=.o)

# Library
LIBFT		= $(LIBFT_DIR)/libftprintf.a

# Header files
INCLUDES	= -I$(INC_DIR) -I$(LIBFT_DIR)/includes

# Default target
all: $(NAME)

# Compile the main program
$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Build libft library
$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

# Clean object files
clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

# Clean everything
fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

# Phony targets
.PHONY: all clean fclean re
