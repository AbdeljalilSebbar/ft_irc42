#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <csignal>
#include <cstdlib>
#include <sstream>
#include <map>

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

#include "../clientSide/client.hpp"

#include "../channel/Channel.hpp"


#define MAX_NICKNAME 10
#define MIN_NICKNAME 4

#define MAX_USERLEN 20
#define MIN_USERLEN 1


enum e_cmd {
	PASS,
	NICK,
	USER,
	JOIN,
	TOPIC,
	PRIVMSG,
	KICK,
	INVITE,
	MODE,
	UNKNOWN
};

class Server
{
private:
	std::vector<Client *> users;
	std::vector<struct pollfd> pollFds;
	int listenPORT;
	std::string serverPassword;
	int socketFd;
	struct sockaddr_in address;
	int addrLen;
	int opt;
	static bool serverSignal;
	void	serverInt( void );
	Client*	HelperBot;
	bool	bootRegisted;

public:
	Server( int p, std::string pas );
	~Server( void );
	void		errorMsg( std::string msgErr );
	void		succMsg( std:: string msgVal );
	static void	handle_signal( int signal_num );
	void		serverStart( void );

	void	disconnectClient(int discClinet, std::vector<Channel> &group);
	void	acceptNewClient( void );
	void	receiveNewData( int fdClinet , std::vector<Channel> &group, std::vector<Client *> users);
	void	cleanupSockets( void );
	Client* getClientById( int idCli );
	void	sendReply(Client* cli, std::string code, std::string message);
	void	parcThenExecute(Client *clinet, std::string command, std::vector<Channel> &group, std::vector<Client *> users);
	void	handlePass(Client* client, std::vector<std::string>& args);
	void	handleUser(Client* client, std::vector<std::string>& args);
	void	handleNick(Client* client, std::vector<std::string>& args, std::vector<Channel> &group);
	void	handleKick(Client *client, std::vector<std::string> &args, std::vector<Channel> &group);
	void	handleJoin(Client* client, std::vector<std::string>& args, std::vector<Channel> &group, std::vector<Client *> users);
	void	handleTopic(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, int flag);
	void 	handlePrivmsg(Client* client, std::vector<std::string>& args, std::vector<Channel> &group, std::vector<Client *> users);
	void 	handleInvite(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, std::vector<Client *> users);
	void 	handleMode(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, std::vector<Client *> users);
	int		checkDuplicate(const std::string& name, int currentFd);
	void	completeRegistration( Client *client );
	int		parsName(Client* client, std::string& userName, std::string& mode, std::string& unused, std::string& realName );
	void	initBootHelper();
	std::string	bootAction(Client* cli, std::string msj);
};

int			parsPort( std::string serverPort );
int			parcPassword( std::string serverPass );

#endif