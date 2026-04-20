#include "server.hpp"
#include "../channel/Channel.hpp"

bool Server::serverSignal = false;

Server::Server(int p, std::string pas) : listenPORT(p),
										 serverPassword(pas),
										 socketFd(-1),
										 addrLen(sizeof(address)),
										 opt(1),
										 bootRegisted(false)
{
	std::cout << "Default Constructor Server Called!" << std::endl;
}

Server::~Server(void)
{
	std::cout << "Destructor Server Called!" << std::endl;
}

void Server::errorMsg(std::string msgErr)
{
	std::cerr << RED << msgErr << RESET << std::endl;
}

void Server::succMsg(std::string msgVal)
{
	std::cerr << GREEN << msgVal << RESET << std::endl;
}

void Server::handle_signal(int signal_num)
{
	(void)signal_num;
	std::cout << "An Signal have been handled!" << std::endl;
	Server::serverSignal = true;
}

void Server::disconnectClient(int discClinet, std::vector<Channel> &group)
{
	for (size_t i = 0; i < pollFds.size(); i++)
	{
		if (pollFds[i].fd == discClinet)
		{
			pollFds.erase(pollFds.begin() + i);
			std::cout << RED << "Poll Fd: " << discClinet << " Disconnicted" << RESET << std::endl;
			break;
		}
	}
	for (std::vector<Client *>::iterator it = users.begin(); it != users.end(); ++it)
	{
		if ((*it)->getFd() == discClinet)
		{
			std::vector<std::string> arg;
			arg.push_back("0");
			handleJoin(*it, arg, group, users);
			delete *it;
			users.erase(it);
			std::cout << RED << "Client: " << discClinet << " Disconnicted" << RESET << std::endl;
			break;
		}
	}
}

void Server::cleanupSockets(void)
{
	for (std::vector<Client *>::iterator it = users.begin(); it != users.end(); ++it)
	{
		if ((*it)->getFd() != -1)
		{
			std::cout << RED << "Client " << (*it)->getFd() << " Disconnected!" << RESET << std::endl;
			delete *it;
		}
	}
	users.clear();
	if (this->socketFd != -1)
		close(this->socketFd);
}

void Server::acceptNewClient(void)
{
	int acceptFd;
	struct sockaddr_in add_client;
	socklen_t size_client;

	acceptFd = -1;
	size_client = sizeof(add_client);
	acceptFd = accept(this->socketFd, (struct sockaddr *)&add_client, (socklen_t *)&size_client);
	if (acceptFd < 0)
		throw(std::runtime_error("Failed to accept incoming connection."));
	char* clientIpAddress = inet_ntoa(add_client.sin_addr);
	std::string clientIp = clientIpAddress;
	std::cout << "Client IP: " << clientIp << " PORT: " << ntohs(add_client.sin_port) << std::endl;
	if (fcntl(acceptFd, F_SETFL, O_NONBLOCK) < 0)
	{
		close(acceptFd);
		throw(std::runtime_error("Failed to configure client fd(accept)"));
	}
	Client *client = new Client(acceptFd, clientIp);
	this->users.push_back(client);
	struct pollfd newPoll;
	newPoll.fd = acceptFd;
	newPoll.events = POLLIN;
	newPoll.revents = 0;
	this->pollFds.push_back(newPoll);
}

void Server::receiveNewData(int fdClient, std::vector<Channel> &group, std::vector<Client *> users)
{
	char tmp[512];
	memset(tmp, 0, sizeof(tmp));
	ssize_t bytes = recv(fdClient, tmp, sizeof(tmp), 0);
	if (bytes <= 0)
	{
		std::cout << RED << "Client disconnected: FD " << fdClient << RESET << std::endl;
		this->disconnectClient(fdClient, group);
		close(fdClient);
		return;
	}
	Client *cli = getClientById(fdClient);
	if (bytes > 0)
		cli->appendToRecvBuffer(tmp, bytes);
	std::string &clientBuffer = cli->getRecvBuffer();
	const size_t MAX_BUFFER_SIZE = 8192;
	if (clientBuffer.size() > MAX_BUFFER_SIZE)
	{
		std::string err = "ERROR :Input too long, disconnecting\r\n";
		send(fdClient, err.c_str(), err.size(), 0);
		this->disconnectClient(fdClient, group);
		close(fdClient);
		return;
	}
	size_t posi;
	while ((posi = clientBuffer.find('\n')) != std::string::npos)
	{
		std::string command = clientBuffer.substr(0, posi);
		if (!command.empty() && command[command.length() - 1] == '\r')
			command.erase(command.length() - 1);
		if (!command.empty())
		{
			std::cout << YELLOW << "Client " << fdClient << " Command: " << command << RESET << std::endl;
			this->parcThenExecute(cli, command, group, users);
		}
		clientBuffer.erase(0, posi + 1);
	}
}

e_cmd getTypeCmd(std::string command)
{
	if (command == "PASS")
		return PASS;
	else if (command == "NICK")
		return NICK;
	else if (command == "USER")
		return USER;
	else if (command == "JOIN")
		return JOIN;
	else if (command == "TOPIC")
		return TOPIC;
	else if (command == "PRIVMSG")
		return PRIVMSG;
	else if (command == "KICK")
		return KICK;
	else if (command == "INVITE")
		return INVITE;
	else if (command == "MODE")
		return MODE;
	return UNKNOWN;
}

