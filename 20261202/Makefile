NAME    = solution
CC      = cc
SRCS    = solution.c occurrence.c read_lines.c
HDRS    = occurrence.h

# Avertissements (toujours actifs)
WARN    = -std=c17 -pedantic -Wall -Wextra -Werror -Wshadow -Wconversion
# Version optimisée : make
OPT     = -O2 -flto -DNDEBUG
# Version debug : make debug
DBG     = -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer

BUILD   = build
OBJS    = $(SRCS:%.c=$(BUILD)/release/%.o)
OBJS_D  = $(SRCS:%.c=$(BUILD)/debug/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(WARN) $(OPT) $^ -o $@

debug: $(NAME)_debug

$(NAME)_debug: $(OBJS_D)
	$(CC) $(DBG) $^ -o $@

$(BUILD)/release/%.o: %.c $(HDRS) | $(BUILD)/release
	$(CC) $(WARN) $(OPT) -c $< -o $@

$(BUILD)/debug/%.o: %.c $(HDRS) | $(BUILD)/debug
	$(CC) $(WARN) $(DBG) -c $< -o $@

$(BUILD)/release $(BUILD)/debug:
	mkdir -p $@

run: $(NAME)
	./$(NAME) input

clean:
	rm -rf $(BUILD)

fclean: clean
	rm -f $(NAME) $(NAME)_debug

re: fclean all

.PHONY: all debug run clean fclean re
