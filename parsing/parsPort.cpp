#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

int parsPort(std::string port) {
	if (port.empty()) {
		std::cout << "Port error: Input is empty." << std::endl;
		return -1;
	}

	for (size_t i = 0; i < port.length(); i++)
	{
		if (!std::isdigit(port[i])) {
			std::cout << "Port error: '" + port + "' contains non-numeric characters (non-digits)." << std::endl;
			return -1;
		}
	}

	int len = port.length();
	if (len < 4 || len > 5) {
		std::cout << "Port error: Invalid length. Port must be between 4 and 5 digits (1024-65535)." << std::endl;
		return -1;
	}

	int portNum = std::atoi(port.c_str());
	if (portNum < 1024) {
		if (portNum >= 0 && portNum <= 1023) {
			std::cout << "Port error: " + port + " is a system-reserved port (1-1023). Please use a port >= 1024." << std::endl;
			return -1;

		}
		std::cout << "Port error: Port number is too low." << std::endl;
		return -1;
	}
	
	if (portNum > 65535) {
		std::cout << "Port error: " + port + " exceeds the maximum port limit (65535)." << std::endl;
		return -1;
	}

	return portNum;
}