void Server::parcThenExecute(Client *client, std::string cmd, std::vector<Channel> &group, std::vector<Client *> users)
{
	if (cmd.empty() || !client)
		return;
	std::vector<std::string> args;
	std::string command;
	std::string trailing;
	int flag = 0;

	size_t pos = cmd.find(" :");
	if (pos != std::string::npos)
	{
		trailing = cmd.substr(pos + 2);
		cmd = cmd.substr(0, pos);
		flag = 1;
	}
	std::stringstream ss(cmd);
	std::string word;
	while (ss >> word)
	{
		if (command.empty())
			command = word;
		else
			args.push_back(word);
	}
	if (!trailing.empty())
	{
		args.push_back(trailing);
	}
	for (size_t i = 0; i < command.length(); i++)
		command[i] = std::toupper(command[i]);
	e_cmd cmdType = getTypeCmd(command);

	switch (cmdType)
	{
	case PASS:
		this->handlePass(client, args);
		break;
	case NICK:
		this->handleNick(client, args, group);
		break;
	case USER:
		this->handleUser(client, args);
		break;
	case JOIN:
		this->handleJoin(client, args, group, users);
		break;
	case TOPIC:
		this->handleTopic(client, args, group, flag);
		break;
	case PRIVMSG:
		this->handlePrivmsg(client, args, group, users);
		break;
	case INVITE:
		this->handleInvite(client, args, group, users);
		break;
	case KICK:
		this->handleKick(client, args, group);
		break;
	case MODE:
		this->handleMode(client, args, group, users);
		break;
	default:
		this->sendReply(client, "421", "CMD :Unknown command");
		break;
	}
}

void Server::completeRegistration(Client *client)
{
	client->checkRegistration();
	sendReply(client, "001", ":Welcome to the Internet Relay Network(IRC) " + client->getNickname());
	std::string msg = ":Your host is, " + client->getHostmask() + " running version 1.0";
	sendReply(client, "002", msg);
	sendReply(client, "003", ":This server was created Dec 22 2025");
	std::cout << GREEN << "Client " << client->getFd() << " is now fully registered as " << client->getNickname() << RESET << std::endl;
}

void Server::sendReply(Client *cli, std::string code, std::string message)
{
	std::string nick;
	if (cli->getNickname().empty())
		nick = "*";
	else
		nick = cli->getNickname();
	std::string fullMsg = ":ircserv " + code + " " + nick + " " + message + "\r\n";
	send(cli->getFd(), fullMsg.c_str(), fullMsg.size(), 0);
}

Client *Server::getClientById(int idClient)
{
	for (std::vector<Client *>::iterator it = users.begin(); it != users.end(); ++it)
	{
		if ((*it)->getFd() == idClient)
			return *it;
	}
	throw std::runtime_error("Client fd not found");
}

void Server::serverInt(void)
{
	struct pollfd newPoll;

	this->socketFd = socket(AF_INET, SOCK_STREAM, 0);
	if (this->socketFd == -1)
		throw(std::runtime_error("Failed to create socket."));
	if (setsockopt(this->socketFd, SOL_SOCKET, SO_REUSEADDR, &this->opt, sizeof(this->opt)) < 0)
		throw(std::runtime_error("Socket Set Opetion failed."));
	this->address.sin_family = AF_INET;
	this->address.sin_addr.s_addr = INADDR_ANY;
	this->address.sin_port = htons(this->listenPORT);
	if (bind(this->socketFd, (struct sockaddr *)&this->address, sizeof(this->address)) < 0)
		throw(std::runtime_error("Unable to bind the socket to the specified address."));
	if (listen(this->socketFd, SOMAXCONN) < 0)
		throw(std::runtime_error("Socket failed to start listening for connections."));
	if (fcntl(this->socketFd, F_SETFL, O_NONBLOCK) == -1)
		throw(std::runtime_error("Failed to configure socket settings."));

	newPoll.fd = this->socketFd;
	newPoll.events = POLLIN;
	newPoll.revents = 0;
	this->pollFds.push_back(newPoll);
	this->initBootHelper();
}

void Server::serverStart(void)
{
	this->serverInt();
	std::cout << GREEN << "<----- SERVER RUN ----->" << RESET << std::endl;
	std::vector<Channel> group;
	while (Server::serverSignal == false)
	{
		if ((poll(this->pollFds.data(), this->pollFds.size(), -1) == -1) && Server::serverSignal == false)
			throw(std::runtime_error("Failed to monitor the socket for events."));
		if (Server::serverSignal == true)
			break ;
		for (size_t i = 0; i < this->pollFds.size(); i++)
		{
			if (this->pollFds[i].revents == 0)
				continue;
			if (this->pollFds[i].revents & (POLLERR | POLLHUP | POLLNVAL))
			{
				this->disconnectClient(this->pollFds[i].fd, group);
				continue;
			}
			if (this->pollFds[i].revents & POLLIN)
			{
				if (this->pollFds[i].fd == this->socketFd)
					this->acceptNewClient();
				else
					this->receiveNewData(this->pollFds[i].fd, group, this->users);
			}
		}
	}
	this->cleanupSockets();
}
