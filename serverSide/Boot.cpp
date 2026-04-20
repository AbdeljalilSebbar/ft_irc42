#include "server.hpp"

void Server::initBootHelper() {
	if (this->bootRegisted)
		return;

	this->HelperBot = new Client();

	this->HelperBot->setNickname("HelperBot");
	this->HelperBot->setUsername("BotService", "Server Assistant");

	this->HelperBot->setPassGiven(true);

	this->HelperBot->checkRegistration();

	this->users.push_back(this->HelperBot);

	this->bootRegisted = true;
}


void	rot13Command( std::string& message ) {
	for (size_t i = 0; i < message.size(); i++) {
		char c = message[i];
		if ((c >= 'a' && c <= 'm') || (c >= 'A' && c <= 'M'))
			message[i] += 13;
		else if ((c >= 'n' && c <= 'z') || (c >= 'N' && c <= 'Z'))
			message[i] -= 13;
	}
}

std::string	handleMsg( std::string command, std::string& message )
{
	std::string res;
	if (command == "!HELP" || command == "!" || command.empty() || message.empty())
	{
		res = "🤖 [BOT ASSISTANT] Available Commands: !ROT13 <msg> | !UNROT <msg> | !HELP\n";
	}
	else if (command == "!ROT13")
	{
		if (message.empty())
			res = "⚠️ Usage: !ROT13 <text_to_encrypt>\n";
		else {
			rot13Command(message);
			res = "🔐 ENCRYPTED: [" + message + "]\n";
		}
	}
	else if (command == "!UNROT")
	{
		if (message.empty())
			res = " ⚠️ Usage: !UNROT <text_to_decrypt>\n";
		else
		{
			rot13Command(message);
			res = "🔓 DECRYPTED: [" + message + "]\n";
		}
	}
	else
	{
		res = " ❓ Unknown command '" + command + "'. Type !HELP for info.\n";
	}
	return res;
}

std::string processCmd( std::string& cmd ) {
	size_t po = cmd.find('!');
	if (po == std::string::npos)
		return " ❓ Unknown command Type `!HELP` for info.\n";
	while (!cmd.empty() && (cmd.at(cmd.size() - 1) == ' '
			|| cmd.at(cmd.size() - 1) == '\n'
			|| cmd.at(cmd.size() - 1) == '\r'))
		cmd.erase(cmd.size() - 1);
	
	cmd = cmd.substr(po);
	size_t ms1 = cmd.find('\t');
	size_t ms2 = cmd.find(' ');
	std::string command = "";
	if (ms1 == std::string::npos && ms2 == std::string::npos && cmd != "!HELP" && cmd != "!")
		return " ❓ Unknown command Type `!HELP` for info.\n";
	else if (ms1 != std::string::npos)
	{
		command = cmd.substr(0, ms1);
		cmd.erase(0, ms1);
	}
	else if (ms2 != std::string::npos)
	{
		command = cmd.substr(0, ms2);
		cmd.erase(0, ms2);
	}

	while (!cmd.empty() && (cmd.at(0) == ' ' || cmd.at(0) == '\t'))
		cmd = cmd.substr(1);
	std::string message = cmd.substr(0);
	while (!command.empty() && (command.at(command.size() - 1) == ' ' || command.at(command.size() - 1) == '\t'))
		command.erase(command.size() - 1);
	std::cout << command << "BOT RECV: " << message << std::endl;

	return handleMsg(command, message);
}

std::string	Server::bootAction(Client* cli, std::string msj) {
	std::string res;
	if (msj.empty() || !cli)
		return res = handleMsg("!HELP", msj);
	res = processCmd(msj);
	return res;
}
