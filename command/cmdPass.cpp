#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

void	Server::handlePass(Client* client, std::vector<std::string>& args) {
	if (client->isPassGiven()) {
        sendReply(client, "462", "PASS :Unauthorized command (already registered/authenticated)");
        return;
    }

	if (args.empty()) {
		sendReply(client, "461", "CMD :Not enough parameters");
		return ;
	}

	if (client->isRegistered()) {
		sendReply(client, "462", "PASS :Unauthorized command (already registered)");
		return ;
	}

	if (args.size() != 1) {
		sendReply(client, "461", "PASS :Protocol requires exactly one parameter");
		return ;
	}

	std::string pass = args[0];
	if (this->serverPassword == pass) {
		client->setPassGiven(true);
		std::string msg = "The Password Is correcte Know should set NICKNAME and USERNAME\n";
		send(client->getFd(), msg.c_str(), msg.size(), 0);
	}
	else {
		sendReply(client, "464", "PASS :Password incorrect");
	}
}
