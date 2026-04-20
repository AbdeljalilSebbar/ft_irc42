SRC=clientSide/client.cpp serverSide/server.cpp main.cpp parsing/parsPort.cpp parsing/parcPassword.cpp\
	command/cmdPass.cpp command/cmdNick.cpp command/cmdUser.cpp command/cmdJoin.cpp channel/Channel.cpp command/cmdTopic.cpp\
	command/cmdPrivmsg.cpp command/cmdInvite.cpp command/cmdMode.cpp serverSide/Boot.cpp command/cmdKick.cpp
OBJ=$(SRC:.cpp=.o)
CPP= c++
CPPFLAGS= -Wall -Wextra -Werror -std=c++98
NAME=ircserv

all: $(NAME)
	@echo "RUN THE PROGRAM WITH PORT AND PASSWORD 'Usage:./ircserv <port> <password>'\n\t--= PORT BETWEEN (1024-65535).\n\t--= PASSWORD SHOULD BE CHARACTERS NUMBERS AND ONE OF THIS [@, #] | LENGTH [4-10]."

$(NAME): $(OBJ)
	@$(CPP) $(CPPFLAGS) $(OBJ) -o $@

%.o: %.cpp clientSide/client.hpp serverSide/server.hpp channel/Channel.hpp
	@$(CPP) $(CPPFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: clean
