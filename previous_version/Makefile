# ==========================================
#
# ft_irc: IRCSERV MAKEFILE
#
#         In Alphabetical Order, by:
#
#         chris won <cwon@student.42.fr>
#         sasakuya <sasakuya@student.42.fr>
#
# ==========================================

NAME		= ircserv

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98
RM			= rm -f

# --- Files ---
SRCS		= main.cpp \
			  Server.cpp \
			  Cycle.cpp \
			  Parser.cpp

OBJS		= $(SRCS:.cpp=.o)

# --- Rules ---

all: $(NAME)

# Linking the executable
$(NAME): $(OBJS)
	@echo "Linking objects..."
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "✨ SERVER COMPILED SUCCESSFULLY! Run with: ./ircserv <port> <password> ✨"

# Compiling object files
%.o: %.cpp Client.hpp Channel.hpp Server.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean object files
clean:
	@echo "Sweeping up object files..."
	$(RM) $(OBJS)

# Clean everything including the executable
fclean: clean
	@echo "Destroying the server executable..."
	$(RM) $(NAME)

# Rebuild from scratch
re: fclean all

.PHONY: all clean fclean re
