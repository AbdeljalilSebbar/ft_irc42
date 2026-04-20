#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"


int	Server::parsName(Client* client, std::string& userName, std::string& mode, std::string& unused, std::string& realName ) {
	(void)realName;
	if (mode != "0" || unused != "*") {
		sendReply(client, "461", "USER :Invalid parameters (mode/unused)");
		return 1;
	}

	if (userName.length() > MAX_USERLEN || userName.length() < MIN_USERLEN) {
		sendReply(client, "461", "USER :Invalid parameters (length UserName)");
		return 1;
	}
	return 0;
}

void	Server::handleUser(Client* client, std::vector<std::string>& args) {
	if (args.empty()) {
		sendReply(client , "461", "USER :Not enough parameters");
		return ;
	}
	if (!client->isPassGiven()) {
		sendReply(client, "451", "USER :You have not registered");
		return;
	}
	if (client->isRegistered()) {
		sendReply(client, "462", "USER :Unauthorized command (already registered)");
		return;
	}
	if (args.size() < 4) {
		sendReply(client, "461", "USER :Not enough parameters");
		return ;
	}
	std::string userName = args[0];
	std::string mode = args[1];
    std::string unused = args[2];
	std::string realName = args[3];
	if (parsName(client, userName, mode, unused, realName)) {
		return ;
	}
	client->setUsername(userName, realName);
	if (client->isNickName()) {
		this->completeRegistration(client);
	}
	else {
		sendReply(client, "000", "You Should SetUp NickName First (Run command NICK [arg])!");
	}
}
