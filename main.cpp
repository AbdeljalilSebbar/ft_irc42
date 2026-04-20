#include "serverSide/server.hpp"
#include "clientSide/client.hpp"

int main( int ac, char* av[] ) {
	if (ac != 3) {
		std::cerr << RED << "Usage: " << av[0] << " <port> <password>" << RESET << std::endl;
		return -1;
	}

	std::string serverPort = av[1];
	std::string serverPass = av[2];
	int pp = parsPort(serverPort);
	int pass = parcPassword(serverPass);
	if (pp == -1 || pass == -1)
		return -1;
	Server abdsebbaServer(pp, serverPass);

	try
	{
		signal(SIGINT, Server::handle_signal);
		signal(SIGQUIT, Server::handle_signal);
		std::cout << YELLOW << "<----- TRY TO RUN SERVER ----->" << RESET << std::endl;
		abdsebbaServer.serverStart();
	}
	catch(const std::exception& e)
	{
		abdsebbaServer.cleanupSockets();
		std::cerr << RED << e.what() << RESET << '\n';
	}
	std::cout << RED << "<----- SERVER STOP ----->" << RESET << std::endl;
	return 0;
}
