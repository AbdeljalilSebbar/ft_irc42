#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

int	checkNickName( std::string& name ) {
	if (std::isdigit(name[0]) || !std::isalpha(name[0]))
		return 1;
	size_t lenName = name.length();
	if (lenName > MAX_NICKNAME || lenName < MIN_NICKNAME)
		return 1;
	std::string allowedSpecial = "-[]\\`^{}|_";
	for (size_t i = 0; i < name.length(); i++) {
		if (!std::isalnum(name[i]) && allowedSpecial.find(name[i]) == std::string::npos)
			return 1;
	}
	return 0;
}

int Server::checkDuplicate(const std::string& name, int currentFd) {
	for (std::vector<Client *>::iterator it = users.begin(); it != users.end(); ++it) {
		if ((*it)->getFd() == currentFd)
			continue ;
		if ((*it)->getNickname() == name)
			return 1;
	}
	return 0;
}

int	checkNameDup(Client* client, std::vector<std::string>& args) {
	if (client->getNickname() == args[0])
		return 1;
	return 0;
}

void	Server::handleNick(Client* client, std::vector<std::string>& args, std::vector<Channel> &group) {
	if (args.empty()) {
		sendReply(client, "431", "NICK :No nickname given");
		return ;
	}

	if (!client->isPassGiven()) {
		sendReply(client, "451", "NICK :You have not registered (Send PASS first)");
		return;
	}

	if (args.size() != 1) {
		sendReply(client, "461", "PASS :Protocol requires exactly one parameter");
		return ;
	}

	if (client->isNickName() && checkNameDup(client, args)) {
		sendReply(client, "433", "NICK :Nickname is already in use");
		return ;
	}

	if (checkNickName(args[0])) {
		sendReply(client, "432", args[0] + "NICK :Erroneous nickname");
		return;
	}

	if (checkDuplicate(args[0], client->getFd())) {
		sendReply(client, "433", "NICK :Nickname is already in use");
		return ;
	}

	std::string oldNick = client->getNickname();
	client->setNickname(args[0]);

	if (client->isRegistered()) {
		std::string msg = ":" + oldNick + " NICK " + client->getNickname() + "\r\n";
		send(client->getFd(), msg.c_str(), msg.size(), 0);
		size_t i = 0;

		while (i < group.size())
		{
			size_t j = 0;
			while (j < group[i].get_client().size())
			{
				if (client->getNickname() == group[i].get_client()[j]->getNickname())
				{
					group[i].broadcast(*client, msg);
					break;
				}
				j++;
			}
			i++;
		}
		
	}
	else
	{
		std::string wel = "The NICKNAME IS VALID KNOW LAST STEP IS USERNAME\n";
		send(client->getFd(), wel.c_str(), wel.size(), 0);
	}
}
